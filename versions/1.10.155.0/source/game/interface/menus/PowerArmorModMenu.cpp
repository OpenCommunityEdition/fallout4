#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "TESForm.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include <cstdint>
#include <string.h>

// @f4 0x140ba2d60
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140ba2d70 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ba2d70

// @f4 0x140ba2db0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140ba2dc0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140ba2dc0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140ba2dc0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140ba2dc0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140ba2dc0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140ba2dc0** item)
{
    EntryManager140ba2dc0* manager = DAT_1458cd0a0;
    Entry140ba2dc0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140ba2dc0

// @f4 0x140ba2e00
// PowerArmorModMenu::PowerArmorModMenu   powerarmormodmenu.cpp:60
namespace f4m_140ba2e10 {
void ExamineMenu_ctor(char*, uint32_t);
void WorkbenchMenuBase_ModChoiceData_ctor(char*, uint32_t, uint32_t, uint32_t);
extern char DAT_142d241f8[];
extern char DAT_142d24438[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* PowerArmorModMenu_ctor(char* arg0)
{
    ExamineMenu_ctor(arg0, 2);
    *reinterpret_cast<char**>(arg0) = DAT_142d241f8;
    *reinterpret_cast<char**>((arg0 + 0x10)) = DAT_142d24438;
    WorkbenchMenuBase_ModChoiceData_ctor((arg0 + 0x810), 0, 0, 0);
    *reinterpret_cast<uint8_t*>((arg0 + 0x848)) = 0x0;
    return arg0;
}
}   // namespace f4m_140ba2e10

// @f4 0x140ba2e60
// PowerArmorModMenu::~PowerArmorModMenu   powerarmormodmenu.cpp:65
namespace f4m_140ba2e70 {
struct Object;

struct Member810_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	void** pVtable10;
	char pad18[0x2e0];
	unsigned __int64 u2f8;
	char pad300[0x510];
	Member810_Object k810;
};

extern unsigned __int64 TaskQueueInterface_pInstance;
extern unsigned __int64 pPlayer;
extern void* DAT_142d241f8[];
extern void* DAT_142d24438[];
void TESObjectREFR_RemoveTemporaryInventoryItems(unsigned __int64);
void TaskQueueInterface_QueueSyncPowerArmorFurnitureVisuals(unsigned __int64, unsigned __int64, unsigned int, unsigned int, unsigned char, unsigned char);
void WorkbenchMenuBase_ModChoiceData_dtor(void*);
void ExamineMenu_dtor(Object*);

void PowerArmorModMenu_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142d241f8;
	apThis->pVtable10 = DAT_142d24438;
	TESObjectREFR_RemoveTemporaryInventoryItems(apThis->u2f8);
	unsigned __int64 v0 = apThis->u2f8;
	TaskQueueInterface_QueueSyncPowerArmorFurnitureVisuals(TaskQueueInterface_pInstance, v0, 0, 0, 0, 0);
	TESObjectREFR_RemoveTemporaryInventoryItems(pPlayer);
	WorkbenchMenuBase_ModChoiceData_dtor(&apThis->k810);
	ExamineMenu_dtor(apThis);
}
}   // namespace f4m_140ba2e70

// @f4 0x140ba2ee0
// PowerArmorModMenu::GetInventoryEntryEquipState   powerarmormodmenu.cpp:153
namespace f4m_140ba2ef0 {
enum EQUIP_TYPE { EQUIP_TYPE_NONE, EQUIP_TYPE_EQUIPPED };
namespace BSContainer {
    enum ForEachResult { kStop, kContinue };
}

class BGSInventoryItem {
public:
    struct Stack {
        char header[16];
        Stack* nextStack;
        void* extra;
        unsigned count;
        unsigned short flags;

        enum Flag { kPowerArmorEquipped = 5 };
        bool IsFlagSet(Flag flag) const { return (flags >> flag) & 1; }
    };
    void* object;
    Stack* stackData;

    template<class Visitor>
    void ForEachStack(Visitor& visit) const {
        using namespace BSContainer;
        unsigned index = 0;
        ForEachResult result = kContinue;
        for (Stack* stack = stackData; result == kContinue && stack; stack = stack->nextStack)
            result = visit(*stack, index++);
    }
};

class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned& handle) const;
};
extern BGSInventoryInterface* DAT_1458d4980;

template <class T, unsigned Capacity>
struct SmallArrayStorage {
    unsigned capacityAndFlags;
    union { T local[Capacity]; T* heap; };
};

template <class T, unsigned Capacity>
struct BSTSmallArray : SmallArrayStorage<T, Capacity>, BSTArrayBase {
    const T& operator[](unsigned index) const {
        return (this->capacityAndFlags & 0x80000000u ? this->local : this->heap)[index];
    }
};

class InventoryUserUIInterfaceEntry {
public:
    unsigned hInvHandle;
    BSTSmallArray<unsigned short, 4> usStackIndexA;

    template<class Visitor>
    struct SelectedStacks {
        const InventoryUserUIInterfaceEntry& entry;
        const Visitor& visit;
        unsigned selectedIndex;
        BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& stack, unsigned index) {
            using namespace BSContainer;
            ForEachResult result = kContinue;
            if (entry.usStackIndexA[selectedIndex] == index) {
                result = visit(stack);
                ++selectedIndex;
                if (result == kContinue && selectedIndex == entry.usStackIndexA.size)
                    result = kStop;
            }
            return result;
        }
    };

    template<class Visitor>
    void ForEachEntryStack(const Visitor& visit) const {
        const BGSInventoryItem* item = DAT_1458d4980->RequestInventoryItem(hInvHandle);
        if (item) {
            SelectedStacks<Visitor> selected = { *this, visit, 0 };
            item->ForEachStack(selected);
        }
    }
};

class PowerArmorModMenu {
public:
    virtual EQUIP_TYPE GetInventoryEntryEquipState(const InventoryUserUIInterfaceEntry& arEntry) const;
};

struct CheckEquipped {
    bool& equipped;
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& stack) const {
        if (stack.IsFlagSet(BGSInventoryItem::Stack::kPowerArmorEquipped)) equipped = true;
        return equipped ? BSContainer::kStop : BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140ba2ef0
EQUIP_TYPE PowerArmorModMenu::GetInventoryEntryEquipState(const InventoryUserUIInterfaceEntry& arEntry) const {
    bool bequipped = false;
    CheckEquipped visitor = { bequipped };
    arEntry.ForEachEntryStack(visitor);
    return bequipped ? EQUIP_TYPE_EQUIPPED : EQUIP_TYPE_NONE;
}
}   // namespace f4m_140ba2ef0

// @f4 0x140ba2fa0
// PowerArmorModMenu::BuildCanceled   powerarmormodmenu.cpp:78
namespace f4m_140ba2fb0 {
// src: REASONED sets the field to the observed constant.
void SetByteAt2F0To0(uint8_t* fields) {
    fields[752] = 0x0;
}
}   // namespace f4m_140ba2fb0

// @f4 0x140ba2fb0
// PowerArmorModMenu::BuildConfirmed   powerarmormodmenu.cpp:85
namespace f4m_140ba2fc0 {
class BSReadWriteLock {
public:
  void LockForRead() throw();
  void UnlockRead() throw();
  unsigned writer, lock;
};
struct ReadGuard {
  BSReadWriteLock *pLock;
  ReadGuard(BSReadWriteLock &lock) : pLock(&lock) { lock.LockForRead(); }
  ~ReadGuard() {
    if (pLock)
      pLock->UnlockRead();
  }
};
class BGSInventoryItem {
public:
  class Stack {
  public:
    char stackState[0x24];
    unsigned short usFlags;
    bool Test(unsigned n) const { return ((usFlags >> n) & 1) != 0; }
  };
  class StackDataCompareFunctor {
  public:
    virtual bool CompareData(const Stack &arStack) = 0;
    virtual bool UseDefaultStackIfNoMatch() const { return false; }
  };

  class CheckStackIDFunctor : public StackDataCompareFunctor {
  public:
    CheckStackIDFunctor(uint32_t auiTargetIndex)
        : uiTargetIndex(auiTargetIndex) {}
    virtual bool CompareData(const Stack &) { return uiTargetIndex-- == 0; }

    uint32_t uiTargetIndex;
  };

  class StackDataWriteFunctor {
  public:
    virtual void WriteDataImpl(TESBoundObject &arBaseObj, Stack &arStack) = 0;

    bool bShouldSplitStacks;
    bool bTransferEquippedToSplitStack;
  };

  class SetHealthFunctor : public StackDataWriteFunctor {
  public:
    SetHealthFunctor(float health) : fHealth(health) {
      bShouldSplitStacks = true;
      bTransferEquippedToSplitStack = true;
    }
    virtual void WriteDataImpl(TESBoundObject &, Stack &);
    float fHealth;
  };
  const Stack *GetStackAt(unsigned) const;
  static BGSInventoryItem &GetScratchItem();
  TESBoundObject *pObject;
  Stack *spStackData;
};
class BGSInventoryList {
public:
  static bool StandardObjectCompareCallbackFn(TESBoundObject *,
                                              TESBoundObject *);
  char events[0x58];
  struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    struct IteratorBase {};
    struct Iterator : IteratorBase {
      BGSInventoryItem *cursor;
      explicit Iterator(BGSInventoryItem *p) : cursor(p) {}
      BGSInventoryItem &operator*() const { return *cursor; }
      bool operator!=(const Iterator &other) const {
        return cursor != other.cursor;
      }
      void operator++() { ++cursor; }
    };
    Iterator begin() {
      return Iterator(empty() ? 0 : static_cast<BGSInventoryItem *>(data));
    }
    Iterator end() {
      return Iterator(empty() ? 0
                              : static_cast<BGSInventoryItem *>(data) + size);
    }
  } DataA;
  float fCachedWeight;
  unsigned hOwner;
  BSReadWriteLock RWLock;
};
class TESObjectREFR : public TESForm {
public:
  char referenceState[0xf8 - sizeof(TESForm)];
  BGSInventoryList *pInventoryList;
};
class TESContainer;
class BGSSoundDescriptorForm;
class BGSInventoryInterface;
extern BGSInventoryInterface *DAT_1458d4980;
extern TESObjectREFR *pPlayer;
extern BGSSoundDescriptorForm *DAT_1458d3160;
struct InventoryUserUIInterfaceEntry {
  unsigned handle, owner;
  unsigned capacity;
  union StackIDs {
    unsigned short local[4];
    unsigned short *remote;
  } stackIDs;
  unsigned size;
  unsigned FirstStack() const {
    return ((capacity & 0x80000000) ? stackIDs.local : stackIDs.remote)[0];
  }
};
extern InventoryUserUIInterfaceEntry InventoryUserUIInterface_INVALID_ENTRY;
extern bool Value_ObjectInterface_Invoke(void *, void *, void *, const char *, void *, size_t,
                          bool);
struct MenuValue {
  void *objectInterface;
  unsigned type;
  void *data;
  void Invoke(const char *name) {
    Value_ObjectInterface_Invoke(objectInterface, data, 0, name, 0, 0, (type & 0x8f) == 10);
  }
};
class ExamineMenu;
class WorkbenchMenuBase {
public:
  virtual void BuildConfirmed(bool);

protected:
  void UpdateOptimizedAutoBuildInv();
};
struct MenuMethods {
  void (*beforeRefresh[42])();
  void (*Refresh)(ExamineMenu *);
  void (*beforePreview[3])();
  void (*UpdateItemCard)(ExamineMenu *, bool);
  void (*UpdateItemList)(ExamineMenu *, int);
};
class ExamineMenu : public WorkbenchMenuBase {
public:
protected:
  int GetSelectedIndex() const;
  void ConsumeSelectedItems(bool, const BGSSoundDescriptorForm *);

public:
  virtual void BuildConfirmed(bool);
  char menuState[0x20 - 8];
  MenuValue root;
  char craftingState[0x2f0 - 0x38];
  bool bRepairing;
  TESObjectREFR *spWorkbenchRef;
  char inventoryInterface[0x3d0 - 0x300];
  struct : BSTArrayHeapAllocator, BSTArrayBase {
  } items;
  bool invalid;
  char selectionState[0x488 - 0x3e9];
  MenuValue ItemList;
};
class PowerArmorModMenu : public ExamineMenu {
  char previewState[0x810 - sizeof(ExamineMenu)];
  struct {
    TESBoundObject *pObj;
    const class BGSConstructibleObject *pRecipe;
  } RepairData;

protected:
  virtual void BuildConfirmed(bool);
};
extern const BGSInventoryItem *BGSInventoryInterface_RequestInventoryItem(const BGSInventoryInterface *,
                                             const unsigned &);
extern TESContainer *TESObjectREFR_HasContainer(const TESObjectREFR *);
struct FindEquippedItem {
  const BGSInventoryItem *const &selected;
  const BGSInventoryItem *&equipped;
  bool operator()(const BGSInventoryItem &entry) const {
    if (entry.pObject == selected->pObject)
      equipped = &entry;
    return !equipped;
  }
};
struct FindContainerItem {
  BGSInventoryItem &scratch;
  FindEquippedItem &find;
};
extern void TESContainer_ForEachContainerObject(TESContainer *, const FindContainerItem &);
typedef bool (*CompareObjects)(TESBoundObject *, TESBoundObject *);
extern void TESObjectREFR_FindAndWriteStackDataForInventoryItem(TESObjectREFR *, TESBoundObject *, void *, void *,
                          CompareObjects, bool);

// src: PC_PDB_2019 0x140ba2fc0
void PowerArmorModMenu::BuildConfirmed(bool) {
  int selected = GetSelectedIndex();
  InventoryUserUIInterfaceEntry &entry =
      (!invalid && selected >= 0 && unsigned(selected) < items.size)
          ? static_cast<InventoryUserUIInterfaceEntry *>(
                items.data)[unsigned(selected)]
          : InventoryUserUIInterface_INVALID_ENTRY;
  const BGSInventoryItem *pitem = BGSInventoryInterface_RequestInventoryItem(DAT_1458d4980, entry.handle);
  if (pitem) {
    const BGSInventoryItem *pequippedItem = 0;
    bool equipped = false;
    if (pitem->GetStackAt(entry.FirstStack())->Test(5)) {
      equipped = true;
      FindEquippedItem find = {pitem, pequippedItem};
      if (BGSInventoryList *inventory = spWorkbenchRef->pInventoryList) {
        ReadGuard guard(inventory->RWLock);
        for (BGSInventoryItem &entry : inventory->DataA)
          if (!find(entry))
            break;

      } else if (TESContainer *container = TESObjectREFR_HasContainer(spWorkbenchRef)) {
        FindContainerItem visit = {BGSInventoryItem::GetScratchItem(), find};
        TESContainer_ForEachContainerObject(container, visit);
      }
    }
    if (bRepairing) {
      BGSInventoryItem::CheckStackIDFunctor findStackFunctor(
          entry.FirstStack());
      BGSInventoryItem::SetHealthFunctor setHealthFunctor(1.0f);
      TESObjectREFR_FindAndWriteStackDataForInventoryItem(pPlayer, pitem->pObject, &findStackFunctor,
                    &setHealthFunctor,
                    BGSInventoryList::StandardObjectCompareCallbackFn, false);
      if (pequippedItem) {
        BGSInventoryItem::CheckStackIDFunctor findEquippedStackFunctor(0);
        TESObjectREFR_FindAndWriteStackDataForInventoryItem(spWorkbenchRef, pitem->pObject, &findEquippedStackFunctor,
                      &setHealthFunctor,
                      BGSInventoryList::StandardObjectCompareCallbackFn, false);
      }
      ConsumeSelectedItems(true, DAT_1458d3160);
      UpdateOptimizedAutoBuildInv();
      (*reinterpret_cast<MenuMethods **>(this))
          ->UpdateItemList(this, GetSelectedIndex());
      ItemList.Invoke("RefreshList");
      (*reinterpret_cast<MenuMethods **>(this))->Refresh(this);
      (*reinterpret_cast<MenuMethods **>(this))->UpdateItemCard(this, false);
      bRepairing = false;
      RepairData.pRecipe = 0;
      root.Invoke("UpdateButtons");
    } else {
      ExamineMenu::BuildConfirmed(equipped);
    }
  }
}
}   // namespace f4m_140ba2fc0

// @f4 0x140ba32f0
// PowerArmorModMenu::CreateModdedInventoryItem   powerarmormodmenu.cpp:142
namespace f4m_140ba3300 {
struct Object_140ba3300
{
    void PowerArmorModMenu_CreateModdedInventoryItem();
    void ExamineMenu_CreateModdedInventoryItem(); // the base class step

    uint8_t unk000[0x848];
    bool    done; // 0x848
};

// Runs the base step and marks the object done.
void Object_140ba3300::PowerArmorModMenu_CreateModdedInventoryItem()
{
    ExamineMenu_CreateModdedInventoryItem();
    done = true;
}
}   // namespace f4m_140ba3300

// @f4 0x140ba3320
// PowerArmorModMenu::GetBuildConfirmButtonLabel   powerarmormodmenu.cpp:669
namespace f4m_140ba3330 {
char* ExamineMenu_GetBuildConfirmButtonLabel();
extern char* DAT_143781ec8;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* PowerArmorModMenu_GetBuildConfirmButtonLabel(char* arg0)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0x2F0));
    if (value1 != 0) {
        char* value2 = DAT_143781ec8;
        return value2;
    }
    return ExamineMenu_GetBuildConfirmButtonLabel();
}
}   // namespace f4m_140ba3330

// @f4 0x140ba3340
// PowerArmorModMenu::GetBuildConfirmQuestion   powerarmormodmenu.cpp:657
namespace f4m_140ba3350 {
// PowerArmorModMenu::GetBuildConfirmQuestion (PDB 1.10.155)

class TESForm;

struct TESFullName
{
    static const char* __cdecl GetFullName(const TESForm* form);
};

int __cdecl FormatTextBuffer(char* buffer, unsigned __int64 size, const char* format, ...);

struct EquippedItem
{
    unsigned char unk0[0x60];
    TESForm* form;
};

struct EquipResult
{
    unsigned char unk0[8];
    EquippedItem* item;
};

struct PowerArmorModMenu
{
    virtual void Virtual00() = 0;
    virtual void Virtual01() = 0;
    virtual void Virtual02() = 0;
    virtual void Virtual03() = 0;
    virtual void Virtual04() = 0;
    virtual void Virtual05() = 0;
    virtual void Virtual06() = 0;
    virtual void Virtual07() = 0;
    virtual void Virtual08() = 0;
    virtual void Virtual09() = 0;
    virtual void Virtual10() = 0;
    virtual void Virtual11() = 0;
    virtual void Virtual12() = 0;
    virtual void Virtual13() = 0;
    virtual void Virtual14() = 0;
    virtual void Virtual15() = 0;
    virtual void Virtual16() = 0;
    virtual void Virtual17() = 0;
    virtual void Virtual18() = 0;
    virtual void Virtual19() = 0;
    virtual void Virtual20() = 0;
    virtual void Virtual21() = 0;
    virtual void Virtual22() = 0;
    virtual void Virtual23() = 0;
    virtual void Virtual24() = 0;
    virtual EquipResult* GetEquipped() = 0;

    unsigned char unk0[0x2e8];
    bool repair;
};

void PowerArmorModMenu_GetBuildConfirmQuestion(PowerArmorModMenu* self, char* buffer, unsigned int size)
{
    EquipResult* equipped = self->GetEquipped();
    if (equipped->item != 0)
    {
        EquippedItem* item = self->GetEquipped()->item;
        TESForm* form = item->form;
        const char* name = TESFullName::GetFullName(form);
        const char* verb = self->repair ? "$$Repair" : "$$Make";
        FormatTextBuffer(buffer, size, "%s %s?", verb, name);
    }
}
}   // namespace f4m_140ba3350

// @f4 0x140ba33d0
// PowerArmorModMenu::GetCanRepairSelectedItem   powerarmormodmenu.cpp:166
namespace f4m_140ba33e0 {
class BGSInventoryItem;
struct WorkbenchMenuBase { struct ModChoiceData { char data[1]; }; };
typedef WorkbenchMenuBase::ModChoiceData ModChoiceData;

struct StackIndexArray {
    unsigned int flags;
    unsigned int pad04;
    union {
        unsigned short* pHeap;
        unsigned short local[4];
    } buffer;
    unsigned long long size;

    const unsigned short* GetData() const { return (flags & 0x80000000) ? buffer.local : buffer.pHeap; }
};

struct StackList {
    unsigned int id;
    unsigned int pad04;
    StackIndexArray stacks;
};

class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& id) const;
};

extern BGSInventoryInterface* DAT_1458d4980;
extern StackList InventoryUserUIInterface_INVALID_ENTRY;
void* GetIndexedStackNodeValue(const void* item, unsigned int index);
bool IsEntry25ValueBelowThreshold(void* value);

struct InventoryUIEntries {
    StackList* items;
    unsigned long long pad08;
    unsigned int itemCount;
    unsigned int pad14;
    bool locked;

    const StackList& GetEntry(unsigned int index) const
    {
        if (!locked && (int)index >= 0 && index < itemCount)
            return items[index];
        return InventoryUserUIInterface_INVALID_ENTRY;
    }
};

class ExamineMenuBase {
public:
    virtual ~ExamineMenuBase();
    char pad[0x3d0 - 8];
};

class ExamineMenu : public ExamineMenuBase {
protected:

    int GetSelectedIndex() const;
    bool CheckRequirements(const ModChoiceData& data, bool flag);

    InventoryUIEntries entries;
    char pad3f0[0x810 - 0x3f0];
};

class PowerArmorModMenu : public ExamineMenu {
public:
    virtual bool GetCanRepairSelectedItem();
    ModChoiceData RepairData;
};

// src: PC_PDB_2019 0x140ba33e0
bool PowerArmorModMenu::GetCanRepairSelectedItem()
{
    const StackList* entry = &entries.GetEntry(GetSelectedIndex());
    const BGSInventoryItem* item = DAT_1458d4980->RequestInventoryItem(entry->id);
    if (item) {
        if (GetIndexedStackNodeValue(item, entry->stacks.GetData()[0])) {
            if (IsEntry25ValueBelowThreshold(GetIndexedStackNodeValue(item, entry->stacks.GetData()[0])) && CheckRequirements(RepairData, true))
                return true;
        }
    }
    return false;
}
}   // namespace f4m_140ba33e0

// @f4 0x140ba34b0
// PowerArmorModMenu::GetCurrent3D   powerarmormodmenu.cpp:176
namespace f4m_140ba34c0 {
// PowerArmorModMenu_GetCurrent3D: calls virtual function 140 of the object held at +0x2F8.
// src: reasoned (name unknown)
class Inner_140ba34c0 {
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
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk4A();
    virtual void Unk4B();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void Unk4E();
    virtual void Unk4F();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk5A();
    virtual void Unk5B();
    virtual void Unk5C();
    virtual void Unk5D();
    virtual void Unk5E();
    virtual void Unk5F();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual void Unk6A();
    virtual void Unk6B();
    virtual void Unk6C();
    virtual void Unk6D();
    virtual void Unk6E();
    virtual void Unk6F();
    virtual void Unk70();
    virtual void Unk71();
    virtual void Unk72();
    virtual void Unk73();
    virtual void Unk74();
    virtual void Unk75();
    virtual void Unk76();
    virtual void Unk77();
    virtual void Unk78();
    virtual void Unk79();
    virtual void Unk7A();
    virtual void Unk7B();
    virtual void Unk7C();
    virtual void Unk7D();
    virtual void Unk7E();
    virtual void Unk7F();
    virtual void Unk80();
    virtual void Unk81();
    virtual void Unk82();
    virtual void Unk83();
    virtual void Unk84();
    virtual void Unk85();
    virtual void Unk86();
    virtual void Unk87();
    virtual void Unk88();
    virtual void Unk89();
    virtual void Unk8A();
    virtual void Unk8B();
    virtual void Unk8C();  // 460
};

struct Object_140ba34c0 {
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
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    Inner_140ba34c0* inner;  // 2F8

    void PowerArmorModMenu_GetCurrent3D();
};

void Object_140ba34c0::PowerArmorModMenu_GetCurrent3D()
{
    inner->Unk8C();
}
}   // namespace f4m_140ba34c0

// @f4 0x140ba34d0
// PowerArmorModMenu::GetIsValidInventoryItem   powerarmormodmenu.cpp:184
namespace f4m_140ba34e0 {
// src: PC_PDB_2019 0x140ba34e0

class BGSKeyword;
class TBO_InstanceData;

class BGSKeywordForm {
public:
    virtual ~BGSKeywordForm();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

class TESForm {
public:
    char pad08[0x1A];
    unsigned char cFormType;
};

class TESBoundObject : public TESForm {};

class TESObjectARMO : public TESBoundObject {
public:
    char pad1b[0x210 - 0x1B];
    BGSKeywordForm KeywordForm;
};

enum { ARMO_ID = 0x1D };

class BGSInventoryItem {
public:
    TESBoundObject* pObject;
    void* spStackData;
    TBO_InstanceData* GetInstanceData(unsigned int auiStackID) const;
};

namespace InventoryUserUIUtils {
    bool IsValidItem(const BGSInventoryItem& arItem, unsigned int auiStackID);
}
// PowerArmor::GetFrameKeyword
extern BGSKeyword* PowerArmor_GetArmorKeyword();

class PowerArmorModMenu {
public:
    virtual bool GetIsValidInventoryItem(const BGSInventoryItem& arItem, unsigned int auiStackID) const;
};

bool PowerArmorModMenu::GetIsValidInventoryItem(const BGSInventoryItem& arItem, unsigned int auiStackID) const
{
    bool bValid = InventoryUserUIUtils::IsValidItem(arItem, auiStackID);
    if (bValid) {
        TESBoundObject* pObject = arItem.pObject;
        bValid = pObject && pObject->cFormType == ARMO_ID
            && static_cast<TESObjectARMO*>(pObject)->KeywordForm.HasKeyword(PowerArmor_GetArmorKeyword(), arItem.GetInstanceData(auiStackID));
    }
    return bValid;
}
}   // namespace f4m_140ba34e0

// @f4 0x140ba3570
// PowerArmorModMenu::GetMenuName   powerarmormodmenu.cpp:198
namespace f4m_140ba3580 {
struct Arg;
struct Result;
Result* InterfaceStrings_QPowerArmorModMenu(Arg* arg);
void BSFixedString_QString(Result* result);

// Passes what the first helper finds for the argument to the second.
void PowerArmorModMenu_GetMenuName(Arg* arg)
{
    BSFixedString_QString(InterfaceStrings_QPowerArmorModMenu(arg));
}
}   // namespace f4m_140ba3580

// @f4 0x140ba3590
// PowerArmorModMenu::GetWorkbenchHasInventory   powerarmormodmenu.cpp:204
namespace f4m_140ba35a0 {
class PowerArmorModMenu;

bool PowerArmorModMenu_GetWorkbenchHasInventory(const PowerArmorModMenu*)
{
    return true;
}
}   // namespace f4m_140ba35a0

// @f4 0x140ba36b0
// PowerArmorModMenu::ResetHighlight   powerarmormodmenu.cpp:676
namespace f4m_140ba36c0 {
struct Object;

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
};


void PowerArmorModMenu_ResetHighlight(Object* apArg1)
{
    apArg1->vf40();
}
}   // namespace f4m_140ba36c0

// @f4 0x140ba36c0
// PowerArmorModMenu::OnSwitchBaseItem   powerarmormodmenu.cpp:254
namespace f4m_140ba36d0 {
class TESForm;
// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* item) : current(item) {}
    T& operator*() const { return *current; }
    BSTArrayIterator& operator++()
    {
        ++current;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
    T* current;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin()
    {
        T* item;
        if (!size) {
            item = 0;
        } else {
            item = static_cast<T*>(this->data);
        }
        return iterator(item);
    }
    iterator end()
    {
        T* item;
        if (!size) {
            item = 0;
        } else {
            item = static_cast<T*>(this->data) + size;
        }
        return iterator(item);
    }
};
// A pair of values.  src: PC_PDB_2019 (class name)
template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};
// Lists of forms with a count or a value.  src: PC_PDB_2019 (namespace name)
namespace BGSTypedFormValuePair {
    // The count or value of one form.  src: PC_PDB_2019 (union name)
    union SharedVal {
        unsigned int i;
        float f;
    };
    // src: PC_PDB_2019 (bound name)
    void Clear(BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>*& list);
}
typedef BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> RequiredItemList;

// A recipe.  src: PC_PDB_2019 (class name); layout src: reasoned (the created object at +60)
class BGSConstructibleObject {
public:
    // src: PC_PDB_2019 (bound name)
    void CalcRequiredItemListForTier(RequiredItemList*& list, unsigned int tier) const;

    uint8_t pad00[0x60];
    TESForm* createdObject;   // +60
};

// The game's data.  src: PC_PDB_2019 (class name); layout src: reasoned (the recipes at +DD0)
class TESDataHandler {
public:
    uint8_t pad000[0xdd0];
    BSTArray<BGSConstructibleObject*, BSTArrayHeapAllocator> recipes;   // +DD0
};
// The data handler singleton.  src: PC_PDB_2019 (TESDataHandler* pinstanceS)
extern TESDataHandler* DAT_1458cf080;

// An item in an inventory.  src: PC_PDB_2019 (class name)
class BGSInventoryItem {
public:
    TESForm* object;
    void* stackData;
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

// The inventories of all objects.  src: PC_PDB_2019 (class name)
class BGSInventoryInterface {
public:
    // src: PC_PDB_2019 (bound name)
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& handle) const;
};
// The inventory interface singleton.  src: PC_PDB_2019 (BGSInventoryInterface* pinstanceS)
extern BGSInventoryInterface* DAT_1458d4980;

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
    uint8_t pad08[0x368];
};

// The base of the workbench menus.  src: PC_PDB_2019 (class name)
class WorkbenchMenuBase : public IMenu {
public:
    // One modification the menu offers.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct ModChoiceData {
        const void* mod;                         // +00
        BGSConstructibleObject* recipe;          // +08
        RequiredItemList* requiredItems;         // +10
        uint8_t pad18[0x20];
    };
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name)
class ExamineMenu : public WorkbenchMenuBase {
protected:
    // src: PC_PDB_2019 (bound name)
    int GetSelectedIndex() const;

public:
    InventoryUserUIInterface InvInterface;   // +370  src: PC_PDB_2019 (field names)
    uint8_t pad3F0[0x420];
};

// The menu that modifies a suit of power armor.  src: PC_PDB_2019 (class name)
class PowerArmorModMenu : public ExamineMenu {
    friend struct FindRepairRecipe;

protected:
    // src: PC_PDB_2019 (bound name)
    virtual void OnSwitchBaseItem();

    ModChoiceData RepairData;               // +810  src: PC_PDB_2019 (field names)
    bool bQueuedPreviewedPieceAttach;       // +848
};

// Finds the recipe that makes the selected item.  src: reasoned (an inlined functor)
struct FindRepairRecipe {
    __forceinline bool operator()(BGSConstructibleObject* recipe) const
    {
        if (recipe->createdObject == item->object) {
            menu->RepairData.recipe = recipe;
            recipe->CalcRequiredItemListForTier(menu->RepairData.requiredItems, 0);
            return false;
        }
        return true;
    }
    PowerArmorModMenu* menu;
    const BGSInventoryItem* item;
};

// A new item is selected: finds the recipe that makes it, and the items its repair needs.
// src: PC_PDB_2019 0x140ba36d0
void PowerArmorModMenu::OnSwitchBaseItem()
{
    BGSTypedFormValuePair::Clear(RepairData.requiredItems);
    RepairData.recipe = 0;
    const BGSInventoryItem* item = DAT_1458d4980->RequestInventoryItem(InvInterface.GetEntry(GetSelectedIndex()).handle);
    if (item) {
        FindRepairRecipe find = { this, item };
        BSTArray<BGSConstructibleObject*, BSTArrayHeapAllocator>& recipes = DAT_1458cf080->recipes;
        BSTArray<BGSConstructibleObject*, BSTArrayHeapAllocator>::iterator it = recipes.begin();
        BSTArray<BGSConstructibleObject*, BSTArrayHeapAllocator>::iterator end = recipes.end();
        for (; it != end; ++it) {
            if (*it && !find(*it)) {
                break;
            }
        }
    }
}
}   // namespace f4m_140ba36d0

// @f4 0x140ba37b0
// PowerArmorModMenu::PopulateInventoryItemObj   powerarmormodmenu.cpp:281
namespace f4m_140ba37c0 {
namespace Scaleform {
namespace GFx {

// src: Scaleform GFx SDK, value layout and type constants
class Value {
public:
    enum {
        UIntType = 4,
        DisplayObjectType = 10,
        ManagedBitShift = 6,
        TypeMask = 0x8F
    };

    class ObjectInterface {
    public:
        bool Value_ObjectInterface_SetMember(void* object, const char* name, const Value* value, bool displayObject) throw();
        void Value_ObjectInterface_ObjectRelease(Value* value, void* object) throw();
    };

    explicit Value(unsigned int number) throw() : interface(0), type(UIntType) {
        data.integer = number;
    }

    ~Value() throw() {
        if (IsManagedValue()) {
            interface->Value_ObjectInterface_ObjectRelease(this, data.object);
        }
    }

    bool IsManagedValue() const throw() {
        return (type >> ManagedBitShift) & 1;
    }

    bool IsDisplayObject() const throw() {
        return (type & TypeMask) == DisplayObjectType;
    }

    bool SetMember(const char* name, const Value& value) throw() {
        return interface->Value_ObjectInterface_SetMember(data.object, name, &value, IsDisplayObject());
    }

    ObjectInterface* interface;
    unsigned int type;
    union {
        unsigned int integer;
        void* object;
    } data;
};

}
}

struct SelectionKey {
    unsigned int id;
};

struct SelectionContext;

class PowerArmorModMenu {
public:
    virtual void UnusedSlot0();
    virtual void UnusedSlot1();
    virtual void UnusedSlot2();
    virtual void UnusedSlot3();
    virtual void UnusedSlot4();
    virtual void UnusedSlot5();
    virtual void UnusedSlot6();
    virtual void UnusedSlot7();
    virtual void UnusedSlot8();
    virtual void UnusedSlot9();
    virtual void UnusedSlot10();
    virtual void UnusedSlot11();
    virtual void UnusedSlot12();
    virtual void UnusedSlot13();
    virtual void UnusedSlot14();
    virtual void UnusedSlot15();
    virtual void UnusedSlot16();
    virtual void UnusedSlot17();
    virtual void UnusedSlot18();
    virtual void UnusedSlot19();
    virtual void UnusedSlot20();
    virtual void UnusedSlot21();
    virtual void UnusedSlot22();
    virtual void UnusedSlot23();
    virtual void UnusedSlot24();
    virtual void UnusedSlot25();
    virtual void UnusedSlot26();
    virtual void UnusedSlot27();
    virtual unsigned int GetSelectionValue(SelectionContext* context);
};

void ExamineMenu_PopulateInventoryItemObj(PowerArmorModMenu* menu, const SelectionKey* key) throw();
extern const char DAT_142d1a3b0[];

void PowerArmorModMenu_PopulateInventoryItemObj(PowerArmorModMenu* menu, const SelectionKey* key, SelectionContext* context,
    Scaleform::GFx::Value* display) {
    const SelectionKey selected = *key;
    ExamineMenu_PopulateInventoryItemObj(menu, &selected);
    Scaleform::GFx::Value value(menu->GetSelectionValue(context));
    display->SetMember(DAT_142d1a3b0, value);
}
}   // namespace f4m_140ba37c0

// @f4 0x140ba3860
// PowerArmorModMenu::PreDisplay   powerarmormodmenu.cpp:288
namespace f4m_140ba3870 {
class ProcessLists;

// src: RTTI (.?AVPowerArmorModMenu@@, a workbench menu); fields from this function; slot 40 is called with +0x548 set
class PowerArmorModMenuUpdateView {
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

    uint8_t unk008[0x2f0];
    void* furniture;       // 2F8 (the power armor reference)
    uint8_t unk300[0x248];
    void* pending;         // 548 (the pending change)
    uint8_t unk550[0x2f8];
    bool dirty;            // 848
};

extern ProcessLists* TaskQueueInterface_pInstance;   // the process lists (modding-community name)
void VatsEffectControl_ClearTargets();                 // ends the current inventory batch
void VatsEffectControl_Disable(bool flag);        // refreshes the inventory
void TESObjectREFR_RemoveTemporaryInventoryItems(void* reference);  // updates the reference's 3D
void TaskQueueInterface_QueueSyncPowerArmorFurnitureVisuals(ProcessLists* lists, void* reference, bool flag, void* change, bool a, bool b);  // queues the update

// src: RTTI (slot 5 of PowerArmorModMenu's vtable); the function's name is not known. When the menu is dirty,
// refreshes the inventory and the power armor's 3D, applies a pending change through slot 40, queues the update
// and clears the flag.
void PowerArmorModMenu_PreDisplay(PowerArmorModMenuUpdateView* menu)
{
    if (menu->dirty) {
        VatsEffectControl_ClearTargets();
        VatsEffectControl_Disable(true);
        TESObjectREFR_RemoveTemporaryInventoryItems(menu->furniture);
        if (menu->pending) {
            menu->v40();
        }
        TaskQueueInterface_QueueSyncPowerArmorFurnitureVisuals(TaskQueueInterface_pInstance, menu->furniture, true, &menu->pending, false, false);
        menu->dirty = false;
    }
}
}   // namespace f4m_140ba3870

// @f4 0x140ba38f0
// PowerArmorModMenu::QCurrentModChoiceData   powerarmormodmenu.cpp:314
namespace f4m_140ba3900 {
char* WorkbenchMenuBase_QCurrentModChoiceData();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* PowerArmorModMenu_QCurrentModChoiceData(char* arg0)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0x2F0));
    if (value1 != 0) {
        return (arg0 + 0x810);
    }
    return WorkbenchMenuBase_QCurrentModChoiceData();
}
}   // namespace f4m_140ba3900

// @f4 0x140ba3a70
// PowerArmorModMenu::RepairSelectedItem   powerarmormodmenu.cpp:589
namespace f4m_140ba3a80 {
// Placeholders stand for addresses the shared symbol map does not name.
extern "C" {
void* BGSInventoryInterface_RequestInventoryItem(void* table, const void* entry);
void* BGSInventoryItem_GetExtraDataAt(void* strings, uint16_t code);
bool ExtraDataList_IsDamaged(void* entry);
void SendHUDMessage_ShowHUDMessage(void* messageBox, int kind, bool confirm, bool enabled);
}

extern void* DAT_1458d4980;
extern void* DAT_143732368;

// One 32-byte entry of the menu's option list.
struct ModEntry
{
    uint64_t ident;
    uint32_t flags;          // bit 31: the name code lives in this entry
    uint32_t reserved;
    union {
        const uint16_t* externalCode;
        uint64_t inlineCode;
    } name;
};

extern ModEntry InventoryUserUIInterface_INVALID_ENTRY;

struct PowerArmorModMenu
{
    void (**vtable)(PowerArmorModMenu* self);   // entry 27 is the selection handler
    char padding[0x2f0 - sizeof(void*)];
    uint8_t selectionApplied;
    char gap[0x3d0 - 0x2f1];
    ModEntry* entries;
    char gap2[8];
    uint32_t entryCount;
    char tail[4];
    uint8_t useDefaultEntry;

    int ExamineMenu_GetSelectedIndex();
    void onModSelected();
};

// src: RTTI (PowerArmorModMenu, virtual slot 58)
void PowerArmorModMenu::onModSelected()
{
    const ModEntry* entry;
    int index = ExamineMenu_GetSelectedIndex();
    if (!useDefaultEntry && index >= 0 && static_cast<uint32_t>(index) < entryCount)
        entry = reinterpret_cast<const ModEntry*>(
            reinterpret_cast<uintptr_t>(entries) + (static_cast<uint64_t>(static_cast<uint32_t>(index)) << 5));
    else
        entry = &InventoryUserUIInterface_INVALID_ENTRY;

    void* strings = BGSInventoryInterface_RequestInventoryItem(DAT_1458d4980, entry);
    if (strings)
    {
        const uint16_t* code;
        if (entry->flags & 0x80000000u)
            code = reinterpret_cast<const uint16_t*>(&entry->name.inlineCode);
        else
            code = entry->name.externalCode;
        void* found = BGSInventoryItem_GetExtraDataAt(strings, *code);
        if (ExtraDataList_IsDamaged(found))
        {
            selectionApplied = 1;
            vtable[27](this);
            return;
        }
        SendHUDMessage_ShowHUDMessage(DAT_143732368, 0, true, true);
    }
}
}   // namespace f4m_140ba3a80

// @f4 0x140ba3c20
// PowerArmorModMenu::ShowBuildFailureMessage   powerarmormodmenu.cpp:360
namespace f4m_140ba3c30 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* apInstanceBuffer, unsigned* apuiInitFence) throw();
extern void* MemoryManager_Allocate(MemoryManager* self, unsigned __int64 aSize, unsigned auiAlignment, bool abAlignmentRequired) throw();

__forceinline void* HeapAllocate(unsigned __int64 aSize) throw()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, aSize, 0, false);
}

class TESForm;
class ExamineMenu;
class BGSInventoryItem;
class BGSInventoryInterface;
class ExtraDataList;

template<class T1, class T2> struct BSTTuple {
    T1 first;
    T2 second;
};

class BGSTypedFormValuePair {
public:
    union SharedVal {
        unsigned int i;
        float f;
    };
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T* begin() const throw() { return !size ? 0 : static_cast<const T*>(data); }
    const T* end() const throw() { return !size ? 0 : static_cast<const T*>(data) + size; }
};

typedef BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> RequiredItemArray;

class ExamineConfirmMenu {
public:
    struct InitData {
        char pad[0x58];
        static void* operator new(size_t aSize) throw() { return HeapAllocate(aSize); }
    };
    struct InitDataRepairFailure : InitData {
        InitDataRepairFailure(const RequiredItemArray& arRequiredItems) throw();
    };
    class ICallback {
    public:
        const void* vtable;
    };
};

extern const void* DAT_142d24488[];

struct InventoryUserUIInterfaceEntry {
    unsigned int invHandle;
    unsigned int pad04;
    unsigned int stackCapacityAndLocal;
    unsigned int pad0c;
    union {
        unsigned short* heapStackIndex;
        unsigned short localStackIndex[4];
    };
    unsigned int stackCount;
    const unsigned short* QStackIndex() const throw() {
        return (stackCapacityAndLocal & 0x80000000) ? localStackIndex : heapStackIndex;
    }
};

extern InventoryUserUIInterfaceEntry InventoryUserUIInterface_INVALID_ENTRY;
extern BGSInventoryInterface* DAT_1458d4980;
extern const char* DAT_143732368;

extern int ExamineMenu_GetSelectedIndex(const ExamineMenu* self) throw();
extern const BGSInventoryItem* BGSInventoryInterface_RequestInventoryItem(const BGSInventoryInterface* self, const unsigned int& arHandleID) throw();
extern const ExtraDataList* BGSInventoryItem_GetExtraDataAt(const BGSInventoryItem* self, unsigned int auiIndex) throw();
extern bool ExtraDataList_IsDamaged(const ExtraDataList* self) throw();
extern void SendHUDMessage_ShowHUDMessage(const char* apcMessageA, const char* apcSoundA, bool abThrottle, bool abWarning) throw();
extern void ExamineMenu_ShowConfirmMenu(ExamineMenu* self, ExamineConfirmMenu::InitData* apData, ExamineConfirmMenu::ICallback* apCallback) throw();

class WorkbenchMenuBase {
public:
    struct ModChoiceData {
        char pad0[0x10];
        const RequiredItemArray* pRequiredItems;
        char pad18[0x20];
    };
    virtual ~WorkbenchMenuBase();
protected:
    virtual void ShowBuildFailureMessage();
};

class ExamineMenu : public WorkbenchMenuBase {
public:
    char pad008[0x2e8];
    bool bShowingBuildFailure;
    char pad2f1[0xdf];
    BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator> invInterfaceEntries;
    bool bInvalidSelection;
    char pad3e9[0x427];
};

class PowerArmorModMenu;

struct RepairFailureCallback : ExamineConfirmMenu::ICallback {
    PowerArmorModMenu* pMenu;
    __forceinline RepairFailureCallback(PowerArmorModMenu* apMenu) throw() : pMenu(apMenu) { vtable = DAT_142d24488; }
    static void* operator new(size_t aSize) throw() { return HeapAllocate(aSize); }
};

struct RepairFailureLambda {
    ExamineConfirmMenu::InitData** ppinitData;
    PowerArmorModMenu* pMenu;
};
extern int lambda_d42321dd_op_call(const RepairFailureLambda* self, TESForm* apForm, BGSTypedFormValuePair::SharedVal aValue) throw();

class PowerArmorModMenu : public ExamineMenu {
public:
    WorkbenchMenuBase::ModChoiceData RepairData;
    bool bQueuedPreviewedPieceAttach;
protected:
    virtual void ShowBuildFailureMessage();
};

// src: PC_PDB_2019 0x140ba3c30
void PowerArmorModMenu::ShowBuildFailureMessage()
{
    if (bShowingBuildFailure) {
        int index = ExamineMenu_GetSelectedIndex(this);
        const InventoryUserUIInterfaceEntry& entry =
            (!bInvalidSelection && index >= 0 && (unsigned)index < invInterfaceEntries.size)
                ? static_cast<InventoryUserUIInterfaceEntry*>(invInterfaceEntries.data)[(unsigned)index]
                : InventoryUserUIInterface_INVALID_ENTRY;
        const BGSInventoryItem* item = BGSInventoryInterface_RequestInventoryItem(DAT_1458d4980, entry.invHandle);
        if (item) {
            if (!ExtraDataList_IsDamaged(BGSInventoryItem_GetExtraDataAt(item, entry.QStackIndex()[0]))) {
                SendHUDMessage_ShowHUDMessage(DAT_143732368, 0, true, true);
            } else {
                ExamineConfirmMenu::InitData* pinitData = new ExamineConfirmMenu::InitDataRepairFailure(*RepairData.pRequiredItems);
                RepairFailureLambda lambda = { &pinitData, this };
                if (const RequiredItemArray* pItems = RepairData.pRequiredItems) {
                    for (const BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>* it = pItems->begin(), *last = pItems->end(); it != last; ++it) {
                        if (!lambda_d42321dd_op_call(&lambda, it->first, it->second))
                            break;
                    }
                }
                ExamineMenu_ShowConfirmMenu(this, pinitData, new RepairFailureCallback(this));
            }
            bShowingBuildFailure = false;
        }
    } else {
        WorkbenchMenuBase::ShowBuildFailureMessage();
    }
}
}   // namespace f4m_140ba3c30

// @f4 0x140ba3e10
// PowerArmorModMenu::ShowCurrent3D   powerarmormodmenu.cpp:445
namespace f4m_140ba3e20 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

class MemoryManager {
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence) throw();
public:
    void Deallocate(void* apMem, bool abAligned) throw();

    static MemoryManager& GetSingleton() throw() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980;
    }
};

class DynamicMemoryManagementPol {};

template <class CharT, int Size, class AllocPolicy>
class BSStringT {
public:
    BSStringT() throw() : pString(0), usSize(0), usMaxSize(0) {}
    ~BSStringT() throw() {
        CharT* str = pString;
        if (str) {
            MemoryManager::GetSingleton().Deallocate(str, false);
        }
    }
    CharT* pString;
    uint16_t usSize;
    uint16_t usMaxSize;
};

class TESForm;

class TESDescription {
public:
    void GetDescription(BSStringT<char, -1, DynamicMemoryManagementPol>& arOut, const TESForm* apForm) const throw();
};

namespace BGSMod {
    namespace Attachment {
        class Mod {
        public:
            uint8_t pad[0x30];
            TESDescription kDescription;
        };
    }
}

class ExtraDataList {
public:
    BGSMod::Attachment::Mod* GetLegendaryMod() const throw();
};

class BGSInventoryItem {
public:
    const char* GetDisplayFullName(unsigned int auiStackID) const throw();
    const ExtraDataList* GetExtraDataAt(unsigned int auiStackID) const throw();
};

namespace Scaleform {
    namespace GFx {
        class Value {
        public:
            enum ValueType {
                VT_Undefined = 0,
                VT_String = 6,
                VT_DisplayObject = 10,
                VT_ManagedBit = 0x40,
                VT_TypeMask = 0x8F
            };

            class ObjectInterface {
            public:
                void ObjectRelease(Value* pval, void* pdata) throw();
                bool SetMember(void* pdata, const char* name, const Value& val, bool isdobj) throw();
            };

            Value(const char* pstr) throw() : pObjectInterface(0), Type(VT_String) {
                mValue.pString = pstr;
            }

            ~Value() throw() {
                if (IsManagedValue()) {
                    pObjectInterface->ObjectRelease(this, mValue.pData);
                }
            }

            bool IsManagedValue() const throw() {
                return managed != 0;
            }

            bool SetMember(const char* name, const Value& val) throw() {
                return pObjectInterface->SetMember(
                    mValue.pData,
                    name,
                    val,
                    (Type & VT_TypeMask) == VT_DisplayObject);
            }

            ObjectInterface* pObjectInterface;
            union {
                uint32_t Type;
                struct {
                    uint32_t typeLow : 6;
                    uint32_t managed : 1;
                };
            };
            union {
                void* pData;
                const char* pString;
            } mValue;
        };
    }
}

namespace UIUtils {
    void SetText(Scaleform::GFx::Value& arValue, const char* apText, bool abHTML, bool abSetFromCode) throw();
}

class ExamineMenu {
protected:
    BGSInventoryItem* GetModdedInventoryItem() throw();

public:
    virtual ~ExamineMenu();
    uint8_t pad0[0x18];
    Scaleform::GFx::Value MenuObj;
    uint8_t pad1[0x470];
    Scaleform::GFx::Value ItemName_tf;
};

class PowerArmorModMenu : public ExamineMenu {
protected:
    virtual void ShowCurrent3D();
};

// src: PC_PDB_2019 0x140ba3e20
void PowerArmorModMenu::ShowCurrent3D() {
    const char* itemName = GetModdedInventoryItem() ? GetModdedInventoryItem()->GetDisplayFullName(0) : "";
    UIUtils::SetText(ItemName_tf, itemName, true, true);

    BSStringT<char, -1, DynamicMemoryManagementPol> description;
    BGSInventoryItem* item = GetModdedInventoryItem();
    if (item) {
        const ExtraDataList* extra = item->GetExtraDataAt(0);
        BGSMod::Attachment::Mod* legendaryMod = extra->GetLegendaryMod();
        if (legendaryMod) {
            legendaryMod->kDescription.GetDescription(description, 0);
        }
        MenuObj.SetMember("legendaryItemDescription", Scaleform::GFx::Value(description.pString ? description.pString : ""));
    }
}
}   // namespace f4m_140ba3e20

// @f4 0x140ba3f60
// PowerArmorModMenu::ToggleItemEquipped   powerarmormodmenu.cpp:463
namespace f4m_140ba3f70 {
struct PowerArmorModEntry_140ba3f70 {
    char unknown[0x20];
};

struct PowerArmorModEntries_140ba3f70 {
    BSTArrayHeapAllocator storage;
    BSTArrayBase elements;
};

extern const PowerArmorModEntry_140ba3f70 InventoryUserUIInterface_INVALID_ENTRY;

struct PowerArmorModMenu {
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
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual int SelectMod(const PowerArmorModEntry_140ba3f70& entry);

    char unknown[0x3c8];
    PowerArmorModEntries_140ba3f70 mods;
    bool useDefault;

    void PowerArmorModMenu_ToggleItemEquipped();
};

int ExamineMenu_GetSelectedIndex(PowerArmorModMenu* menu);
void PowerArmorModMenu_UnequipSelectedItem(PowerArmorModMenu* menu);
void PowerArmorModMenu_EquipSelectedItem(PowerArmorModMenu* menu);

void PowerArmorModMenu::PowerArmorModMenu_ToggleItemEquipped()
{
    const int selectedIndex = ExamineMenu_GetSelectedIndex(this);
    const PowerArmorModEntry_140ba3f70* entry;
    if (!useDefault && selectedIndex >= 0 && static_cast<unsigned>(selectedIndex) < mods.elements.size) {
        entry = static_cast<const PowerArmorModEntry_140ba3f70*>(mods.storage.data) + static_cast<unsigned>(selectedIndex);
    } else {
        entry = &InventoryUserUIInterface_INVALID_ENTRY;
    }
    if (SelectMod(*entry) == 1) {
        PowerArmorModMenu_UnequipSelectedItem(this);
    } else {
        PowerArmorModMenu_EquipSelectedItem(this);
    }
}
}   // namespace f4m_140ba3f70

// @f4 0x140ba3fd0
// PowerArmorModMenu::UpdateModChoiceList   powerarmormodmenu.cpp:471
namespace f4m_140ba3fe0 {
class Menu_140ba3fe0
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
    virtual void* Get();
    virtual void Apply(void* a, void* b);

    void PowerArmorModMenu_UpdateModChoiceList();
    void ExamineMenu_UpdateModChoiceList();

    char pad08[0x440 - 0x8];
    void* field440;         // 0x440
    char pad448[0x450 - 0x448];
    uint32_t field450;      // 0x450
    char pad454[0x508 - 0x454];
    char sub508[8];         // 0x508
};

void Menu_140ba3fe0::PowerArmorModMenu_UpdateModChoiceList()
{
    if (field440)
        field450 = 0;
    Apply(Get(), sub508);
    ExamineMenu_UpdateModChoiceList();
}
}   // namespace f4m_140ba3fe0

// @f4 0x140ba4aa0
// <lambda_f659dd12ac7d47022ae47b8cdf17eaa2>::operator()   powerarmormodmenu.cpp:215
namespace f4m_140ba4ab0 {
struct Handle {
    void* value;
};

void Template_Item_ForEachUniqueAttachmentInHierarchy(void* owner, Handle* handle);

// lambda_f659dd12_op_call: passes a copy of a handle to the owner and reports success.  src: reasoned name (placeholder kept)
int lambda_f659dd12_op_call(const Handle* handle, void* owner)
{
    Handle copy = *handle;
    Template_Item_ForEachUniqueAttachmentInHierarchy(owner, &copy);
    return 1;
}
}   // namespace f4m_140ba4ab0

// @f4 0x140ba4c30
// <lambda_cf9576ac3dd65d4f5c3d3e3f991b498b>::operator()   powerarmormodmenu.cpp:216
namespace f4m_140ba4c40 {
struct Target;
void AddUnique_f(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_cf9576ac_op_call(Target** slot)
{
    AddUnique_f(*slot);
    return 1;
}
}   // namespace f4m_140ba4c40

// @f4 0x140ba4c70
// <lambda_bfd0e16ac50f491fa20cf96622920f6b>::operator()   powerarmormodmenu.cpp:262
namespace f4m_140ba4c80 {
void BGSConstructibleObject_CalcRequiredItemListForTier(uint64_t, uint64_t, uint64_t);

uint64_t lambda_bfd0e16a_op_call(uint64_t *argument1,int64_t argument2)



{

  if (*(int64_t *)(argument2 + 0x60) == **(int64_t **)*argument1) {

    *(int64_t *)(argument1[1] + 0x818) = argument2;

    BGSConstructibleObject_CalcRequiredItemListForTier((uint64_t)(argument2),(uint64_t)(argument1[1] + 0x820),(uint64_t)(0));

    return 0;

  }

  return 1;

}
}   // namespace f4m_140ba4c80

// @f4 0x140ba4fa0
// <lambda_e5813745caa3e6f0101d741851ccb3c7>::operator()   powerarmormodmenu.cpp:387
namespace f4m_140ba4fb0 {
struct Form_140ba4fb0
{
    char pad00[0x1a];
    uint8_t type;               // 0x1a
    char pad1b[0x158 - 0x1b];
    void* field158;             // 0x158
};

struct ListNode_140ba4fb0
{
    char pad00[0x10];
    ListNode_140ba4fb0* next;   // 0x10
    char pad18[8];
    int value;                  // 0x20
};

struct Args_140ba4fb0
{
    Form_140ba4fb0* form;       // 0x00
    ListNode_140ba4fb0* list;   // 0x08
};

struct Source_140ba4fb0
{
    Form_140ba4fb0* form;       // 0x00
};

int BGSTypedFormValuePair_GetFormValue(void* a, Form_140ba4fb0* b);

template <class F>
inline int VisitList_140ba4fb0(ListNode_140ba4fb0* node, F& visitor)
{
    int result = 1;
    do {
        if (!node)
            break;
        result = visitor(node);
        node = node->next;
    } while (result == 1);
    return result;
}

struct SumValues_140ba4fb0
{
    int* total;
    int operator()(ListNode_140ba4fb0* node) { *total += node->value; return 1; }
};

struct Owner_140ba4fb0
{
    Source_140ba4fb0* source;   // 0x00
    int* dest;                  // 0x08
    int lambda_e5813745_op_call(Args_140ba4fb0* args);
};

int Owner_140ba4fb0::lambda_e5813745_op_call(Args_140ba4fb0* args)
{
    Form_140ba4fb0* a = args->form;
    int result = 0;
    Form_140ba4fb0* first = (a && a->type == 0x23) ? a : 0;
    Form_140ba4fb0* b = source->form;
    Form_140ba4fb0* second = (b && b->type == 8) ? b : 0;
    if (first && second)
    {
        result = BGSTypedFormValuePair_GetFormValue(first->field158, second);
        if (result)
        {
            int sum = 0;
            SumValues_140ba4fb0 f = { &sum };
            VisitList_140ba4fb0(args->list, f);
            result *= sum;
        }
    }
    else if (a == b)
    {
        SumValues_140ba4fb0 f = { &result };
        VisitList_140ba4fb0(args->list, f);
    }
    *dest += result;
    return 1;
}
}   // namespace f4m_140ba4fb0

// @f4 0x140ba50c0
// <lambda_765d97b0f64a83a3fe890b19c175befb>::operator()   powerarmormodmenu.cpp:490
namespace f4m_140ba50d0 {
struct Form_140ba50d0
{
    uint8_t unk00[0x1a];
    uint8_t formType; // 0x1a
};

// A temporary built and destroyed around the call.
struct Temp_140ba50d0
{
    uint8_t unk00[0x10];
};

void BGSInventoryItem_ctor(Temp_140ba50d0* temp); // constructor
void BGSInventoryItem_dtor(Temp_140ba50d0* temp); // destructor
void TESObjectREFR_AddTemporaryInventoryItem(void* manager, Temp_140ba50d0* temp);

extern void* pPlayer;

struct Object_140ba50d0
{
    int lambda_765d97b0_op_call(Form_140ba50d0** form);
};

int Object_140ba50d0::lambda_765d97b0_op_call(Form_140ba50d0** form)
{
    if ((*form)->formType == 0x1d)
    {
        Temp_140ba50d0 temp;
        BGSInventoryItem_ctor(&temp);
        TESObjectREFR_AddTemporaryInventoryItem(pPlayer, &temp);
        BGSInventoryItem_dtor(&temp);
    }
    return 1;
}
}   // namespace f4m_140ba50d0

// @f4 0x140ba5110
// <lambda_765d97b0f64a83a3fe890b19c175befb>::<helper_func_cdecl>   powerarmormodmenu.cpp:497
namespace f4m_140ba5120 {
// The object being inspected.
struct Object
{
    unsigned char pad1a[0x1a];
    uint8_t type;             // 0x1a
};

// The owner.
struct Self
{
    Object* field0;           // 0x00
};

// The temporary reference pair.
struct Temp
{
    void* object;             // 0x00
    void* ref;                // 0x08
};

extern "C" void* pPlayer;
extern "C" void BGSInventoryItem_ctor(Temp* temp, Self* self);
extern "C" void BGSInventoryItem_dtor(Temp* temp);
extern "C" void TESObjectREFR_AddTemporaryInventoryItem(void* owner, Temp* temp);

// Reports the object when it is the expected type.
extern "C" int32_t lambda_765d97b0(Self* self)
{
    Object* object = self->field0;
    if (object->type == 0x1d)
    {
        Temp temp;
        BGSInventoryItem_ctor(&temp, self);
        TESObjectREFR_AddTemporaryInventoryItem(pPlayer, &temp);
        BGSInventoryItem_dtor(&temp);
    }
    return 1;
}
}   // namespace f4m_140ba5120

// @f4 0x140ba5180
// <lambda_636a6957434ed18b1fa3f6d1d1535fbb>::operator()   powerarmormodmenu.cpp:524
namespace f4m_140ba5190 {
uint8_t ExtraDataList_IsBroken(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_636a6957_op_call(char* arg0, char* arg1, uint32_t arg2)
{
    char* value1 = *reinterpret_cast<char**>((arg1 + 0x18));
    uint8_t result2 = ExtraDataList_IsBroken(value1);
    if (result2 == 0) {
        char* value3 = *reinterpret_cast<char**>(arg0);
        *reinterpret_cast<uint32_t*>(value3) = arg2;
    }
    char* value5 = *reinterpret_cast<char**>(arg0);
    uint32_t value6 = *reinterpret_cast<uint32_t*>(value5);
    bool value7 = value6 == 0xFFFFFFFF;
    return value7;
}
}   // namespace f4m_140ba5190

// @f4 0x140ba51e0
// <lambda_018e1382938a8e5e720b416969a24958>::operator()   powerarmormodmenu.cpp:554
namespace f4m_140ba51f0 {
// addr: 0x140ba51f0
// src: public symbol name, PC_PDB_2019 0x140ba51f0 (Game/Interface/Menus/PowerArmorModMenu.cpp)
// Lambda operator for each inventory handle: when the handle's item is the captured item, walks its stacks
// with a second lambda, then advances the captured index and keeps going while no entry has been selected.

struct BGSInventoryItem_140ba51f0;
struct BGSInventoryInterface_140ba51f0;

// BGSInventoryInterface::RequestInventoryItem
const BGSInventoryItem_140ba51f0* BGSInventoryInterface_RequestInventoryItem(const BGSInventoryInterface_140ba51f0* apThis, const uint32_t& auiHandleID);

extern BGSInventoryInterface_140ba51f0* DAT_1458d4980;   // BGSInventoryInterface singleton

enum ForEachResult_140ba51f0
{
    kStop_140ba51f0 = 0,
    kContinue_140ba51f0 = 1
};

// the outer lambda's captures, all by reference
struct ModEntryCaptures_140ba51f0
{
    const BGSInventoryItem_140ba51f0** ppItem;   // 00
    void* pEntries;                              // 08
    int* piSelectedIndex;                        // 10
    int* piCurrentIndex;                         // 18
};

// the stack lambda's view of the outer captures
struct ModEntryContext_140ba51f0
{
    void* pEntries;          // 00
    int* piSelectedIndex;    // 08
    int* piCurrentIndex;     // 10
};

// the captures of the lambda passed to ForEachStack, all by reference
struct StackCaptures_140ba51f0
{
    const uint32_t* pHandleID;                  // 00
    uint32_t* puiStackIndex;                    // 08
    uint32_t* puiStackCount;                    // 10
    ModEntryContext_140ba51f0* pContext;        // 18
};

// BGSInventoryItem::ForEachStack with the stack lambda (template instance)
void BGSInventoryItem_ForEachStack(const BGSInventoryItem_140ba51f0* apItem, StackCaptures_140ba51f0& arFunctor);

ForEachResult_140ba51f0 lambda_018e1382_op_call(const ModEntryCaptures_140ba51f0* apCaptures, const uint32_t* apEntry)
{
    const uint32_t& arEntry = *apEntry;
    if (BGSInventoryInterface_RequestInventoryItem(DAT_1458d4980, arEntry) == *apCaptures->ppItem)
    {
        ModEntryContext_140ba51f0 context = { apCaptures->pEntries, apCaptures->piSelectedIndex, apCaptures->piCurrentIndex };
        const BGSInventoryItem_140ba51f0* pItem = BGSInventoryInterface_RequestInventoryItem(DAT_1458d4980, arEntry);
        if (pItem)
        {
            uint32_t uiStackIndex = 0;
            uint32_t uiStackCount = 0;
            StackCaptures_140ba51f0 functor = { &arEntry, &uiStackIndex, &uiStackCount, &context };
            BGSInventoryItem_ForEachStack(pItem, functor);
        }
    }
    ++*apCaptures->piCurrentIndex;
    return *apCaptures->piSelectedIndex == -1 ? kContinue_140ba51f0 : kStop_140ba51f0;
}
}   // namespace f4m_140ba51f0

// @f4 0x140ba52c0
// <lambda_4bb371bd0217a5253afdfdcd60bb15e6>::operator()   powerarmormodmenu.cpp:558
namespace f4m_140ba52d0 {
bool ExtraDataList_CompareListForUI(void* a, void* b);

struct Item_140ba52d0
{
    uint8_t unk00[0x18];
    void*   key; // 0x18
};

// A search functor: copies the fallback into the result unless the item matches; stops once the result is set.
struct Finder_140ba52d0
{
    int lambda_4bb371bd_op_call(Item_140ba52d0* item);

    void**   target;   // 0x00
    int32_t* result;   // 0x08
    int32_t* fallback; // 0x10
};

int Finder_140ba52d0::lambda_4bb371bd_op_call(Item_140ba52d0* item)
{
    void* t = *target;
    if (!ExtraDataList_CompareListForUI(item->key, t))
    {
        *result = *fallback;
    }
    return *result == -1;
}
}   // namespace f4m_140ba52d0

// @f4 0x140ba5370
// <lambda_72b34d25fa912c836fc59ad7ed4db3e3>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140ba5380 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_72b34d25_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ba5380

// @f4 0x140ba53f0
// <lambda_8a42e4301c83e47c57504e43a66dc5cf>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140ba5400 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_8a42e430_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ba5400

// @f4 0x140ba5470
// <lambda_79b31cbf7caa7b5914b8d5e4b7d0e8d2>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140ba5480 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_79b31cbf_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ba5480

// @f4 0x140ba54f0
// <lambda_18068cee487bed5c95bd0149c00704c1>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140ba5500 {
extern unsigned char* DAT_1458cf070;
void BSResource_Streamer_RescheduleEntry_4(void* apList, void* apObject, unsigned int auiValue);

bool lambda_18068cee_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_4(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ba5500

// @f4 0x140ba5570
// <lambda_a7228b2d7fa837a62e087281cbdb70d6>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140ba5580 {
struct Manager_140ba5580
{
    uint8_t unk000[0x200];
    uint8_t queue[1]; // 0x200
};

extern Manager_140ba5580* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_5(void* queue, void* item, uint32_t id);

struct Visitor_140ba5580
{
    bool lambda_a7228b2d_op_call(void* const& item);

    uint32_t id; // 0x00
};

// Queues the item under this visitor's id, when there is one; always asks to continue.
bool Visitor_140ba5580::lambda_a7228b2d_op_call(void* const& item)
{
    if (item)
    {
        BSResource_Streamer_RescheduleEntry_5(DAT_1438ccfd8->queue, item, id);
    }
    return false;
}
}   // namespace f4m_140ba5580

// @f4 0x140ba5600
// <lambda_fea6ddc8b5c611caa38cc339158a16ae>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140ba5610 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140ba5610 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140ba5610 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140ba5610* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140ba5610* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_fea6ddc8_op_call(void* context, Entry140ba5610** item)
{
    EntryManager140ba5610* manager = DAT_1438ccfd0;
    Entry140ba5610* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140ba5610

// @f4 0x140ba5650
// <lambda_fea6ddc8b5c611caa38cc339158a16ae>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140ba5660 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_fea6ddc8(ManagedObject* const& object)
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
}   // namespace f4m_140ba5660

// @f4 0x140ba56b0
// <lambda_471349ac1f89b872898f4999611f16a2>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140ba56c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_471349ac_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140ba56c0

// @f4 0x140ba5700
// <lambda_471349ac1f89b872898f4999611f16a2>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140ba5710 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_471349ac(ManagedObject* const& object)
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
}   // namespace f4m_140ba5710

// @f4 0x140ba5760
// <lambda_8975477396be2dfd729e051b930de5f3>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140ba5770 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_89754773_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140ba5770

// @f4 0x140ba5780
// <lambda_8975477396be2dfd729e051b930de5f3>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140ba5790 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458d0800;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_89754773(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1458d0800, sink);
    return true;
}
}   // namespace f4m_140ba5790

// @f4 0x140ba57b0
// <lambda_9bd3cf75b46b0d9498d5c5c674ea9ab8>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140ba57c0 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_9bd3cf75_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140ba57c0

// @f4 0x140ba57d0
// <lambda_9bd3cf75b46b0d9498d5c5c674ea9ab8>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140ba57e0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458cf070;
void BSResource_EntryDB_Force_2(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_9bd3cf75(EventSink* sink)
{
    BSResource_EntryDB_Force_2(DAT_1458cf070, sink);
    return true;
}
}   // namespace f4m_140ba57e0

// @f4 0x140ba5820
// <lambda_82e9d54e346cae7b78ca5950310fb87c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140ba5830 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force_3(void* database, void** handle);

bool lambda_82e9d54e_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_3(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140ba5830

// @f4 0x140ba5840
// <lambda_82e9d54e346cae7b78ca5950310fb87c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140ba5850 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force_3(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_82e9d54e(EventSink* sink)
{
    BSResource_EntryDB_Force_3(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140ba5850

// @f4 0x140ba59d0
// <lambda_9189089c2e9660694f745e0cfa3427c6>::operator()   bgsmod_template.h:276
namespace f4m_140ba59e0 {
class BGSKeyword {
public:
    enum KeywordType {
        kTypeAttachPoint = 2
    };
    static BGSKeyword* GetTypedKeywordByIndex(KeywordType type, uint16_t index);
};

namespace BGSMod {
namespace Attachment {
class Mod {
public:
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
    uint16_t attachPointIndex;
};
}
}

namespace BSCRC32 {
void GenerateCRC(uint32_t& crc, uint64_t data, uint32_t seed);
}

template <class T, class Allocator> class BSTArray;
template <class T, class Allocator> uint32_t AddUnique(BSTArray<T, Allocator>& array, T const& item);

struct BSTScatterTableDefaultKVStorage {};
template <class Key> struct BSTScatterTableDefaultHashPolicy {
    static uint32_t ComputeHash(Key const& key) {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, (uint64_t)key, 0);
        return crc;
    }
};
template <class Key, class Value, class Storage> struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};
template <class Entry> class BSTScatterTableScrapAllocator {};
template <class Key, class Value, class Storage, class Hash, class Alloc, int N> struct BSTScatterTableTraits {};

template <class Traits> struct BSTScatterTableKernel {
    struct NoOpPreviousValueFunctor {};
    template <class Functor>
    bool SetAt(BSTScatterTableEntry<BGSKeyword*, uint32_t, BSTScatterTableDefaultKVStorage>* entries, uint32_t hash,
               BGSKeyword* const& key, const uint32_t& value, Functor& functor);
};

template <class Traits> class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
private:
    void Rehash();
public:
    typedef BSTScatterTableEntry<BGSKeyword*, uint32_t, BSTScatterTableDefaultKVStorage> Entry;
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeIndex;
    uint32_t freeCount;
    Entry* endSentinel;
    uint64_t unk18;
    Entry* entries;

    Entry* FindEntry(BGSKeyword* const& key) const {
        uint32_t h = BSTScatterTableDefaultHashPolicy<BGSKeyword*>::ComputeHash(key);
        Entry* e = 0;
        if (entries) {
            Entry* p = &entries[h & (capacity - 1)];
            if (p && p->next) {
                do {
                    if (p->key == key) {
                        e = p;
                        break;
                    }
                    p = p->next;
                } while (p && p != endSentinel);
            }
        }
        return e;
    }

    bool GetAt(BGSKeyword* const& key, uint32_t& out) const {
        Entry* e = FindEntry(key);
        bool found = (e != 0);
        if (found) {
            out = e->value;
        }
        return found;
    }

    __forceinline void Insert(BGSKeyword* key, BGSKeyword* const& keyRef, uint32_t const& value) {
        uint32_t h = BSTScatterTableDefaultHashPolicy<BGSKeyword*>::ComputeHash(key);
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor f;
        if (!SetAt(entries, h, keyRef, value, f)) {
            do {
                Rehash();
            } while (!SetAt(entries, h, keyRef, value, f));
        }
    }
};

typedef BSTScatterTableTraits<BGSKeyword*, uint32_t, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BGSKeyword*>,
    BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword*, uint32_t, BSTScatterTableDefaultKVStorage> >, 8> KeywordTraits;

struct PowerArmorModOwner {
    void* vftable;
    BSTScatterTableBase<KeywordTraits> attachPointMap;
};

struct PowerArmorModFilter {
    PowerArmorModOwner* owner;
    uint32_t* currentValue;
    uint32_t* result;
    BSTArray<BGSMod::Attachment::Mod*, BSScrapArrayAllocator>** mods;

    // src: PC_PDB_2019 0x140ba59e0
    uint32_t operator()(BGSMod::Attachment::Mod* const& arInst) const;
};

uint32_t PowerArmorModFilter::operator()(BGSMod::Attachment::Mod* const& arInst) const {
    if (arInst) {
        bool shouldAdd = true;
        BGSKeyword* pkeyword = BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::kTypeAttachPoint, arInst->attachPointIndex);
        BGSKeyword* keyRef = pkeyword;
        if (pkeyword) {
            uint32_t existingValue;
            if (owner->attachPointMap.GetAt(pkeyword, existingValue)) {
                shouldAdd = (existingValue == 0xFFFFFFFFu || existingValue == *currentValue);
            } else {
                owner->attachPointMap.Insert(pkeyword, keyRef, *currentValue);
            }
        }
        if (shouldAdd) {
            AddUnique(**mods, arInst);
            *result = 1;
        }
    }
    return *result;
}
}   // namespace f4m_140ba59e0

// @f4 0x140ba5bf0
// <lambda_ba7a0f48806842d8fc320557dc688a73>::operator()   tesobjectrefr.h:1042
namespace f4m_140ba5c00 {
struct Object_140ba5c00;
struct Object2_140ba5c00;
struct Object3_140ba5c00;
struct Object4_140ba5c00;
struct Object5_140ba5c00;

struct Object_140ba5c00
{
    Object3_140ba5c00* m0; // +0x0
};

struct Object2_140ba5c00
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

struct Object3_140ba5c00
{
    Object5_140ba5c00* m0; // +0x0
    Object4_140ba5c00* m8; // +0x8
};

struct Object4_140ba5c00
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object5_140ba5c00
{
    uint8_t pad0[0x1a];
    unsigned char m1a; // +0x1a
};

extern void* pPlayer;
void* BGSInventoryItem_ctor(void*, void*, void*);
void* BGSInventoryItem_dtor(void*);
void* TESObjectREFR_AddTemporaryInventoryItem(void*, void*);

int lambda_ba7a0f48_op_call(Object_140ba5c00* apArg1, Object2_140ba5c00* apArg2)
{
    unsigned char tmp[16];
    if (apArg2 != 0)
    {
        Object3_140ba5c00* value = apArg1->m0;
        int value2 = apArg2->m0;
        apArg1->m0->m0 = (Object5_140ba5c00*)apArg2->m8;
        if (value->m8 != 0)
        {
            value->m8->m20 = ((unsigned int)value2 < 1 ? 1 : value2);
        }
        if (apArg1->m0->m0->m1a == 0x1d)
        {
            BGSInventoryItem_ctor(tmp, apArg1->m0, value);
            TESObjectREFR_AddTemporaryInventoryItem(pPlayer, tmp);
            BGSInventoryItem_dtor(tmp);
        }
    }
    return 1;
}
}   // namespace f4m_140ba5c00

// @f4 0x140ba5c90
// <lambda_02fae3edf00f9f0e9ca57e53e32619eb>::operator()   inventoryuseruiinterface.h:105
namespace f4m_140ba5ca0 {
uint32_t HasNonpositiveType25Value(void* extraList);

struct SmallU16Arr {
    uint8_t pad00[0x08];
    uint32_t capacity;
    uint32_t pad0C;
    union {
        uint16_t* ptr;
        uint16_t inlineData[4];
    };
    uint32_t size;

    const uint16_t* GetData() const {
        return (capacity & 0x80000000u) ? inlineData : ptr;
    }
};

struct StackNode {
    uint8_t pad00[0x18];
    void* extraList;
};

struct VisitorCtx {
    const SmallU16Arr* indices;
    uint32_t* arrIdx;
    uint32_t* stackIdx;
    uint32_t** outStackIdx;
};

extern "C" uint32_t lambda_02fae3ed_op_call(VisitorCtx* self, const StackNode* stack) {
    uint32_t cont = 1;
    const uint16_t* data = self->indices->GetData();
    uint32_t curStack = *self->stackIdx;
    if (data[*self->arrIdx] == curStack) {
        uint32_t** outPtr = self->outStackIdx;
        if (!static_cast<uint8_t>(HasNonpositiveType25Value(stack->extraList))) {
            **outPtr = curStack;
        }
        cont = (**outPtr == 0xFFFFFFFFu) ? 1u : 0u;
        ++(*self->arrIdx);
        if (cont == 1 && *self->arrIdx == self->indices->size) {
            cont = 0;
        }
    }
    ++(*self->stackIdx);
    return cont;
}
}   // namespace f4m_140ba5ca0

// @f4 0x140ba5d60
// <lambda_8a9ad0e58934075848bbf27337d2ca79>::operator()   inventoryuseruiinterface.h:105
namespace f4m_140ba5d70 {
extern "C" bool ExtraDataList_CompareListForUI(void* a, void* b);

struct Cls_140ba5d70 {
    uint8_t* unk00;
    uint32_t* unk08;
    uint32_t* unk10;
    uint8_t* unk18;
};

struct Inner_140ba5d70 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t flags;
    uint16_t* data;
};

extern "C" uint32_t lambda_8a9ad0e5_op_call(Cls_140ba5d70* self, void* arg)
{
    uint32_t r8d = 1;
    Inner_140ba5d70* inner = reinterpret_cast<Inner_140ba5d70*>(self->unk00);
    uint16_t* r9;
    if (inner->flags & 0x80000000U) {
        r9 = reinterpret_cast<uint16_t*>(&inner->data);
    } else {
        r9 = inner->data;
    }
    uint32_t ecx = *self->unk08;
    uint32_t* rax = self->unk10;
    uint16_t edx = r9[ecx];
    if (edx == *rax) {
        uint8_t* rcx = *reinterpret_cast<uint8_t**>(reinterpret_cast<uint8_t*>(arg) + 0x18);
        uint8_t* rdi = self->unk18;
        uint8_t* rax2 = *reinterpret_cast<uint8_t**>(rdi);
        uint8_t* rdx = *reinterpret_cast<uint8_t**>(rax2);
        bool al = ExtraDataList_CompareListForUI(rcx, rdx);
        if (!al) {
            uint32_t* rax3 = *reinterpret_cast<uint32_t**>(rdi + 0x10);
            uint32_t* rcx2 = *reinterpret_cast<uint32_t**>(rdi + 8);
            *rcx2 = *rax3;
        }
        uint32_t* rax4 = *reinterpret_cast<uint32_t**>(rdi + 8);
        uint32_t r9d = 0;
        r8d = (*rax4 == 0xFFFFFFFFU) ? 1 : 0;
        uint32_t* rax5 = self->unk08;
        ++(*rax5);
        if (r8d == 1) {
            uint8_t* rcx3 = self->unk00;
            uint32_t* rdx2 = self->unk08;
            uint32_t ecx2 = *reinterpret_cast<uint32_t*>(rcx3 + 0x18);
            if (*rdx2 == ecx2) {
                r8d = r9d;
            }
        }
    }
    uint32_t* rcx4 = self->unk10;
    uint32_t eax = r8d;
    ++(*rcx4);
    return eax;
}
}   // namespace f4m_140ba5d70

// @f4 0x140ba5e90
// AddUnique<BGSMod::Attachment::Mod *,BSScrapArrayAllocator>   bstarrayalg.h:351
namespace f4m_140ba5ea0 {
// The array allocator that hands out blocks from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    void* scrapHeap;      // 0x00
    void* items;          // 0x08
    uint32_t capacity;    // 0x10
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapArrayAllocatorFunctor;

// One script functor the array keeps.  src: reasoned name
class ScriptFunctor;

// The array of script functors whose storage comes from a scrap heap.  src: reasoned name
class FunctorArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase base;    // 0x18

    inline uint32_t Find(ScriptFunctor* const& entry) const
    {
        uint32_t found = UINT32_MAX;
        for (uint32_t index = 0; index < base.size && found == UINT32_MAX; ++index)
        {
            if (static_cast<ScriptFunctor**>(items)[index] == entry)
                found = index;
        }
        return found;
    }

    inline uint32_t Append(ScriptFunctor* const& entry)
    {
        ScrapArrayAllocatorFunctor allocator(this);
        uint32_t index = base.AddUninitialized(allocator, capacity, sizeof(ScriptFunctor*));
        if (index != UINT32_MAX)
        {
            ScriptFunctor** slot = static_cast<ScriptFunctor**>(items) + index;
            if (slot)
                *slot = entry;
        }
        return index;
    }
};

uint32_t AddUnique_f(FunctorArray* array, ScriptFunctor* const& entry)
{
    uint32_t found = array->Find(entry);
    if (found == UINT32_MAX)
        found = array->Append(entry);
    return found;
}
}   // namespace f4m_140ba5ea0

// @f4 0x140ba5f40
// Find<BGSMod::Attachment::Mod *,ArrayEqualFunctor<BGSMod::Attachment::Mod *,BGSMod::Attachment::Mod *>,BSScrapArrayAllocator,BGSMod::Attachment::Mod *>   bstarrayalg.h:197
namespace f4m_140ba5f50 {
int32_t Find_f(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace f4m_140ba5f50

// @f4 0x140ba5f90
// Find<BGSMod::Attachment::Mod *,ArrayEqualFunctor<BGSMod::Attachment::Mod *,BGSMod::Attachment::Mod const *>,BSScrapArrayAllocator,BGSMod::Attachment::Mod const *>   bstarrayalg.h:197
namespace f4m_140ba5fa0 {
int32_t Find_2(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace f4m_140ba5fa0

// @f4 0x140ba5fe0
// Find<BGSMod::Attachment::Mod *,BSScrapArrayAllocator,BGSMod::Attachment::Mod *>   bstarrayalg.h:220
namespace f4m_140ba5ff0 {
struct LookupKey {
    const void* object;
};

struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int Find_3(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}
}   // namespace f4m_140ba5ff0

// @f4 0x140ba6030
// Find<BGSMod::Attachment::Mod *,BSScrapArrayAllocator,BGSMod::Attachment::Mod const *>   bstarrayalg.h:220
namespace f4m_140ba6040 {
struct LookupKey {
    const void* object;
};

struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int Find_4(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}
}   // namespace f4m_140ba6040

// @f4 0x140ba60f0
// BGSInventoryList::ForEach<<lambda_6fac978e7fbdd4a1c15f65c7c27d1521> >   bgsinventorylist.h:151
namespace f4m_140ba6100 {
struct BSReadWriteLock {
    void LockForRead();
    void UnlockRead();
};

template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

struct TESBoundObject {};
struct BGSInventoryItem {
    TESBoundObject* object;
    void* stackData;
};

template <class T>
class BSTArray {
public:
    T* data;
    uint32_t capacity;
    uint32_t pad0C;
    uint32_t size;

    bool empty() const { return size == 0; }
    T* begin() { return empty() ? nullptr : data; }
    const T* begin() const { return empty() ? nullptr : data; }
    T* end() { return empty() ? nullptr : data + size; }
    const T* end() const { return empty() ? nullptr : data + size; }
};

struct LambdaFunctor {
    TESBoundObject** const* target;
    BGSInventoryItem** result;
};

struct BGSInventoryList {
    char eventSource[0x58];
    BSTArray<BGSInventoryItem> DataA;
    float fCachedWeight;
    uint32_t hOwner;
    BSReadWriteLock RWLock;

    void ForEach(const LambdaFunctor& functor);
};

// src: PC_PDB_2019 0x140ba6100
// BGSInventoryList::ForEach<<lambda_6fac978e7fbdd4a1c15f65c7c27d1521> >
void BGSInventoryList::ForEach(const LambdaFunctor& functor)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> autoLock(RWLock);
    for (auto it = DataA.begin(), end = DataA.end(); it != end; ++it) {
        if (it->object == **functor.target) {
            *functor.result = it;
        }
        if (*functor.result) break;
    }
}
}   // namespace f4m_140ba6100

// @f4 0x140ba6180
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_765d97b0f64a83a3fe890b19c175befb> >   bstarray.h:712
namespace f4m_140ba6190 {
struct FormBase_140ba6190
{
    char pad00[0x1a];
    uint8_t formType;               // 0x1a
};

struct Entry_140ba6190
{
    FormBase_140ba6190* form;       // 0x00
    void* extra;                    // 0x08
};

struct Temp_140ba6190
{
    char pad[0x10];
};

struct List_140ba6190
{
    Entry_140ba6190* data;          // 0x00
    uint32_t capacity;              // 0x08
    uint32_t pad0c;
    uint32_t size;                  // 0x10

    Entry_140ba6190* begin() { return size == 0 ? 0 : data; }
    Entry_140ba6190* end() { return size == 0 ? 0 : data + size; }
};

void BGSInventoryItem_ctor(Temp_140ba6190* out, Entry_140ba6190* entry) throw();
void BGSInventoryItem_dtor(Temp_140ba6190* temp) throw();
void TESObjectREFR_AddTemporaryInventoryItem(void* target, Temp_140ba6190* temp) throw();
extern void* pPlayer;

int BSTArray_ForEach(List_140ba6190* list)
{
    Entry_140ba6190* it = list->begin();
    Entry_140ba6190* last = list->end();
    for (; it != last; ++it)
    {
        if (it->form->formType == 0x1d)
        {
            Temp_140ba6190 temp;
            BGSInventoryItem_ctor(&temp, it);
            TESObjectREFR_AddTemporaryInventoryItem(pPlayer, &temp);
            BGSInventoryItem_dtor(&temp);
        }
    }
    return 1;
}
}   // namespace f4m_140ba6190

// @f4 0x140ba61f0
// BGSInventoryList::ForEach<<lambda_765d97b0f64a83a3fe890b19c175befb> >   bgsinventorylist.h:151
namespace f4m_140ba6200 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140ba6200 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock140ba6200* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock140ba6200* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140ba6200 {
    explicit ReadLockGuard140ba6200(ReadWriteLock140ba6200* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard140ba6200() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock140ba6200* lock;
};

struct Collection140ba6200 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140ba6200 lock;  // 78

    void BGSInventoryList_ForEach(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach(void* items, void* argument) throw();

// Run BSTArray_ForEach on the items under the read lock.
void Collection140ba6200::BGSInventoryList_ForEach(void* argument)
{
    ReadLockGuard140ba6200 guard(&lock);
    BSTArray_ForEach(items, argument);
}
}   // namespace f4m_140ba6200

// @f4 0x140ba62b0
// BGSInventoryList::ForEach<<lambda_d5ab705b1029364e171b8830d703ed42> >   bgsinventorylist.h:151
namespace f4m_140ba62c0 {
struct SearchEntry {
    uint64_t key;
    uint64_t value;
};

struct SearchOwner {
    char reserved[0x58];
    void* entries;
    uint32_t capacity;
    uint32_t reserved2;
    uint32_t count;
    uint32_t reserved3;
    uint64_t reserved4;
    BSSpinLock lock;
};

struct SearchQuery {
    void** source;
    SearchEntry** result;
};

void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);

// Holds the owner's spin lock for the duration of a lookup.
struct ScopedLock {
    BSSpinLock* lock;

    ScopedLock(BSSpinLock* target) : lock(target) { BSReadWriteLock_LockForRead(lock); }
    ~ScopedLock() {
        if (lock != nullptr) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

void BGSInventoryList_ForEach_2(SearchOwner* owner, SearchQuery* query)
{
    ScopedLock guard(&owner->lock);

    uint32_t count = owner->count;
    SearchEntry* bounds[2];
    bounds[1] = nullptr;
    bounds[0] = nullptr;
    if (count != 0) {
        bounds[0] = static_cast<SearchEntry*>(owner->entries);
        bounds[1] = bounds[0] + count;
    }
    SearchEntry* first = bounds[0];
    SearchEntry* last = bounds[1];

    while (first != last) {
        uint64_t wanted = *static_cast<uint64_t*>(*query->source);
        if (first->key == wanted) {
            *query->result = first;
        }
        if (*query->result != nullptr) {
            break;
        }
        ++first;
    }
}
}   // namespace f4m_140ba62c0

// @f4 0x140ba6340
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_e5813745caa3e6f0101d741851ccb3c7> >   bstarray.h:712
namespace f4m_140ba6350 {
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

uint32_t lambda_e5813745_op_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_ForEach_2(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = lambda_e5813745_op_call(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140ba6350

// @f4 0x140ba63b0
// BGSInventoryList::ForEach<<lambda_e5813745caa3e6f0101d741851ccb3c7> >   bgsinventorylist.h:151
namespace f4m_140ba63c0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140ba63c0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock140ba63c0* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock140ba63c0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140ba63c0 {
    explicit ReadLockGuard140ba63c0(ReadWriteLock140ba63c0* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard140ba63c0() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock140ba63c0* lock;
};

struct Collection140ba63c0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140ba63c0 lock;  // 78

    void BGSInventoryList_ForEach_3(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_2(void* items, void* argument) throw();

// Run BSTArray_ForEach_2 on the items under the read lock.
void Collection140ba63c0::BGSInventoryList_ForEach_3(void* argument)
{
    ReadLockGuard140ba63c0 guard(&lock);
    BSTArray_ForEach_2(items, argument);
}
}   // namespace f4m_140ba63c0

// @f4 0x140ba6400
// BSTArray<BGSMod::Template::Item *,BSTArrayHeapAllocator>::ForEach<<lambda_f659dd12ac7d47022ae47b8cdf17eaa2> >   bstarray.h:712
namespace f4m_140ba6410 {
class Item;

extern "C" void Template_Item_ForEachUniqueAttachmentInHierarchy(Item* item, void** context);

class ItemArray
{
public:
    uint32_t BSTArray_ForEach_3(void** context);

    Item** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ItemArray::BSTArray_ForEach_3(void** context)
{
    Item** current = count == 0 ? 0 : items;
    Item** end = count == 0 ? 0 : items + count;
    for (; current != end; ++current)
    {
        void* contextValue = *context;
        Template_Item_ForEachUniqueAttachmentInHierarchy(*current, &contextValue);
    }
    return 1;
}
}   // namespace f4m_140ba6410

// @f4 0x140ba6470
// BGSMod::Container::ForEachAttachment<<lambda_9189089c2e9660694f745e0cfa3427c6> >   bgsmod_container.h:282
namespace f4m_140ba6480 {
// BSContainer::ForEachResult  // src: PDB 1.10.155
enum ForEachResult {
    kStop = 0,
    kContinue = 1,
};

// src: PDB 1.10.155
struct __declspec(align(8)) BGSModContainer {
    char* pBuffer;        // +0
    unsigned int uiSize;  // +8
};

// src: PDB 1.10.155
struct __declspec(align(8)) AttachmentInstance {
    void* pMod;             // +0
    unsigned char ucIndex;  // +8
};

// src: PDB 1.10.155
extern "C" ForEachResult lambda_9189089c_op_call(const void* apFunctor, const AttachmentInstance* apInstance);

// src: PC_PDB_2019 0x140ba6480
ForEachResult BGSMod_Container_ForEachAttachment(const BGSModContainer* thisPtr, const void* arFunctor)
{
    char* pBuffer = thisPtr->pBuffer;
    unsigned int index = 0;

    char* pEntry;
    AttachmentInstance* pInstances;
    unsigned int instanceCount;

    if (pBuffer != nullptr && (pEntry = pBuffer + thisPtr->uiSize) != nullptr)
    {
        unsigned int offset = 0;
        unsigned int steps = 0;
        while (true)
        {
            unsigned char tag = pEntry[3];
            if (tag == 0)
            {
                pInstances = reinterpret_cast<AttachmentInstance*>(pBuffer + offset);
                instanceCount = (*reinterpret_cast<const unsigned int*>(pEntry) >> 4) & 0xFFFFF;
                break;
            }
            if (tag != 0xFF)
            {
                unsigned int value = *reinterpret_cast<const unsigned int*>(pEntry);
                ++steps;
                pEntry += 4;
                offset += value & 0xFFFFFF;
                if (steps < 2)
                    continue;
            }
            instanceCount = 0;
            pInstances = nullptr;
            break;
        }
    }
    else
    {
        instanceCount = 0;
        pInstances = nullptr;
    }

    ForEachResult result = kContinue;
    do
    {
        if (index >= instanceCount)
            break;
        result = lambda_9189089c_op_call(arFunctor, &pInstances[index]);
        ++index;
    } while (result == kContinue);
    return result;
}
}   // namespace f4m_140ba6480

// @f4 0x140ba6690
// TESContainer::ForEachContainerObject<<lambda_6651f1b074625757a25a06ba8226ff6c> >   tescontainer.h:183
namespace f4m_140ba66a0 {
// BSContainer::ForEachResult  // src: PDB 1.10.155
enum ForEachResult {
    kStop = 0,
    kContinue = 1,
};

 // src: reasoned

struct ContainerObject // src: PDB 1.10.155
{
    int i_count; // offset 0
    TESForm* pObj; // offset 8
};

// src: PDB 1.10.155
struct __declspec(align(8)) BaseFormComponent
{
    void* pVtbl; // offset 0
};

// src: PDB 1.10.155
struct __declspec(align(8)) TESContainer : BaseFormComponent
{
    ContainerObject** pContainerObjectsA; // offset 8
    unsigned int uiNumContainerObjects;   // offset 16
};

struct BGSInventoryItem_Stack // src: reasoned
{
    char pad0[0x20];
    int uiCount; // offset 0x20
};

struct BGSInventoryItem_spStackData // src: reasoned
{
    BGSInventoryItem_Stack* pPtr; // offset 0
};

struct BGSInventoryItem // src: reasoned
{
    TESForm* pObject; // offset 0
    BGSInventoryItem_spStackData spStackData; // offset 8
};

struct lambda_6fac978e7fbdd4a1c15f65c7c27d1521 // src: reasoned
{
    BGSInventoryItem** pitem;         // offset 0
    BGSInventoryItem** pequippedItem; // offset 8
};

// src: PDB 1.10.155
struct lambda_6651f1b074625757a25a06ba8226ff6c
{
    BGSInventoryItem* ritem; // offset 0
    const lambda_6fac978e7fbdd4a1c15f65c7c27d1521* arFunctor; // offset 8

    ForEachResult operator()(ContainerObject* apContObj) const
    {
        ForEachResult result = kContinue;
        if (apContObj != nullptr)
        {
            unsigned int i_count = (unsigned int)apContObj->i_count;
            BGSInventoryItem* ritem = this->ritem;
            ritem->pObject = apContObj->pObj;
            BGSInventoryItem_Stack* pPtr = ritem->spStackData.pPtr;
            if (pPtr != nullptr)
            {
                if (i_count < 1)
                    i_count = 1;
                pPtr->uiCount = (int)i_count;
            }
            const lambda_6fac978e7fbdd4a1c15f65c7c27d1521* arFunctor = this->arFunctor;
            if (this->ritem->pObject == (*arFunctor->pitem)->pObject)
                *arFunctor->pequippedItem = this->ritem;
            result = (*arFunctor->pequippedItem == nullptr) ? kContinue : kStop;
        }
        return result;
    }
};

// src: PC_PDB_2019 0x140ba66a0
ForEachResult TESContainer_ForEachContainerObject(TESContainer* thisPtr, const lambda_6651f1b074625757a25a06ba8226ff6c* arFunc)
{
    ForEachResult result = kContinue;
    for (unsigned int i = 0; i < thisPtr->uiNumContainerObjects; ++i)
    {
        result = (*arFunc)(thisPtr->pContainerObjectsA[i]);
        if (result != kContinue)
            i = thisPtr->uiNumContainerObjects;
    }
    return result;
}
}   // namespace f4m_140ba66a0

// @f4 0x140ba6730
// TESContainer::ForEachContainerObject<<lambda_73d632c2e95422c0dd6f6c6273be97aa> >   tescontainer.h:183
namespace f4m_140ba6740 {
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

uint32_t lambda_e5813745_op_call(void* owner, Target* target);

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
        result = lambda_e5813745_op_call(holder->owner, holder->target);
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
}   // namespace f4m_140ba6740

// @f4 0x140ba67c0
// TESContainer::ForEachContainerObject<<lambda_b549ae02564b30f4c3628c09064b6b39> >   tescontainer.h:183
namespace f4m_140ba67d0 {
// BSContainer::ForEachResult  // src: PDB 1.10.155
enum ForEachResult {
    kStop = 0,
    kContinue = 1,
};

 // src: reasoned

struct ContainerObject // src: PDB 1.10.155
{
    int i_count; // offset 0
    TESForm* pObj; // offset 8
};

// src: PDB 1.10.155
struct __declspec(align(8)) BaseFormComponent
{
    void* pVtbl; // offset 0
};

// src: PDB 1.10.155
struct __declspec(align(8)) TESContainer : BaseFormComponent
{
    ContainerObject** pContainerObjectsA; // offset 8
    unsigned int uiNumContainerObjects;   // offset 16
};

struct BGSInventoryItem_Stack // src: reasoned
{
    char pad0[0x20];
    int uiCount; // offset 0x20
};

struct BGSInventoryItem_spStackData // src: reasoned
{
    BGSInventoryItem_Stack* pPtr; // offset 0
};

struct BGSInventoryItem // src: reasoned
{
    TESForm* pObject; // offset 0
    BGSInventoryItem_spStackData spStackData; // offset 8
};

struct lambda_6fac978e7fbdd4a1c15f65c7c27d1521 // src: reasoned
{
    BGSInventoryItem** pitem;         // offset 0
    BGSInventoryItem** pequippedItem; // offset 8
};

// src: PDB 1.10.155
struct lambda_6651f1b074625757a25a06ba8226ff6c
{
    BGSInventoryItem* ritem; // offset 0
    const lambda_6fac978e7fbdd4a1c15f65c7c27d1521* arFunctor; // offset 8

    ForEachResult operator()(ContainerObject* apContObj) const
    {
        ForEachResult result = kContinue;
        if (apContObj != nullptr)
        {
            unsigned int i_count = (unsigned int)apContObj->i_count;
            BGSInventoryItem* ritem = this->ritem;
            ritem->pObject = apContObj->pObj;
            BGSInventoryItem_Stack* pPtr = ritem->spStackData.pPtr;
            if (pPtr != nullptr)
            {
                if (i_count < 1)
                    i_count = 1;
                pPtr->uiCount = (int)i_count;
            }
            const lambda_6fac978e7fbdd4a1c15f65c7c27d1521* arFunctor = this->arFunctor;
            if (this->ritem->pObject == (*arFunctor->pitem)->pObject)
                *arFunctor->pequippedItem = this->ritem;
            result = (*arFunctor->pequippedItem == nullptr) ? kContinue : kStop;
        }
        return result;
    }
};

// src: PC_PDB_2019 0x140ba66a0
ForEachResult TESContainer_ForEachContainerObject_3(TESContainer* thisPtr, const lambda_6651f1b074625757a25a06ba8226ff6c* arFunc)
{
    ForEachResult result = kContinue;
    for (unsigned int i = 0; i < thisPtr->uiNumContainerObjects; ++i)
    {
        result = (*arFunc)(thisPtr->pContainerObjectsA[i]);
        if (result != kContinue)
            i = thisPtr->uiNumContainerObjects;
    }
    return result;
}
}   // namespace f4m_140ba67d0

// @f4 0x140ba6860
// TESContainer::ForEachContainerObject<<lambda_ba7a0f48806842d8fc320557dc688a73> >   tescontainer.h:183
namespace f4m_140ba6870 {
struct Target {
    uint64_t pad0;
    uint64_t pad8;
    uint64_t pad10;
    uint64_t pad18;
    uint32_t val;
};

struct PtrObj {
    uint64_t pad0;
    uint64_t pad8;
    uint64_t pad10;
    uint16_t pad18;
    uint8_t type;
};

struct Context {
    PtrObj* ptr;
    Target* target;
};

struct Item {
    uint32_t val;
    uint8_t pad4[0x4];
    PtrObj* ptr;
};

struct Container {
    uint64_t pad0;
    Item** items;
    uint32_t count;
};

struct Local {
    uint64_t a;
    uint64_t b;
};

extern void* pPlayer;

void BGSInventoryItem_ctor(Local* local, Context* ctx);
void TESObjectREFR_AddTemporaryInventoryItem(void* global, Local* local);
void BGSInventoryItem_dtor(Local* local);

uint32_t TESContainer_ForEachContainerObject_4(Container* self, Context** pctx)
{
    for (uint32_t i = 0; i < self->count; i++)
    {
        Item* item = self->items[i];
        if (item)
        {
            uint32_t val = item->val;
            Context* ctx = *pctx;
            ctx->ptr = item->ptr;
            Target* target = ctx->target;
            if (target)
            {
                target->val = val < 1 ? 1 : val;
            }
            if ((*pctx)->ptr->type == 0x1d)
            {
                Local local;
                BGSInventoryItem_ctor(&local, *pctx);
                TESObjectREFR_AddTemporaryInventoryItem(pPlayer, &local);
                BGSInventoryItem_dtor(&local);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140ba6870

// @f4 0x140ba6920
// InventoryUserUIInterface::ForEachEntry<<lambda_018e1382938a8e5e720b416969a24958> >   inventoryuseruiinterface.h:199
namespace f4m_140ba6930 {
struct Entry32 {
    uint8_t data[0x20];
};

struct Container {
    uint8_t field_0[0x60];
    Entry32* entries;
    uint8_t field_68[0x8];
    uint32_t count;
    uint8_t pad_74[0x4];
    bool flag;
};

int lambda_018e1382_op_call(void* context, Entry32* entry);

void InventoryUserUIInterface_ForEachEntry(Container* container, void* context)
{
    Entry32* end = 0;
    Entry32* begin = 0;
    if (container->count != 0) {
        begin = container->entries;
        end = begin + container->count;
    }
    for (Entry32* it = begin; it != end; ++it) {
        if (container->flag)
            break;
        if (lambda_018e1382_op_call(context, it) == 0)
            break;
    }
}
}   // namespace f4m_140ba6930

// @f4 0x140ba6990
// InventoryUserUIInterfaceEntry::ForEachEntryStack<<lambda_4bb371bd0217a5253afdfdcd60bb15e6> >   inventoryuseruiinterface.h:95
namespace f4m_140ba69a0 {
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
void InventoryUserUIInterfaceEntry_ForEachEntryStack(Form* form_, void* context)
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
}   // namespace f4m_140ba69a0

// @f4 0x140ba6a00
// InventoryUserUIInterfaceEntry::ForEachEntryStack<<lambda_636a6957434ed18b1fa3f6d1d1535fbb> >   inventoryuseruiinterface.h:95
namespace f4m_140ba6a10 {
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
void BGSInventoryItem_ForEachStack_2(Handler* handler, VisitPack* pack);

// Looks up the form's handler and visits it with two zeroed counters.
void InventoryUserUIInterfaceEntry_ForEachEntryStack_2(Form* form_, void* context)
{
    Form* form = form_;
    Handler* handler = BGSInventoryInterface_RequestInventoryItem(DAT_1458d4980, form);
    if (handler) {
        uint32_t first = 0;
        uint32_t second = 0;
        VisitPack pack = { form, &first, &second, context };
        BGSInventoryItem_ForEachStack_2(handler, &pack);
    }
}
}   // namespace f4m_140ba6a10

// @f4 0x140ba6a70
// InventoryUserUIInterfaceEntry::ForEachEntryStack<<lambda_bab3e3c5d5d41fa98a95d029c69cd6b9> >   inventoryuseruiinterface.h:95
namespace f4m_140ba6a80 {
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiCapacity;
    union {
        void* pHeap;
        unsigned char local[N]; // Inline element storage when the capacity flag is set.
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const {
        const void* data = (this->uiCapacity & 0x80000000u) ? this->local : this->pHeap;
        return static_cast<const T*>(data)[index];
    }
};

class ExtraDataList;
class TESBoundObject;
class BSIntrusiveRefCounted {
public:
    unsigned int uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* ptr;
};

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class BGSInventoryItem {
public:
    class Stack : public BSIntrusiveRefCounted {
    public:
        virtual ~Stack();
        BSTSmartPointer<Stack> spNextStack;
        BSTSmartPointer<ExtraDataList> spExtra;
        unsigned int uiCount;
        unsigned short usFlags;
    };

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;
};

class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned int&) const;
};
extern BGSInventoryInterface* DAT_1458d4980;

namespace InventoryInterface {
class Handle {
public:
    unsigned int uiUnknown00; // meaning unknown
};
}

template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {};

class InventoryUserUIInterfaceEntry {
public:
    template <class F> void ForEachEntryStack(const F& arFunctor) const;

    InventoryInterface::Handle hInvHandle;
    BSTSmallArray<unsigned short, 4> usStackIndexA;
};

struct lambda_bab3e3c5d5d41fa98a95d029c69cd6b9 {
    bool& found; // Capture name inferred.

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& stack) const {
        const bool bFlagBit5 = ((stack.usFlags >> 5) & 1) != 0; // meaning of usFlags bit 5 unknown
        if (bFlagBit5)
            found = true;
        return found ? BSContainer::kStop : BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140ba6a80
template <>
void InventoryUserUIInterfaceEntry::ForEachEntryStack<lambda_bab3e3c5d5d41fa98a95d029c69cd6b9>(
    const lambda_bab3e3c5d5d41fa98a95d029c69cd6b9& arFunctor) const
{
    using namespace BSContainer;
    const BGSInventoryItem* item = DAT_1458d4980->RequestInventoryItem(hInvHandle.uiUnknown00);
    if (item) {
        unsigned int index = 0;
        unsigned int stackID = 0;
        ForEachResult result = kContinue;
        const BGSInventoryItem::Stack* stack = item->spStackData.ptr;
        while (result == kContinue && stack) {
            ForEachResult stackResult = kContinue;
            if (usStackIndexA[index] == stackID) {
                stackResult = arFunctor(*stack);
                ++index;
                if (stackResult == kContinue && index == usStackIndexA.size)
                    stackResult = kStop;
            }
            result = stackResult;
            ++stackID;
            stack = stack->spNextStack.ptr;
        }
    }
}
}   // namespace f4m_140ba6a80

// @f4 0x140ba6b80
// TESObjectREFR::ForEachInventoryItem<<lambda_6fac978e7fbdd4a1c15f65c7c27d1521> >   tesobjectrefr.h:1031
namespace f4m_140ba6b90 {
extern "C" void BGSInventoryList_ForEach_4(void* self, void* param);
extern "C" void* TESObjectREFR_HasContainer(void* self);
extern "C" void* BGSInventoryItem_GetScratchItem();
extern "C" void TESContainer_ForEachContainerObject(void* self, void* param);

struct FUN_140225990_Struct
{
    uint8_t unk00[0xf8];
    void* unkf8;
};

extern "C" void TESObjectREFR_ForEachInventoryItem(FUN_140225990_Struct* self, void* param_rdx, uint8_t param_r8)
{
    void* p = self->unkf8;
    if (p != nullptr) {
        BGSInventoryList_ForEach_4(p, param_rdx);
        return;
    }
    if (param_r8 != 0) {
        return;
    }
    void* obj = TESObjectREFR_HasContainer(self);
    if (obj != nullptr) {
        void* v = BGSInventoryItem_GetScratchItem();
        void* local[2];
        local[0] = v;
        local[1] = param_rdx;
        TESContainer_ForEachContainerObject(obj, local);
    }
}
}   // namespace f4m_140ba6b90

// @f4 0x140ba6c80
// TESObjectREFR::ForEachInventoryItem<<lambda_d5ab705b1029364e171b8830d703ed42> >   tesobjectrefr.h:1031
namespace f4m_140ba6c90 {
extern "C" void BGSInventoryList_ForEach_2(void* self, void* param);
extern "C" void* TESObjectREFR_HasContainer(void* self);
extern "C" void* BGSInventoryItem_GetScratchItem();
extern "C" void TESContainer_ForEachContainerObject_3(void* self, void* param);

struct FUN_140225990_Struct
{
    uint8_t unk00[0xf8];
    void* unkf8;
};

extern "C" void TESObjectREFR_ForEachInventoryItem_2(FUN_140225990_Struct* self, void* param_rdx, uint8_t param_r8)
{
    void* p = self->unkf8;
    if (p != nullptr) {
        BGSInventoryList_ForEach_2(p, param_rdx);
        return;
    }
    if (param_r8 != 0) {
        return;
    }
    void* obj = TESObjectREFR_HasContainer(self);
    if (obj != nullptr) {
        void* v = BGSInventoryItem_GetScratchItem();
        void* local[2];
        local[0] = v;
        local[1] = param_rdx;
        TESContainer_ForEachContainerObject_3(obj, local);
    }
}
}   // namespace f4m_140ba6c90

// @f4 0x140ba6d80
// BGSMod::Template::Items::ForEachItem<<lambda_f659dd12ac7d47022ae47b8cdf17eaa2> >   bgsmod_template.h:409
namespace f4m_140ba6d90 {
class Element;
class Value;

extern "C" void Template_Item_ForEachUniqueAttachmentInHierarchy(Element* element, Value*& value);

class ElementArray
{
public:
    void Template_Items_ForEachItem(Value* const& source);

    uint8_t unknown000[0x8];
    Element** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

void ElementArray::Template_Items_ForEachItem(Value* const& source)
{
    Element** current = count == 0 ? 0 : data;
    Element** end = count == 0 ? 0 : data + count;
    for (; current != end; ++current)
    {
        Value* value = source;
        Template_Item_ForEachUniqueAttachmentInHierarchy(*current, value);
    }
}
}   // namespace f4m_140ba6d90

// @f4 0x140ba6de0
// BGSTypedFormValuePair::ForEachPair<<lambda_d42321dda7b70c49e43a81ea446dc1bc> >   tesform.h:1571
namespace f4m_140ba6df0 {
extern "C" int lambda_d42321dd_op_call(void* self, void* a, uint32_t b);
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
        if (!lambda_d42321dd_op_call(self, it->first, it->second)) break;
    }
}
}   // namespace f4m_140ba6df0

// @f4 0x140ba6e50
// BGSInventoryItem::ForEachStack<<lambda_02fae3edf00f9f0e9ca57e53e32619eb> >   bgsinventoryitem.h:265
namespace f4m_140ba6e60 {
bool ExtraDataList_IsBroken(void* item);

struct ScanText
{
    void* unknown00;
    uint32_t flags;
    uint32_t unknown0C;
    union
    {
        wchar_t* data;
        wchar_t inlineData[1];
    };
    uint32_t length;
    uint32_t unknown1C;
};

struct ScanState
{
    ScanText* text;
    uint32_t* index;
    int* value;
    int** result;
};

struct ScanNode
{
    void* unknown00;
    void* unknown08;
    ScanNode* next;
    void* item;
};

struct Scan
{
    void* unknown00;
    ScanNode* first;
};

int BGSInventoryItem_ForEachStack_2(Scan* scan, ScanState* state)
{
    ScanNode* node = scan->first;
    int keepGoing = 1;

    do
    {
        if (!node)
            break;

        ScanText* text = state->text;
        keepGoing = 1;
        const wchar_t* characters = (text->flags & 0x80000000) ? text->inlineData : text->data;
        int value = *state->value;
        uint32_t index = *state->index;

        int character = characters[index];
        if (character == value)
        {
            int** result = state->result;
            if (!ExtraDataList_IsBroken(node->item))
                **result = value;

            keepGoing = (**result == -1);
            ++*state->index;

            if (keepGoing == 1 && *state->index == state->text->length)
                keepGoing = 0;
        }

        ++*state->value;
        node = node->next;
    }
    while (keepGoing == 1);

    return keepGoing;
}
}   // namespace f4m_140ba6e60

// @f4 0x140ba6f40
// BGSInventoryItem::ForEachStack<<lambda_8a9ad0e58934075848bbf27337d2ca79> >   bgsinventoryitem.h:265
namespace f4m_140ba6f50 {
// BGSInventoryItem::ForEachStack<<lambda_8a9ad0e58934075848bbf27337d2ca79> > (src: PC_PDB_2019 0x140ba6f50)
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

class ExtraDataList
{
public:
    bool CompareListForUI(const ExtraDataList& arOther) const;
};

struct IndexArray_140ba6f50
{
    const unsigned short* GetData() const { return (uiCapacityAndFlag & 0x80000000) ? (const unsigned short*)&pHeap : pHeap; }
    void* pad00;
    unsigned int uiCapacityAndFlag;   // +0x08
    unsigned int pad0c;
    unsigned short* pHeap;            // +0x10 (or inline data)
    unsigned int uiSize;              // +0x18
};

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        char pad00[0x10];
        Stack* pNextStack;            // +0x10
        ExtraDataList* pExtra;        // +0x18
    };
    template <class F> BSContainer::ForEachResult ForEachStack(const F& arFunc) const;
    void* pObject;
    Stack* pStackData;                // +0x08
};

struct ExtraPtr_140ba6f50
{
    ExtraDataList& operator*() const { return *p; }
    ExtraDataList* p;
};

struct InnerLambda_140ba6f50
{
    const ExtraPtr_140ba6f50* ppExtra;
    unsigned int* puiResult;
    const unsigned int* puiValue;
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
    {
        if (!arStack.pExtra->CompareListForUI(**ppExtra))
            *puiResult = *puiValue;
        return (BSContainer::ForEachResult)(*puiResult == 0xFFFFFFFF);
    }
};

struct Lambda_140ba6f50
{
    const IndexArray_140ba6f50* pIndices;
    unsigned int* puiIndex;
    unsigned int* puiCount;
    const InnerLambda_140ba6f50* pInner;
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        if (pIndices->GetData()[*puiIndex] == *puiCount)
        {
            eResult = (*pInner)(arStack);
            ++*puiIndex;
            if (eResult == BSContainer::kContinue && *puiIndex == pIndices->uiSize)
                eResult = BSContainer::kStop;
        }
        ++*puiCount;
        return eResult;
    }
};

template <class F> BSContainer::ForEachResult BGSInventoryItem::ForEachStack(const F& arFunc) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (Stack* pStack = pStackData; eResult == BSContainer::kContinue && pStack; pStack = pStack->pNextStack)
        eResult = arFunc(*pStack);
    return eResult;
}

template BSContainer::ForEachResult BGSInventoryItem::ForEachStack<Lambda_140ba6f50>(const Lambda_140ba6f50&) const;
}   // namespace f4m_140ba6f50

// @f4 0x140ba70c0
// BGSMod::Template::Item::ForEachUniqueAttachmentInHierarchy<<lambda_cf9576ac3dd65d4f5c3d3e3f991b498b> >   bgsmod_template.h:265
namespace f4m_140ba70d0 {
extern unsigned char DAT_143781f08[];
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
__int64 Template_Item_GetParentItem(__int64);
int lambda_9189089c_op_call(__int64, __int64);
void BSTScatterTableBase_dtor(__int64);
__int64 MemoryManager_GetThreadScrapHeap(__int64);
void MemoryManager_UpdateInitState(__int64, __int64);

void Template_Item_ForEachUniqueAttachmentInHierarchy(__int64 a0, __int64 a1)
{
    struct { __int64 q[10]; } lframe;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1026;
    __int64 v1031;
    __declspec(align(16)) int v_lh2;
    int v_lh0;
    __int64 v1040;
    __int64 v1041;
    __int64 v1042;
    __int64 v1043;
    __int64 v1044;
    __int64 v1045;
    unsigned int v1046;
    unsigned int v1047;
    unsigned int v1048;
    unsigned int v1049;
    unsigned int v1050;
    __int64 v1051;
    unsigned int v1052;
    unsigned int v1053;
    __int64 v1054;
    __int64 v1055;
    __int64 v1056;
    __int64 v1057;
    unsigned int v1062;
    __int64 v1071;
    __int64 v1076;
    __int64 v1088;
    unsigned int v1105;
    __int64 v1106;
    unsigned int v1107;
    v1007 = (unsigned int)((unsigned int)0);
    v1008 = (__int64)((__int64)DAT_143781f08);
    v1009 = (__int64)((__int64)(a1));
    v1010 = (__int64)((__int64)(a0));
    *(__int64*)((char*)((__int64)&lframe) + 44) = (__int64)(v1007);
    *(__int64*)((char*)((__int64)&lframe) + 56) = (__int64)(v1008);
    *(int*)((char*)((__int64)&lframe) + 52) = (int)((unsigned int)(v1007));
    if ((int)(*(int*)DAT_1438cce00) != (int)2) {
        v1011 = (__int64)((__int64)DAT_1438cce00);
        v1012 = (__int64)((__int64)DAT_1438cc980);
        MemoryManager_UpdateInitState((__int64)(v1012), (__int64)(v1011));
    }
    v1026 = (__int64)((__int64)DAT_1438cc980);
    v1031 = (__int64)MemoryManager_GetThreadScrapHeap((__int64)(v1026));
    *(__int64*)((char*)((__int64)&lframe) + 72) = (__int64)(v1007);
    v_lh2 = (int)((int)1);
    v_lh0 = (int)((unsigned int)(v1007));
    *(__int64*)((char*)((__int64)&lframe) + 64) = (__int64)(v1031);
    if (v1010 == (__int64)0) goto L140ba7225;
    L140ba7160:;
    v1040 = (__int64)(*(__int64*)((char*)(v1010) + 16));
    v1041 = (__int64)((__int64)&lframe + (__int64)32);
    *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1009);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1041);
    v1042 = ((__int64)&v_lh0);
    v1043 = (__int64)((__int64)&v_lh2);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1042);
    v1043 = (__int64)((__int64)&v_lh2);
    *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1043);
    if (v1040 != (__int64)0) {
        v1044 = (unsigned int)(*(int*)((char*)(v1010) + 24));
        v1045 = (__int64)(v1044 + v1040);
        if (v1045 != (__int64)0) {
            v1046 = (unsigned int)((unsigned int)(v1007));
            v1047 = (unsigned int)((unsigned int)(v1007));
            L140ba71a0:;
            v1048 = (unsigned int)(*(unsigned char*)((char*)(v1045) + 3));
            if ((unsigned char)(v1048) == (unsigned char)0) goto L140ba723c;
            if ((unsigned char)(v1048) != (unsigned char)255) {
                v1049 = (unsigned int)(*(int*)((char*)(v1045)));
                v1047 = (unsigned int)(v1047 + (unsigned int)1);
                v1045 = (__int64)(v1045 + (__int64)4);
                v1050 = (unsigned int)(v1049 & (unsigned int)16777215);
                v1046 = (unsigned int)(v1046 + v1050);
                if (v1047 < (unsigned int)2) goto L140ba71a0;
            }
        }
    }
    v1051 = (__int64)(v1007);
    v1052 = (unsigned int)((unsigned int)(v1007));
    L140ba71cd:;
    v1053 = (unsigned int)((unsigned int)(v1007));
    L140ba71d0:;
    if (v1053 < v1052) {
        v1054 = (unsigned int)(v1053);
        v1055 = (__int64)((__int64)&lframe);
        v1056 = (__int64)(v1054 << (unsigned char)4);
        v1057 = (__int64)(v1056 + v1051);
        v1062 = (int)lambda_9189089c_op_call((__int64)(v1055), (__int64)(v1057));
        v1053 = (unsigned int)(v1053 + (unsigned int)1);
        if (v1062 == (unsigned int)1) goto L140ba71d0;
    }
    if (v_lh2 == (int)1) {
        v_lh0 = (int)(v_lh0 + (int)1);
        v1071 = (__int64)(v1010);
        v1076 = (__int64)Template_Item_GetParentItem((__int64)(v1071));
        v1010 = (__int64)(v1076);
        if (v1076 != (__int64)0) goto L140ba7160;
    }
    L140ba7225:;
    v1088 = (__int64)((__int64)&lframe + (__int64)40);
    BSTScatterTableBase_dtor((__int64)(v1088));
    return;
    L140ba723c:;
    v1105 = (unsigned int)(*(int*)((char*)(v1045)));
    v1106 = (unsigned int)(v1046);
    v1107 = (unsigned int)(v1105 >> (unsigned char)4);
    v1051 = (__int64)(v1106 + v1040);
    v1052 = (unsigned int)(v1107 & (unsigned int)1048575);
    goto L140ba71cd;
}
}   // namespace f4m_140ba70d0

// @f4 0x140ba7250
// BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSKeyword *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<   bstscattertable.h:342
namespace f4m_140ba7260 {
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
}   // namespace f4m_140ba7260

// @f4 0x140ba72c0
// BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESBoundObject *>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:342
namespace f4m_140ba72d0 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_140ba72d0
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_GetAt_2(HashTableHeader_140ba72d0* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_140ba72d0

// @f4 0x140ba7330
// BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSKeyword *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<BG   bstscattertable.h:962
namespace f4m_140ba7340 {
extern "C" void ScrapHeap_Deallocate(void* alloc, void* ptr);
struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};
struct Map {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
    uint64_t u10;
    void* alloc;
    Entry* entries;
};
typedef void (*DestroyFn)(void*, void*);
void BSTScatterTableBase_KillTable(Map* m, DestroyFn fn, bool freeMem) {
    Entry* e = m->entries;
    if (e) {
        uint32_t n = m->cap;
        while (n) {
            --n;
            if (e->next) {
                fn(&e->key, &e->val);
                e->next = 0;
            }
            ++e;
        }
        if (freeMem) {
            ScrapHeap_Deallocate(m->alloc, m->entries);
            m->cap = 0;
            m->entries = 0;
        }
    } else {
        m->cap = 0;
    }
    m->freeCount = m->cap;
    m->cursor = m->cap;
}
}   // namespace f4m_140ba7340

// @f4 0x140ba73d0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSKeyword *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<   bstscattertable.h:438
namespace f4m_140ba73e0 {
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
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
bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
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
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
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
}   // namespace f4m_140ba73e0

// @f4 0x140ba7540
// BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESBoundObject *>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:438
namespace f4m_140ba7550 {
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
}   // namespace f4m_140ba7550

// @f4 0x140ba76b0
// BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSKeyword *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<BG   bstscattertable.h:1058
namespace f4m_140ba76c0 {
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
}   // namespace f4m_140ba76c0

// @f4 0x140ba7740
// BSTScatterTableBase<BSTScatterTableTraits<TESBoundObject *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESBoundObject *>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:1058
namespace f4m_140ba7750 {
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
}   // namespace f4m_140ba7750

// @f4 0x140ba77d0
// BSScrapArray<BGSMod::Attachment::Mod *>::BSScrapArray<BGSMod::Attachment::Mod *>   bsscraparray.inl:23
namespace f4m_140ba77e0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140ba77e0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140ba77e0* BSScrapArray_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls140ba77e0* Cls140ba77e0::BSScrapArray_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_140ba77e0

// @f4 0x140ba7800
// BSTArray<BGSMod::Attachment::Mod *,BSScrapArrayAllocator>::BSTArray<BGSMod::Attachment::Mod *,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_140ba7810 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140ba7810 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140ba7810* BSTArray_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls140ba7810* Cls140ba7810::BSTArray_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_140ba7810

// @f4 0x140ba7830
// BSTDefaultScrapScatterTable<BGSKeyword *,unsigned int>::BSTDefaultScrapScatterTable<BGSKeyword *,unsigned int>   bstscraphashmap.h:61
namespace f4m_140ba7840 {
extern const char DAT_143781f08[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_ctor(Entry* entry)
{
    entry->field_10 = DAT_143781f08;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_140ba7840

// @f4 0x140ba7890
// BSTHashMapBase<BSTHashMapTraits<BGSKeyword *,unsigned int,BSTDefaultScrapScatterTable<BGSKeyword *,unsigned int> > >::BSTHashMapBase<BSTHashMapTraits<BGSKeyword *,unsigned int,BSTDefaultScrapScatterTa   bsthashmap.h:151
namespace f4m_140ba78a0 {
// The two handles the object takes from the database.
struct DatabaseHandles
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_143781f08;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTHashMapBase_ctor(InitObject* self)
{
    self->vtable = &DAT_143781f08;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_140ba78a0

// @f4 0x140ba78f0
// BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSKeyword *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<BG   bstscattertable.h:1004
namespace f4m_140ba7900 {
extern const char DAT_143781f08[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTScatterTableBase_ctor(Entry* entry)
{
    entry->field_10 = DAT_143781f08;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_140ba7900

// @f4 0x140ba79d0
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *,unsigned int,BSTScatterTableDefaultKVStorage> >::BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *,unsigned int,BSTScatter   bstscraphashmap.h:32
namespace f4m_140ba79e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_140ba79e0

// @f4 0x140ba7a10
// BSTScrapHashMap<BGSKeyword *,unsigned int>::BSTScrapHashMap<BGSKeyword *,unsigned int>   bstscraphashmap.h:81
namespace f4m_140ba7a20 {
// The two handles the object takes from the database.
struct DatabaseHandles_140ba7a20
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_140ba7a20
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_140ba7a20 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_143781f08;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject_140ba7a20* BSTScrapHashMap_ctor(InitObject_140ba7a20* self)
{
    self->vtable = &DAT_143781f08;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_140ba7a20 handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_140ba7a20

// @f4 0x140ba7a70
// TMenuFactory<PowerArmorModMenu,&g_pPowerArmorModMenuNameA>::TMenuFactory<PowerArmorModMenu,&g_pPowerArmorModMenuNameA>   tmenufactory.h:39
namespace f4m_140ba7a80 {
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

// Registers the PowerArmorModMenu creator with the UI, creating the UI on first use.  src: STRING "PowerArmorModMenu"
Registration* TMenuFactory_ctor(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    UI_RegisterMenu(DAT_1458d0898, "PowerArmorModMenu", TMenuFactory_CreateMenu, argument);
    return registration;
}
}   // namespace f4m_140ba7a80

// @f4 0x140ba7af0
// BSScrapArray<BGSMod::Attachment::Mod *>::~BSScrapArray<BGSMod::Attachment::Mod *>
namespace f4m_140ba7b00 {
struct BGSMod_Attachment_Mod;  // BGSMod::Attachment::Mod
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BGSMod::Attachment::Mod*, BSScrapArrayAllocator>
struct BGSMod_Attachment_ModPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BGSMod_Attachment_ModPtrArrayScrap::BSScrapArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_140ba7b00

// @f4 0x140ba7b20
// BSTArray<BGSMod::Attachment::Mod *,BSScrapArrayAllocator>::~BSTArray<BGSMod::Attachment::Mod *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140ba7b30 {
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
}   // namespace f4m_140ba7b30

// @f4 0x140ba7b70
// BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSKeyword *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<BG   bstscattertable.h:1024
namespace f4m_140ba7b80 {
struct Entry {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor(void* entry, void* field);
void ScrapHeap_Deallocate(void* allocator, void* memory);

// Generic: releases the entries of a table and its storage, then clears the table.
void BSTScatterTableBase_dtor(Table* table)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    BSTScatterTableKernel_NoOpFunctor(entry, &entry->field_08);
                    entry->field_10 = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(table->allocator, table->entries);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
        return;
    }
    table->count = 0;
    table->field_08 = 0;
    table->field_0c = 0;
}
}   // namespace f4m_140ba7b80

// @f4 0x140ba7c60
// BSTSmartPointer<ExtraDataList const ,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_140ba7c70 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void ExtraDataList_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void** BSTSmartPointer_op_assign(void** self, long* rhs) {
    long* old = static_cast<long*>(*self);
    if (rhs != old) {
        if (rhs != nullptr) {
            _InterlockedIncrement(rhs);
        }
        *self = rhs;
        if (old != nullptr && _InterlockedDecrement(old) == 0) {
            ExtraDataList_dtor(old);
            HeapFree(old);
        }
    }
    return self;
}
}   // namespace f4m_140ba7c70

// @f4 0x140ba7d40
// BSTScatterTableEntry<BGSKeyword *,unsigned int,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140ba7d50 {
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
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140ba7d50

// @f4 0x140ba7d90
// PowerArmorModMenu::`scalar deleting destructor'
namespace f4m_140ba7da0 {
extern "C" void PowerArmorModMenu_dtor(void *obj);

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
    void *PowerArmorModMenu_scalar_deleting_destructor(unsigned int flag);
};

void *ObjectStub::PowerArmorModMenu_scalar_deleting_destructor(unsigned int flag)
{
    PowerArmorModMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace f4m_140ba7da0

// @f4 0x140ba7dd0
// `anonymous namespace'::RepairFailureCallback::`scalar deleting destructor'
namespace f4m_140ba7de0 {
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

// src: RTTI (.?AVRepairFailureCallback@?A0x29cd812f@@; in an anonymous namespace in the original)
class RepairFailureCallback : public ExamineConfirmMenu::ICallback {
public:
    virtual ~RepairFailureCallback() {}
};

// src: RTTI (slot 0 of RepairFailureCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(RepairFailureCallback* object, unsigned int flags)
{
    object->RepairFailureCallback::~RepairFailureCallback();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140ba7de0

// @f4 0x140ba7e20
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *,unsigned int,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140ba7e30 {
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
}   // namespace f4m_140ba7e30

// @f4 0x140ba7e90
// BSTArray<BGSMod::Attachment::Mod *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140ba7ea0 {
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
}   // namespace f4m_140ba7ea0

// @f4 0x140ba8000
// BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSKeyword *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<   bstscattertable.h:301
namespace f4m_140ba8010 {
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
}   // namespace f4m_140ba8010

// @f4 0x140ba8060
// BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSKeyword *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<BG   bstscattertable.h:1133
namespace f4m_140ba8070 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTableBase_GetAtImpl(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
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
}   // namespace f4m_140ba8070

// @f4 0x140ba8100
// PowerArmorModMenu::GetCurrent3DLoaded   powerarmormodmenu.h:38
namespace f4m_140ba8110 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool PowerArmorModMenu_GetCurrent3DLoaded(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* result2 = (*reinterpret_cast<char* (***)(char*)>(arg0))[51](arg0);
    bool value3 = result2 != 0;
    return value3;
}
}   // namespace f4m_140ba8110

// @f4 0x140ba8120
// BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSKeyword *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<   bstscattertable.h:236
namespace f4m_140ba8130 {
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

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BGSKeywordUintEntry* GetNewEntry(BGSKeywordUintEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BGSKeywordUintEntry* BGSKeywordUintEntryKernel::GetNewEntry(BGSKeywordUintEntry* entries)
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
}   // namespace f4m_140ba8130

// @f4 0x140ba8180
// BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESBoundObject *>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:236
namespace f4m_140ba8190 {
// One bucket of the table. The bucket is free while its item pointer is null.
struct TableBucket {
    void* key;
    void* value;
    void* item;
};

// The table header. capacity is a power of two; the scan walks back from cursor.
struct TableHeader {
    uint32_t reserved;
    uint32_t capacity;
    uint32_t count;
    uint32_t cursor;
};

TableBucket* BSTScatterTableKernel_GetNewEntry_2(TableHeader* table, TableBucket* buckets)
{
    uint32_t count = table->count;
    TableBucket* found = 0;
    if (count != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->cursor = (table->cursor - 1) & mask;
            if (buckets[table->cursor].item == 0)
                found = &buckets[table->cursor];
        } while (found == 0);
        table->count = count - 1;
    }
    return found;
}
}   // namespace f4m_140ba8190

// @f4 0x140ba8290
// BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSKeyword *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<   bstscattertable.h:148
namespace f4m_140ba82a0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_140ba82a0

// @f4 0x140ba82a0
// `anonymous namespace'::RepairFailureCallback::OnAccept   powerarmormodmenu.cpp:49
namespace f4m_140ba82b0 {
// Does nothing (an empty override or callback).
void RepairFailureCallback_OnAccept()
{
}
}   // namespace f4m_140ba82b0

// @f4 0x140ba82b0
// BSTHashMapBase<BSTHashMapTraits<TESBoundObject *,unsigned int,BSTDefaultScatterTable<TESBoundObject *,unsigned int> > >::QContainsKey   bsthashmap.h:216
namespace f4m_140ba82c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl(void*);

void BSTHashMapBase_QContainsKey(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl(&apArg1->m8);
}
}   // namespace f4m_140ba82c0

// @f4 0x140ba82c0
// BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESBoundObject *>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:360
namespace f4m_140ba82d0 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_140ba82d0
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_QContainsKey(HashTableHeader_140ba82d0* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_140ba82d0

// @f4 0x140ba8330
// BSTScatterTableBase<BSTScatterTableTraits<TESBoundObject *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESBoundObject *>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:1138
namespace f4m_140ba8340 {
// Folds an eight-byte value into a CRC-32 hash, writing the result.
void BSCRC32_GenerateCRC(unsigned int* a_result, unsigned __int64 a_value, unsigned int a_seed);

// One entry of the scatter table: the key, its value and the next entry of the chain (none marks a free slot).
struct ScatterEntry_140ba8340
{
	unsigned __int64 m_key;           // 00
	unsigned __int64 m_value;         // 08
	ScatterEntry_140ba8340* m_next;   // 10
};

// A scatter (open hash) table keyed by an eight-byte value: the capacity at +4 (a power of two), the chain end marker
// at +0x10 and the entries at +0x20.
struct ScatterTable_140ba8340
{
	unsigned int m_unk00;                  // 00
	unsigned int m_capacity;               // 04
	unsigned int m_free;                   // 08
	unsigned int m_good;                   // 0C
	ScatterEntry_140ba8340* m_sentinel;    // 10
	void* m_unk18;                         // 18
	ScatterEntry_140ba8340* m_entries;     // 20

	bool BSTScatterTableBase_QContainsKeyImpl(const unsigned __int64& a_key) const;
};

// Whether the table holds the key.
bool ScatterTable_140ba8340::BSTScatterTableBase_QContainsKeyImpl(const unsigned __int64& a_key) const
{
	unsigned int hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	ScatterEntry_140ba8340* found = 0;
	if (m_entries)
	{
		ScatterEntry_140ba8340* entry = &m_entries[hash & (m_capacity - 1)];
		if (entry && entry->m_next)
		{
			do
			{
				if (entry->m_key == a_key)
				{
					found = entry;
					break;
				}
				entry = entry->m_next;
				if (!entry)
					break;
			} while (entry != m_sentinel);
		}
	}
	return found ? true : false;
}
}   // namespace f4m_140ba8340

// @f4 0x140ba8410
// BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSKeyword *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<BG   bstscattertable.h:916
namespace f4m_140ba8420 {
// Element of the hashed array (0x18 bytes).
struct Node140ba8420 {
    void* key;
    void* f08;
    void* f10;
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls140ba8420 {
public:
    uint32_t unk00;         // +0x00
    uint32_t f04;           // +0x04 count
    uint32_t f08;           // +0x08
    uint32_t f0c;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* f18;              // +0x18 allocator context
    Node140ba8420* f20;     // +0x20 data

    void BSTScatterTableBase_Rehash();
};

extern void* ScrapHeap_Allocate(void*, uint64_t, int);
extern void BSCRC32_GenerateCRC(int*, void*, int);
extern void BSTScatterTableKernel_SetAt_3(Cls140ba8420*, Node140ba8420*, int, Node140ba8420*);
extern void ScrapHeap_Deallocate(void*, void*);

void Cls140ba8420::BSTScatterTableBase_Rehash()
{
    uint32_t count = f04;
    Node140ba8420* old = f20;
    uint32_t cap = count ? count * 2 : 8;
    Node140ba8420* data = (Node140ba8420*)ScrapHeap_Allocate(f18, (uint64_t)cap * sizeof(Node140ba8420), 16);
    f04 = cap;
    f08 = cap;
    f20 = data;
    f0c = cap;
    if (data) {
        Node140ba8420* q = data;
        for (uint32_t i = cap; i != 0; --i) {
            q->f10 = 0;
            ++q;
        }
    }
    if (old) {
        Node140ba8420* p = old;
        uint32_t i = count;
        while (i != 0) {
            --i;
            if (p->f10) {
                int h;
                BSCRC32_GenerateCRC(&h, p->key, 0);
                BSTScatterTableKernel_SetAt_3(this, f20, h, p);
            }
            ++p;
        }
        ScrapHeap_Deallocate(f18, old);
    }
}
}   // namespace f4m_140ba8420

// @f4 0x140ba84e0
// BSTScatterTableBase<BSTScatterTableTraits<TESBoundObject *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESBoundObject *>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:916
namespace f4m_140ba84f0 {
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
}   // namespace f4m_140ba84f0

// @f4 0x140ba8610
// BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSKeyword *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<   bstscattertable.h:370
namespace f4m_140ba8620 {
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
}   // namespace f4m_140ba8620

// @f4 0x140ba8760
// BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESBoundObject *>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:370
namespace f4m_140ba8770 {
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
}   // namespace f4m_140ba8770

// @f4 0x140ba88b0
// BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSKeyword *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<BG   bstscattertable.h:1077
namespace f4m_140ba88c0 {
struct HashMap_140ba88c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_140ba88c0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_140ba88c0* map);

void BSTScatterTableBase_SetAtImpl_3(HashMap_140ba88c0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_140ba88c0

// @f4 0x140ba8940
// BSTScatterTableBase<BSTScatterTableTraits<TESBoundObject *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESBoundObject *>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:1077
namespace f4m_140ba8950 {
struct HashMap_140ba8950
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_140ba8950* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_2(HashMap_140ba8950* map);

void BSTScatterTableBase_SetAtImpl_4(HashMap_140ba8950* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_2(map);
}
}   // namespace f4m_140ba8950

// @f4 0x142a89f40
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a89f50 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a89f50

// @f4 0x142a89f60
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a89f70 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a89f70

// @f4 0x142a89f80
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a89f90 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a89f90

// @f4 0x142a89f90
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a89fa0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a89fa0

// @f4 0x142a89fb0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a89fc0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a89fc0

// @f4 0x142a89fd0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a89fe0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a89fe0

// @f4 0x142a89ff0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a8a000 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a8a000

// @f4 0x142a8a010
// `dynamic initializer for 'g_PowerArmorModMenuFactory''   powerarmormodmenu.cpp:29
namespace f4m_142a8a020 {
extern void* DAT_1458d0898;
extern char DAT_145a66dd0;
void* UI_ctor(const char* registry);
uint64_t UI_RegisterMenu(void* manager, const char* name, void* callback, int flags);
void TMenuFactory_CreateMenu();

uint64_t init_g_PowerArmorModMenuFactory()
{
    if (!DAT_1458d0898)
    {
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    }

    return UI_RegisterMenu(DAT_1458d0898, "PowerArmorModMenu", (void*)&TMenuFactory_CreateMenu, 0);
}
}   // namespace f4m_142a8a020

// @f4 0x142a8a050
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a8a060 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a68714;
extern float DAT_145a68718;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a68714 = fBS2HkScaleSC_f;
    DAT_145a68718 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a8a060

// @f4 0x142a8a080
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a8a090 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a68704;
extern float DAT_145a68708;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a68704 = fHk2BSScaleSC;
    DAT_145a68708 = fHk2BSScaleSC;
}
}   // namespace f4m_142a8a090

// @f4 0x142bcfb00
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bcfb10 {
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
void DestroyNiPtrArray_142bcfb10() {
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
}   // namespace f4m_142bcfb10
