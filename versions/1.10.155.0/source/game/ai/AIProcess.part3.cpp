#include "f4_common.h"
#include <limits.h>
#include <stddef.h>

// @f4 0x140e290a0
// AIProcess::GetTimeDelta   aiprocess.cpp:2700
namespace f4m_140e290b0 {
// Elapsed time since the stored start hour (+0x48), wrapping past midnight (DAT_142cb8f90 hours), scaled by
// DAT_142d305c0 over the value of global 0x3a (TESForm_GetFormByNumericID; value at +0x30). The current hour comes from the
// calendar in DAT_1458d0ac0 (Calendar_GetHour). Real names unknown.

extern const float DAT_142cb8f90;   // hours per day
extern const float DAT_142d305c0;   // scale numerator

struct Global140e290b0
{
    char unk00[0x30];
    float value;   // 30
};

Global140e290b0* TESForm_GetFormByNumericID(uint32_t index);

struct Calendar140e290b0;
extern Calendar140e290b0* DAT_1458d0ac0;
float Calendar_GetHour(Calendar140e290b0* calendar);

struct Timer140e290b0
{
    float GetElapsed() const;

    char unk00[0x48];
    float startHour;   // 48
};

float Timer140e290b0::GetElapsed() const
{
    Global140e290b0* global = TESForm_GetFormByNumericID(0x3a);
    float now = Calendar_GetHour(DAT_1458d0ac0);
    if (now < startHour)
        now += DAT_142cb8f90;
    return (DAT_142d305c0 / global->value) * (now - startHour);
}
}   // namespace f4m_140e290b0

// @f4 0x140e33a60
// BuildMultiTargetObjectListFunctor::operator()   aiprocess.cpp:3214
namespace f4m_140e33a70 {
struct Heap;
extern Heap DAT_1438cc980;
extern unsigned DAT_1438cce00;
void MemoryManager_UpdateInitState(Heap *, unsigned *);
void *MemoryManager_Allocate(Heap *, size_t, unsigned, bool);

static inline void *allocate(size_t size) {
  if (DAT_1438cce00 != 2)
    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
  return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

struct TESForm {
  void **methods;
  void *sourceFiles;
  unsigned flags;
  unsigned formID;
  unsigned short gameFlags;
  enum FormKind { ArmorForm = 29, WeaponForm = 43, AmmoForm = 44 };
  unsigned char formType;
  int type() const { return formType; }
};
struct TESObjectARMO : TESForm {
  char armorData[0x2a4 - sizeof(TESForm)];
  unsigned short rating;
};
struct TESObjectWEAP : TESForm {
  char weaponData[0x2cf - sizeof(TESForm)];
  enum Kind : signed char {
    None = -1,
    HandToHand,
    OneHandSword,
    OneHandDagger,
    OneHandAxe,
    OneHandMace,
    TwoHandSword,
    TwoHandAxe,
    Bow,
    Staff,
    Gun
  };
  Kind weaponType;
};

struct TESAmmo : TESForm {};
struct BGSInventoryItem {
  TESForm *object;
  void *stacks;
  unsigned BGSInventoryItem_SumStackCounts();
};
enum PackageObjectType {
  Armor = 2,
  AnyWeapon = 11,
  Clothing = 16,
  Wearable = 17,
  MeleeWeapons = 19,
  RangedWeapons = 20
};
struct ObjectHandle {
  unsigned value;
  ObjectHandle &operator=(const ObjectHandle &other) {
    value = other.value;
    return *this;
  }
};
struct FoundItem {
  ObjectHandle owner;
  TESForm *object;
  unsigned count, limit;
  void *extra;
  int type;
  unsigned short flags;
  FoundItem() {
    extra = 0;
    owner.value = 0;
    object = 0;
    flags = 0;
    type = -1;
    count = 0;
    limit = INT_MAX;
  }
  static void *operator new(size_t n) { return allocate(n); }
};
struct FoundItemList {
  FoundItem *item;
  FoundItemList *next;
  FoundItemList(FoundItem *value) : item(value), next(0) {}
  static void *operator new(size_t n) { return allocate(n); }
};
struct InventoryQuery {
  FoundItemList *results;
  PackageObjectType category;
  ObjectHandle owner;
};
unsigned BuildMultiTargetObjectListFunctor_op_call(InventoryQuery &query, BGSInventoryItem &entry) {
  TESForm *object = entry.object;
  if (object) {
    int kind = entry.object->type();
    TESObjectARMO *armor =
        kind == TESForm::ArmorForm ? static_cast<TESObjectARMO *>(object) : 0;
    TESObjectWEAP *weapon =
        kind == TESForm::WeaponForm ? static_cast<TESObjectWEAP *>(object) : 0;
    TESAmmo *ammo =
        kind == TESForm::AmmoForm ? static_cast<TESAmmo *>(object) : 0;
    bool matches = false;
    switch (query.category) {
    case AnyWeapon:
      matches = weapon != 0;
      break;
    case RangedWeapons:
      if (weapon) {
        switch (weapon->weaponType) {
        case TESObjectWEAP::Bow:
        case TESObjectWEAP::Staff:
        case TESObjectWEAP::Gun:
          matches = true;
          break;
        }
      }
      break;
    case MeleeWeapons:
      if (weapon && static_cast<unsigned>(weapon->weaponType + 1) <= 7u)
        matches = true;
      break;
    case Wearable:
      matches = ammo || armor || weapon;
      break;
    case Armor:
      matches = armor && static_cast<float>(armor->rating) > 0.f;
      break;
    case Clothing:
      matches = armor && static_cast<float>(armor->rating) == 0.f;
      break;
    }
    if (matches) {
      FoundItem *result = new FoundItem();
      result->object = entry.object;
      result->count = entry.BGSInventoryItem_SumStackCounts();
      result->owner = query.owner;
      result->type = 2;
      FoundItemList &head = *query.results;
      if (head.item) {
        FoundItemList *node = new FoundItemList(head.item);
        node->next = head.next;
        head.next = node;
      }
      head.item = result;
    }
  }
  return 1;
}
}   // namespace f4m_140e33a70
