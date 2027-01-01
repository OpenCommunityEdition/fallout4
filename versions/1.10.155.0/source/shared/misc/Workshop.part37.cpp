#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include "BSFixedString.h"
#include <intrin.h>
#include <new>

// @f4 0x1402210a0
// Find<TESObjectREFR *,ArrayEqualFunctor<TESObjectREFR *,TESObjectREFR *>,BSScrapArrayAllocator,TESObjectREFR *>   bstarrayalg.h:197
namespace f4m_1402210b0 {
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
}   // namespace f4m_1402210b0

// @f4 0x1402210f0
// Find<TESObjectREFR *,ArrayEqualFunctor<TESObjectREFR *,TESObjectREFR *>,BSTArrayHeapAllocator,TESObjectREFR *>   bstarrayalg.h:197
namespace f4m_140221100 {
struct TESObjectREFR;  // TESObjectREFR

// BSTArray<TESObjectREFR*, BSTArrayHeapAllocator>
struct TESObjectREFRPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<TESObjectREFR*, TESObjectREFR*>: tells whether two items are the same.
struct TESObjectREFREqualFunctor {
    bool operator()(const TESObjectREFR* a, const TESObjectREFR* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_2(TESObjectREFRPtrArray& array, TESObjectREFR*& key, uint32_t start, TESObjectREFREqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<TESObjectREFR**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140221100

// @f4 0x140221140
// Find<TESObjectREFR *,ArrayEqualFunctor<TESObjectREFR *,BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> > >,BSTObjectArenaScrapAlloc,BSPointerHandleSmartPointer   bstarrayalg.h:226
namespace f4m_140221150 {
// Segmented pointer array: blocks of 32 pointers, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct PointerBlock140221150 {
    void* items[32];
    PointerBlock140221150* next;
};

struct SegmentIterator140221150 {
    void** current;
    PointerBlock140221150* block;

    SegmentIterator140221150(void** position, PointerBlock140221150* owner) : current(position), block(owner) {}
    SegmentIterator140221150(const SegmentIterator140221150& other) : current(other.current), block(other.block) {}
};

struct SegmentedPointerArray140221150 {
    void* unk00;
    PointerBlock140221150* readBlock;
    void* unk10;
    PointerBlock140221150* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        PointerBlock140221150* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator140221150 Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator140221150(Normalize(writeCursor), 0)
                                         : SegmentIterator140221150(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element equal to *value in read order, -1 when absent)
int SegmentedPointerArray_IndexOf_140221150(SegmentedPointerArray140221150* array, void* const* value)
{
    int index = 0;
    SegmentIterator140221150 it = array->Begin();
    void** end = array->Normalize(array->writeCursor);
    void** current = it.current;
    PointerBlock140221150* block = it.block;
    while (current != end) {
        if (*current == *value)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return -1;
}
}   // namespace f4m_140221150

// @f4 0x140221210
// Find<TESObjectREFR *,ArrayEqualFunctor<TESObjectREFR *,BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> > >,BSScrapArrayAllocator,BSPointerHandleSmartPointer<BS   bstarrayalg.h:197
namespace f4m_140221220 {
int32_t Find_3(const void* self, const uint64_t* val, uint32_t startIdx) {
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
}   // namespace f4m_140221220

// @f4 0x140221280
// Find<TESObjectREFR *,BSScrapArrayAllocator,TESObjectREFR *>   bstarrayalg.h:220
namespace f4m_140221290 {
// Find_4: qword-key linear search, implicit start=0; address-unique stand-in (L11/L45).
struct ArrQword140221290 {
    void* vptr;
    void* data;
    uint32_t capacity;
    uint32_t reserved14;
    uint32_t size;
};

int Find_4(const ArrQword140221290* self, const uint64_t* key) {
    int index = -1;
    for (uint32_t i = 0; i < self->size && index == -1; ++i)
        if (((const uint64_t*)self->data)[i] == *key) index = i;
    return index;
}
}   // namespace f4m_140221290

// @f4 0x1402212d0
// Find<TESObjectREFR *,BSScrapArrayAllocator,BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> > >   bstarrayalg.h:220
namespace f4m_1402212e0 {
struct LookupKey {
    const void* object;
};

struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int Find_5(PointerArray* array, LookupKey* key)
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
}   // namespace f4m_1402212e0

// @f4 0x140221320
// Find<TESObjectREFR *,BSTArrayHeapAllocator,TESObjectREFR *>   bstarrayalg.h:220
namespace f4m_140221330 {
struct TESObjectREFR;  // TESObjectREFR

// BSTArray<TESObjectREFR*, BSTArrayHeapAllocator>
struct TESObjectREFRPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_6(TESObjectREFRPtrArray& array, TESObjectREFR*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<TESObjectREFR**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140221330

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

// @f4 0x140221560
// Find<hknpBodyId,ArrayEqualFunctor<hknpBodyId,hknpBodyId>,BSTObjectArenaScrapAlloc,hknpBodyId,32>   bstarrayalg.h:226
namespace f4m_140221570 {
// Segmented dword array: blocks of 32 dwords, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct DwordBlock140221570 {
    uint32_t items[32];
    DwordBlock140221570* next;
};

struct SegmentIterator140221570 {
    uint32_t* current;
    DwordBlock140221570* block;

    SegmentIterator140221570(uint32_t* position, DwordBlock140221570* owner) : current(position), block(owner) {}
    SegmentIterator140221570(const SegmentIterator140221570& other) : current(other.current), block(other.block) {}
};

struct SegmentedDwordArray140221570 {
    void* unk00;
    DwordBlock140221570* readBlock;
    void* unk10;
    DwordBlock140221570* lastBlock;
    void* unk20;
    uint32_t* writeCursor;
    uint32_t* readCursor;

    inline uint32_t* Normalize(uint32_t* position) const
    {
        DwordBlock140221570* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (uint32_t*)block->next;
        }
        return position;
    }

    inline SegmentIterator140221570 Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator140221570(Normalize(writeCursor), 0)
                                         : SegmentIterator140221570(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element equal to *value in read order, -1 when absent)
int SegmentedDwordArray_IndexOf_140221570(SegmentedDwordArray140221570* array, const uint32_t* value)
{
    int index = 0;
    SegmentIterator140221570 it = array->Begin();
    uint32_t* end = array->Normalize(array->writeCursor);
    uint32_t* current = it.current;
    DwordBlock140221570* block = it.block;
    while (current != end) {
        if (*current == *value)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (uint32_t*)block;
        }
    }
    return -1;
}
}   // namespace f4m_140221570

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

// @f4 0x1402219b0
// BSTArray<Workshop::DeletedItemInfo *,BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<Workshop::DeletedItemInfo> >   bstarray.h:676
namespace f4m_1402219c0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct AllocationArray
{
    void** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    void** GetIterator(uint32_t index) const
    {
        void** iterator = 0;
        if (count)
        {
            iterator = entries + index;
        }
        return iterator;
    }
};

uint32_t BSTArray_ForEach(const AllocationArray* allocations)
{
    for (void** entry = allocations->GetIterator(0), **end = allocations->GetIterator(allocations->count);
         entry != end; ++entry)
    {
        void* memory = *entry;
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
    }
    return 1;
}
}   // namespace f4m_1402219c0

// @f4 0x140221a30
// BSTArray<PowerUtils::PowerGrid *,BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<PowerUtils::PowerGrid> >   bstarray.h:676
namespace f4m_140221a40 {
// PowerUtils::PowerGrid is a private element type.  src: PDB 1.10.155
struct PowerGrid;

// BSTArray<T, Allocator>: the allocator's block members come first, the
// element-count base second.  src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() const
    {
        T* p = nullptr;
        if (size != 0) {
            p = (T*)data;
        }
        return p;
    }

    T* end() const
    {
        T* p = nullptr;
        if (size != 0) {
            p = (T*)data + size;
        }
        return p;
    }
};

namespace BSContainer {
// src: PDB 1.10.155
template <class T>
class ArrayElementDeleter {
};
}  // namespace BSContainer

// PowerUtils::PowerGrid::~PowerGrid  // src: PDB 1.10.155
void PowerUtils_PowerGrid_dtor(PowerGrid* grid);
// MemoryManager::UpdateInitState  // src: PDB 1.10.155
void MemoryManager_UpdateInitState(unsigned char* buffer, unsigned* fence);
// MemoryManager::Deallocate  // src: PDB 1.10.155
void MemoryManager_Deallocate(void* heap, PowerGrid* ptr, bool freeMemory);

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// BSTArray<PowerUtils::PowerGrid *,BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<PowerUtils::PowerGrid>>  // src: PDB 1.10.155
__int64 BSTArray_ForEach_2(BSTArray<PowerGrid*, BSTArrayHeapAllocator>* array,
                      BSContainer::ArrayElementDeleter<PowerGrid>* deleter)
{
    PowerGrid** it = array->begin();
    PowerGrid** itEnd = array->end();
    for (; it != itEnd; ++it) {
        PowerGrid* element = *it;
        if (element != nullptr) {
            PowerUtils_PowerGrid_dtor(element);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(DAT_1438cc980, element, false);
        }
    }
    return 1;
}
}   // namespace f4m_140221a40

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
