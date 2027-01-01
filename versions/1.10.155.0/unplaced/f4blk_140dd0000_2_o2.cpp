#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"


// 1.10.163: 0x140dd2840
namespace f4m_140dd2840 {
struct ElementPair_140dd2840
{
    uint64_t key;
    void* object;
};

struct ObjectWithType_140dd2840
{
    uint8_t unk00[0x18];
    int32_t type;
};

struct PairArray_140dd2840
{
    ElementPair_140dd2840* data;
    uint8_t unk08[8];
    uint32_t count;
};

void FUN_140f5de90(ObjectWithType_140dd2840* object);

int FUN_140dd2840(PairArray_140dd2840* array)
{
    ElementPair_140dd2840* end = 0;
    ElementPair_140dd2840* begin = 0;
    if (array->count != 0)
    {
        begin = array->data;
        end = begin + array->count;
    }
    for (ElementPair_140dd2840* pair = begin; pair != end; ++pair)
    {
        ObjectWithType_140dd2840* object = (ObjectWithType_140dd2840*)pair->object;
        if (object->type == 4)
            FUN_140f5de90(object);
    }
    return 1;
}
}   // namespace f4m_140dd2840

// 1.10.163: 0x140dd2f50
namespace f4m_140dd2f50 {
struct Item_140dd2f50
{
    void* a;
    void* b;
};

bool FUN_1401a6c20(Item_140dd2f50* item, void* arg);
int FUN_140de6400(void* visitor, Item_140dd2f50* item);

struct ItemList_140dd2f50
{
    Item_140dd2f50* data;       // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Item_140dd2f50* begin() { return size == 0 ? 0 : data; }
    Item_140dd2f50* end() { return size == 0 ? 0 : data + size; }
};

int FUN_140dd2f50(ItemList_140dd2f50* list, void** visitor)
{
    Item_140dd2f50* it = list->begin();
    Item_140dd2f50* last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        if (FUN_1401a6c20(it, 0))
        {
            result = FUN_140de6400(*visitor, it);
            if (result != 1)
                break;
        }
        else
        {
            result = 1;
        }
    }
    return result;
}
}   // namespace f4m_140dd2f50

// 1.10.163: 0x140dd2fe0
namespace f4m_140dd2fe0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140dd2fe0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140dd2fe0* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140dd2fe0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140dd2fe0 {
    explicit ReadLockGuard140dd2fe0(ReadWriteLock140dd2fe0* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140dd2fe0() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140dd2fe0* lock;
};

struct Collection140dd2fe0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140dd2fe0 lock;  // 78

    void FUN_140dd2fe0(void* argument);
};
// Work on the items with `argument`.
void FUN_140dd2f50(void* items, void* argument) throw();

// Run FUN_140dd2f50 on the items under the read lock.
void Collection140dd2fe0::FUN_140dd2fe0(void* argument)
{
    ReadLockGuard140dd2fe0 guard(&lock);
    FUN_140dd2f50(items, argument);
}
}   // namespace f4m_140dd2fe0
