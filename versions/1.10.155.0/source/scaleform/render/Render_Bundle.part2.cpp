#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x14239bde0
// Scaleform::Render::Bundle::InsertEntry   render_bundle.cpp:332
namespace f4m_14239bdf0 {
void* memmove_f(void* destination, const void* source, size_t byteCount);

struct DisplayEntry;

struct DisplayArray
{
    DisplayEntry** entries;
    size_t count;
};

void Scaleform_ArrayData_Resize(DisplayArray* array, size_t count);

struct DisplayList
{
    void* owner;
    void* heap;
    DisplayArray children;

    void Render_Bundle_InsertEntry(size_t index, DisplayEntry* entry);
};

void DisplayList::Render_Bundle_InsertEntry(size_t index, DisplayEntry* entry)
{
    DisplayArray& array = children;
    Scaleform_ArrayData_Resize(&array, array.count + 1);
    const size_t count = array.count;
    if (index < count - 1)
    {
        DisplayEntry** first = array.entries + index;
        memmove_f(first + 1, first, (count - index - 1) * sizeof(*first));
    }
    new (array.entries + index) DisplayEntry*(entry);
}
}   // namespace f4m_14239bdf0

// @f4 0x14239c230
// Scaleform::Render::Bundle::RemoveEntry   render_bundle.cpp:351
namespace f4m_14239c240 {
// Removes an item from the container's array (+0x10 data, +0x18 size): uses the item's cached index (+0x12) when it
// still points at the item, otherwise searches for it and refreshes the cached index; the removal itself is virtual
// slot 2 (index, count 1). Nothing happens when the item isn't present. Real names unknown.

struct Item14239c240
{
    char unk00[0x12];
    uint16_t index;   // 12
};

class Container14239c240
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void RemoveAt(size_t index, size_t count);   // slot 2

    void Remove(Item14239c240* item);

    char unk08[0x10 - 0x08];
    Item14239c240** data;   // 10
    size_t size;            // 18
};

void Container14239c240::Remove(Item14239c240* item)
{
    size_t index = item->index;
    if (index >= size || data[index] != item) {
        index = 0;
        for (;;) {
            if (index >= size)
                return;
            if (data[index] == item)
                break;
            ++index;
        }
        item->index = (uint16_t)index;
    }
    RemoveAt(index, 1);
}
}   // namespace f4m_14239c240

// @f4 0x14239c4d0
// Scaleform::Render::BundleEntryRange::StripChainsByDepth   render_bundle.cpp:65
namespace f4m_14239c4e0 {
struct TrackInfo {
    uint8_t pad[0x48];
    uint16_t limit;         // +0x48
};

struct NodeFlags {
    uint8_t pad[0x30];
    uint8_t dirty;          // +0x30
};

struct TrackNode {
    TrackNode* next;        // +0
    TrackNode* child;       // +8
    uint16_t key;           // +0x10
    uint8_t pad12[0x28 - 0x12];
    NodeFlags* flags;       // +0x28
    uint8_t pad30[8];
    TrackInfo* info;        // +0x38
};

struct TrackList {
    TrackNode* head;        // +0
    TrackNode* tail;        // +8
};

void Render_BundleEntryRange_StripChainsByDepth(TrackList* list, uint32_t offset)
{
    TrackNode* node = list->head;
    if (!node)
        return;
    for (;;) {
        TrackNode* cur = node;
        if (node->flags)
            node->flags->dirty = 1;
        TrackNode** link = &node->child;
        if (node->child) {
            do {
                if (cur->key > (uint32_t)cur->info->limit - offset)
                    break;
                cur = *link;
                link = &cur->child;
            } while (cur->child);
        }
        cur->child = 0;
        cur->key = 0;
        if (node == list->tail)
            break;
        node = node->next;
    }
}
}   // namespace f4m_14239c4e0

// @f4 0x14239c550
// Scaleform::Render::BundleEntry::UpdateBundleEntry   render_bundle.cpp:29
namespace f4m_14239c560 {
class DispatchInterface14239c560_24 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t) = 0;
};
uint64_t Scaleform_RefCountNTSImpl_Release(uint64_t);
uint64_t Render_Bundle_UpdateChain(uint64_t, uint64_t);

uint8_t Render_BundleEntry_UpdateBundleEntry(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value91 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    const uint64_t value241 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    reinterpret_cast<DispatchInterface14239c560_24*>(value91)->Invoke(value241, arg1, arg2, arg3, arg4);
    const uint64_t value391 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (!(value391 == 0)) {
        *reinterpret_cast<uint32_t*>(value391 + 0x8) = (*reinterpret_cast<const uint32_t*>(value391 + 0x8) + 1);
        const uint64_t value561 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
        const uint8_t value601 = *reinterpret_cast<const uint8_t*>(value561 + 0x30);
        if (!(value601 == 0)) {
            Render_Bundle_UpdateChain(value561, arg1);
        }
        Scaleform_RefCountNTSImpl_Release(value561);
    }
    return 1;
}
}   // namespace f4m_14239c560

// @f4 0x14239c5f0
// Scaleform::Render::Bundle::UpdateChain   render_bundle.cpp:279
namespace f4m_14239c600 {
// Scaleform::Render::Bundle::UpdateChain
// src: PC_PDB_2019 0x14239c600

namespace Scaleform
{
namespace Render
{

class Bundle;

class BundleEntry
{
public:
    virtual void Release(bool freeMemory);      // 0x00
    BundleEntry* pNext;                         // 0x08

    void SetBundle(Bundle* pbundle, uint64_t index);

private:
    uint8_t unk10[0x18];                        // 0x10

public:
    Bundle* pBundle;                            // 0x28
};

class Bundle
{
public:
    virtual void Destroy() = 0;                                          // 0x00
    virtual void InsertEntry(uint64_t index, BundleEntry* pentry) = 0;   // 0x08
    virtual void RemoveEntries(uint64_t index, uint64_t count) = 0;      // 0x10

    void UpdateChain(BundleEntry* pnewTop);

private:
    uint8_t unk08[8];               // 0x08
    BundleEntry** mEntries;         // 0x10
    uint64_t mEntryCount;           // 0x18
    uint8_t unk20[8];               // 0x20
    BundleEntry* mTop;              // 0x28
    bool mChainChanged;             // 0x30
};

void Bundle::UpdateChain(BundleEntry* pnewTop)
{
    mChainChanged = false;

    uint64_t index = 0;
    for (BundleEntry* pentry = pnewTop; pentry != 0; pentry = pentry->pNext, ++index)
    {
        if (index < mEntryCount && pentry == mEntries[index])
            continue;

        if (pentry->pBundle == this)
        {
            uint64_t found = index;
            while (found < mEntryCount && mEntries[found] != pentry)
                ++found;

            if (found > index)
                RemoveEntries(index, found - index);

            if (index < mEntryCount && pentry == mEntries[index])
                continue;
        }

        pentry->SetBundle(this, index);
        InsertEntry(index, pentry);
    }

    if (index < mEntryCount)
        RemoveEntries(index, mEntryCount - index);

    mTop = pnewTop;
}

}
}
}   // namespace f4m_14239c600

// @f4 0x14239c700
// Scaleform::Render::BundleEntryRange::VerifyValidChildDepth   render_bundle.cpp:46
namespace f4m_14239c710 {
struct Node
{
    Node* next;
    Node* value;
};

struct Wrapper
{
    Node* current;
    Node* end;
};

void Render_BundleEntryRange_VerifyValidChildDepth(Wrapper* wrapper)
{
    Node* node = wrapper->current;
    Node* end = wrapper->end;
    while (true)
    {
        Node* item = node->value;
        while (item != 0)
            item = item->value;
        if (node == end)
            return;
        node = node->next;
    }
}
}   // namespace f4m_14239c710

// @f4 0x14239c730
// Scaleform::Render::Bundle::findEntryIndex   render_bundle.cpp:358
namespace f4m_14239c740 {
// src: reasoned pointer lookup with a validated 16-bit cached index.
bool FindCachedDisplayEntry(const void *collection, uint64_t *index,
                            void *entry) {
  const uint8_t *data = static_cast<const uint8_t *>(collection);
  uint16_t *cached = reinterpret_cast<uint16_t *>(
      static_cast<uint8_t *>(entry) + 0x12);
  uint64_t cachedIndex = *cached;
  uint64_t count = *reinterpret_cast<const uint64_t *>(data + 0x18);
  if (cachedIndex < count &&
      (*reinterpret_cast<void *const *const *>(data + 0x10))[cachedIndex] == entry) {
    *index = cachedIndex;
    return true;
  }
  uint64_t found = 0;
  if (count) {
    void *const *entries =
        *reinterpret_cast<void *const *const *>(data + 0x10);
    do {
      if (*entries == entry) {
        *cached = static_cast<uint16_t>(found);
        *index = found;
        return true;
      }
      ++found;
      ++entries;
    } while (found < count);
  }
  return false;
}
}   // namespace f4m_14239c740

// @f4 0x14239c790
// Scaleform::Render::BundleEntryRangeMatcher::setLastEntry   render_bundle.cpp:150
namespace f4m_14239c7a0 {
struct SlotArray_14239c7a0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t slots[8];   
    uint64_t count;      
};

void Render_BundleEntryRangeMatcher_setLastEntry(SlotArray_14239c7a0* array, uint64_t index, uint64_t value)
{
    uint64_t count = array->count;

    if (index < count)
    {
        array->slots[index] = value;
        return;
    }

    if (index >= 8)
        return;

    if (count < index)
    {
        do
        {
            array->slots[array->count] = 0;
            ++array->count;
        } while (array->count < index);
    }

    ++array->count;
    array->slots[index] = value;
}
}   // namespace f4m_14239c7a0

// @f4 0x142b319e0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_array.h:61
namespace f4m_142b319f0 {
struct Matrix3x4
{
    float rows[3][4];
};

extern Matrix3x4 Render_Matrix3x4_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix142b319f0()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.rows[0][0] = 1.0f;
    Render_Matrix3x4_Identity.rows[1][1] = 1.0f;
    Render_Matrix3x4_Identity.rows[2][2] = 1.0f;
}
}   // namespace f4m_142b319f0

// @f4 0x142b31a20
// `dynamic initializer for 'Scaleform::Render::SortKeyInterface::NullInterface''   render_bundle.cpp:26
namespace f4m_142b31a30 {
void destroy_NullInterface();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_NullInterface()
{
    atexit_f(destroy_NullInterface);
}
}   // namespace f4m_142b31a30

// @f4 0x142c01b60
// `dynamic atexit destructor for 'Scaleform::Render::SortKeyInterface::NullInterface''
namespace f4m_142c01b70 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142f008a0;
extern void* Render_SortKeyInterface_NullInterface;

void destroy_NullInterface()
{
    Render_SortKeyInterface_NullInterface = &DAT_142f008a0;
}
}   // namespace f4m_142c01b70
