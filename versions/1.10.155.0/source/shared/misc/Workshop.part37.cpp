#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include "BSFixedString.h"
#include <intrin.h>
#include <new>

// @f4 0x140221370
// Find<PowerUtils::GridConnection,ArrayEqualFunctor<PowerUtils::GridConnection,PowerUtils::GridConnection>,BSScrapArrayAllocator,PowerUtils::GridConnection>   bstarrayalg.h:197
namespace f4m_140221380 {
struct Entry
{
    uint32_t first;
    uint32_t second;
};

struct SearchArray
{
    uint8_t unknown000[8];
    Entry* entries;
    uint8_t unknown010[8];
    uint32_t count;
};

struct SearchValue
{
    uint32_t first;
    uint32_t second;
};

int Find_7(SearchArray* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (; startIndex < count; ++startIndex)
    {
        if (result != -1)
            break;
        Entry* entry = object->entries + startIndex;
        if (entry->first == target->first && entry->second == target->second)
            result = startIndex;
    }
    return result;
}
}   // namespace f4m_140221380

// @f4 0x1402213d0
// Find<PowerUtils::GridConnection,BSScrapArrayAllocator,PowerUtils::GridConnection>   bstarrayalg.h:220
namespace f4m_1402213e0 {
struct SearchArray
{
    uint8_t unknown000[0x8];
    uint32_t* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

struct SearchValue
{
    uint32_t first;
    uint32_t second;
};

int Find_8(SearchArray* array, const SearchValue* target)
{
    int found = -1;
    uint32_t index = 0;
    uint32_t count = array->count;
    if (count != 0)
    {
        uint64_t offset = 0;
        do
        {
            if (found != -1)
                break;
            uint32_t* entry = array->entries;
            if (entry[offset] == target->first && entry[offset + 1] == target->second)
                found = index;
            ++index;
            offset += 2;
        } while (index < count);
    }
    return found;
}
}   // namespace f4m_1402213e0

// @f4 0x140221510
// Find<Workshop::MovingStackedItem,Workshop::IsMovingStackedItemVisitor,BSTArrayHeapAllocator,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >   bstarrayalg.h:197
namespace f4m_140221520 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt60Stride70FromIndex(const BSTArrayHeapAllocator* entries, const uint32_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 28 + 24] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_140221520

// @f4 0x140221640
// FindFirstGreaterEqualSorted<Workshop::WorkshopMenuNode *,<lambda_2225447fb66634e855bb228ad83b0164>,BSTArrayHeapAllocator,Workshop::WorkshopMenuNode *>   bstarrayalg.inl:262
namespace f4m_140221650 {
void FindFirstGreaterEqualSorted_f(void* apA, void* apB, void* apC, void* apOut);

void FindFirstGreaterEqualSorted_2(void* apA, void* apB, void* apC)
{
	char acBuffer[8];
	FindFirstGreaterEqualSorted_f(apA, apB, apC, acBuffer);
}
}   // namespace f4m_140221650

// @f4 0x140221660
// FindFirstGreaterEqualSorted<Workshop::WorkshopMenuNode *,<lambda_2225447fb66634e855bb228ad83b0164>,BSTArrayHeapAllocator,Workshop::WorkshopMenuNode *>   bstarrayalg.inl:210
namespace f4m_140221670 {
struct TESForm;
struct WorkshopMenuNode;
struct WorkshopNodePointer {
  WorkshopMenuNode *node;
};
struct WorkshopChildren : BSTArrayHeapAllocator, BSTArrayBase {
  WorkshopMenuNode *get(unsigned index) const {
    return static_cast<const WorkshopNodePointer *>(data)[index].node;
  }
};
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
// src: modding community workshop menu and constructible object layouts
static int compareNodes(const WorkshopMenuNode &left,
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
int FindFirstGreaterEqualSorted_f(const WorkshopChildren &list, const WorkshopNodePointer &key,
                  void *, bool &found) {
  found = false;
  int result = -1;
  if (!list.size) {
    result = 0;
  } else {
    int low = 0;
    int high = list.size - 1;
    while (low <= high && result == -1) {
      int mid = low + ((high - low) >> 1);
      int cmp = compareNodes(*key.node, *list.get(mid));
      if (cmp > 0)
        low = mid + 1;
      else if (cmp < 0)
        high = mid - 1;
      else {
        result = mid;
        found = true;
      }
    }
    if (result == -1)
      result = low;
  }
  return result;
}
}   // namespace f4m_140221670
