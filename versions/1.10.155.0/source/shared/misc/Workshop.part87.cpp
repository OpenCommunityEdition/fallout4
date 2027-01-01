#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "BSTArray.h"

// @f4 0x140211860
// Workshop::RunBedChecks   workshop.cpp:7017
namespace f4m_140211870 {
struct Object;
struct Local8;

struct Object
{
	char pad00[0x100];
	unsigned __int64 u100;
};

struct Local8
{
	char pad00[0x8];
};

extern unsigned char Workshop_PerformBedChecksG;
extern unsigned __int64 DAT_1458dff40;
void ExtraDataList_ForEachLinkedRefChild(unsigned __int64, void*, unsigned __int64);
void Workshop_RecalculateResources(Object*);

void Workshop_RunBedChecks(Object* apThis)
{
	Local8 kLocal8;
	if (apThis)
	{
	if (Workshop_PerformBedChecksG)
	{
	ExtraDataList_ForEachLinkedRefChild(apThis->u100, &kLocal8, DAT_1458dff40);
	Workshop_RecalculateResources(apThis);
	Workshop_PerformBedChecksG = 0;
	}
	}
}
}   // namespace f4m_140211870

// @f4 0x140211be0
// <lambda_5fc654ea4451c2dd5cbcfa658c8007f3>::operator()   workshop.cpp:7098
namespace f4m_140211bf0 {
uint64_t BSTSingletonImplicit_QInstance(uint64_t);
uint64_t Workshop_WorkshopCanShowRecipe(uint64_t, uint64_t);
uint64_t lambda_4835b2d0_op_call(uint64_t, uint64_t, uint32_t, uint32_t, uint64_t);
uint64_t BGSListForm_ForEachInList(uint64_t, uint64_t);

uint32_t lambda_5fc654ea_op_call(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    struct LocalHelperState2 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState2 localState2;
    uint64_t localState3;
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value121 = *reinterpret_cast<const uint64_t*>(value61);
    if (!((value121 == 0) || ((static_cast<uint8_t>(((*reinterpret_cast<const uint32_t*>(value121 + 0x10)) >> 5)) & 1) != 0))) {
        localState3 = arg2;
        const uint64_t callResult431 = BSTSingletonImplicit_QInstance(value121);
        const uint64_t value481 = *reinterpret_cast<const uint64_t*>(callResult431 + 0xc10);
        const uint64_t value551 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t value581 = *reinterpret_cast<const uint64_t*>(value551);
        const uint64_t value661 = localState3;
        const uint64_t callResult751 = Workshop_WorkshopCanShowRecipe(value661, (value481 == value581) ? static_cast<uint64_t>(0) : value581);
        if (!(static_cast<uint8_t>(callResult751) == 0)) {
            const uint64_t value841 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
            *reinterpret_cast<uint8_t*>(value841) = 1;
            const uint64_t value911 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
            const uint64_t value951 = localState3;
            localState1.value1 = value911;
            const uint64_t value1051 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
            localState1.value2 = value1051;
            const uint64_t value1141 = *reinterpret_cast<const uint64_t*>(value951 + 0x60);
            if ((value1141 == 0) || ((*reinterpret_cast<const uint8_t*>(value1141 + 0x1a)) != 0x5e)) {
                lambda_4835b2d0_op_call(reinterpret_cast<uintptr_t>(&localState1), value951, 0, 0, value1141);
            } else {
                localState2.value1 = reinterpret_cast<uintptr_t>(&localState1);
                localState2.value2 = reinterpret_cast<uintptr_t>(&localState3);
                BGSListForm_ForEachInList(value1141, reinterpret_cast<uintptr_t>(&localState2));
            }
        }
    }
    return 1;
}
}   // namespace f4m_140211bf0

// @f4 0x140211e90
// <lambda_428201676923e80b0b5b9949378bdb12>::operator()   workshop.cpp:7230
namespace f4m_140211ea0 {
struct TESForm {
    uint8_t unk00[0x1a];
    uint8_t formType;
};

struct FormRegistry;
struct FormOwner;
void lambda_4835b2d0_op_call(FormRegistry* registry, FormOwner* owner, TESForm* typed, FormOwner* source, TESForm* other);

struct RegisterFormFunctor {
    uint32_t lambda_42820167_op_call(TESForm* form);

    FormRegistry* registry;
    FormOwner** owner;
};

// Registers the form under the matching slot.
uint32_t RegisterFormFunctor::lambda_42820167_op_call(TESForm* form) {
    if (form->formType == 4) {
        lambda_4835b2d0_op_call(registry, *owner, form, *owner, 0);
    } else {
        lambda_4835b2d0_op_call(registry, *owner, 0, *owner, form);
    }
    return 1;
}
}   // namespace f4m_140211ea0

// @f4 0x140211ee0
// <lambda_2225447fb66634e855bb228ad83b0164>::operator()   workshop.cpp:7124
namespace f4m_140211ef0 {
struct TESForm;
struct WorkshopChildren : BSTArrayHeapAllocator, BSTArrayBase {};
extern const char *TESFullName_GetFullName(TESForm *);
extern int BGSListForm_GetItemIndex(TESForm *, TESForm *);
struct BGSConstructibleObject {
  char recordData[0x60];
  TESForm *createdItem;
  struct BGSKeyword *benchKeyword;
  unsigned short numConstructed;
  unsigned short workshopPriority;
};
struct WorkshopMenuNode {
  TESForm *filterKeyword;
  WorkshopMenuNode *parent;
  WorkshopChildren children;
  BGSConstructibleObject *recipe, *sourceFormListRecipe;
  TESForm *form;

  void copyName(char (&buffer)[1024]) const {
    if (recipe) {
      const char *name = TESFullName_GetFullName(recipe->createdItem);
      if (name && *name) {
        TESForm *item = recipe->createdItem;
        strcpy_s(buffer, sizeof(buffer), TESFullName_GetFullName(item));
      }
    } else if (form)
      strcpy_s(buffer, sizeof(buffer), TESFullName_GetFullName(form));
    else if (filterKeyword)
      strcpy_s(buffer, sizeof(buffer), TESFullName_GetFullName(filterKeyword));
  }
};
int lambda_2225447f_op_call(void *, const WorkshopMenuNode &left,
                  const WorkshopMenuNode &right) {
  TESForm *a =
      left.sourceFormListRecipe ? left.sourceFormListRecipe->createdItem : 0;
  TESForm *b =
      right.sourceFormListRecipe ? right.sourceFormListRecipe->createdItem : 0;
  int comparison = 0;
  if (a != b) {
    if (a && b) {
      unsigned short y = right.sourceFormListRecipe->workshopPriority,
                     x = left.sourceFormListRecipe->workshopPriority;
      if (x < y)
        return -1;
      comparison = x > y;
      if (!comparison) {
        const char *first = TESFullName_GetFullName(a);
        const char *second = TESFullName_GetFullName(b);
        if (!first || !*first)
          return -1;
        if (!second || !*second)
          return 1;
        comparison = strcmp(first, second);
      }
    } else {
      unsigned short x = left.recipe->workshopPriority,
                     y = right.recipe->workshopPriority;
      if (x < y)
        return -1;
      comparison = x > y;
    }
  } else if (a) {
    int x = BGSListForm_GetItemIndex(a, left.form);
    int y = BGSListForm_GetItemIndex(b, right.form);
    if (x < y)
      return -1;
    comparison = x > y;
  }
  if (comparison)
    return comparison;
  if (left.recipe && right.recipe) {
    unsigned x = left.recipe->workshopPriority,
             y = right.recipe->workshopPriority;
    if (x < y)
      return -1;
    if (x > y)
      return 1;
  }
  char first[1024] = "\0";
  left.copyName(first);
  char second[1024] = "\0";
  right.copyName(second);
  return strncmp(first, second, sizeof(first));
}
}   // namespace f4m_140211ef0
