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

// @f4 0x140221430
// Find<PowerUtils::GridSaveLoadData,<lambda_e577d06be133bb62af0a48d0144361c8>,BSTObjectArenaScrapAlloc,PowerUtils::GridSaveLoadData,32>   bstarrayalg.h:226
namespace f4m_140221440 {
// 12-byte element: an unordered pair of ids and a value.  src: reasoned layout (pair compared both ways)
struct IdPair140221440 {
    uint32_t first;
    uint32_t second;
    uint32_t value;
};
// Segmented array: blocks of 32 elements, the next block's address stored right after the last slot.
// src: reasoned layout (block walk, cursors at +0x28/+0x30)
struct Block140221440 {
    IdPair140221440 items[32];
    Block140221440* next;
};

struct SegmentIterator140221440 {
    IdPair140221440* current;
    Block140221440* block;

    SegmentIterator140221440(IdPair140221440* position, Block140221440* owner) : current(position), block(owner) {}
    SegmentIterator140221440(const SegmentIterator140221440& other) : current(other.current), block(other.block) {}
};

struct SegmentedArray140221440 {
    void* unk00;
    Block140221440* readBlock;
    void* unk10;
    Block140221440* lastBlock;
    void* unk20;
    IdPair140221440* writeCursor;
    IdPair140221440* readCursor;

    inline IdPair140221440* Normalize(IdPair140221440* position) const
    {
        Block140221440* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (IdPair140221440*)block->next;
        }
        return position;
    }

    inline SegmentIterator140221440 Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator140221440(Normalize(writeCursor), 0)
                                         : SegmentIterator140221440(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element matching *value in read order, -1 when absent)
int SegmentedEdgeArray_IndexOf_140221440(SegmentedArray140221440* array, const IdPair140221440* value)
{
    int index = 0;
    SegmentIterator140221440 it = array->Begin();
    IdPair140221440* end = array->Normalize(array->writeCursor);
    IdPair140221440* current = it.current;
    Block140221440* block = it.block;
    while (current != end) {
        if ((current->first == value->first && current->second == value->second) || (current->first == value->second && current->second == value->first))
            return index;
        ++current;
        ++index;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (IdPair140221440*)block;
        }
    }
    return -1;
}
}   // namespace f4m_140221440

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

// @f4 0x140221b60
// BSTArray<NiPointer<TESObjectREFR>,BSScrapArrayAllocator>::ForEach<<lambda_02b4f902a778904d66a50532ff27a5c8> >   bstarray.h:700
namespace f4m_140221b70 {
struct Item;
struct Target;

void TESObjectREFR_CopyInventoryList(Item* a_item, Target* a_target, void* a_extra, bool a_flag);

// The caller's context: a reference to the target every item is applied to.
struct ApplyContext
{
	Target*& target;
};

// An array of item pointers (block at +8, count at +0x18).
struct ItemList
{
	void* unk00;
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	Item** begin() const
	{
		if (!base.size)
			return 0;
		return static_cast<Item**>(allocator.data);
	}

	Item** end() const
	{
		if (!base.size)
			return 0;
		return static_cast<Item**>(allocator.data) + base.size;
	}

	int BSTArray_ForEach_3(ApplyContext& a_context);
};

// Applies every item of the list to the context's target; always carries on.
int ItemList::BSTArray_ForEach_3(ApplyContext& a_context)
{
	for (Item* item : *this)
	{
		if (item)
			TESObjectREFR_CopyInventoryList(item, a_context.target, 0, true);
	}
	return 1;
}
}   // namespace f4m_140221b70
