#include "f4_common.h"
#include "BSExtraData.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"


// 1.10.163: 0x140227d40
namespace f4m_140227d40 {
void FUN_1400244d0(BSSpinLock* lock, int spinCount);
int FUN_140217720(void* context, void* item);

struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct LockedContainer {
    char field_00[0x70];
    ItemArray items;
    char field_88[0x38];
    BSSpinLock lock;
};

struct SpinLockGuard {
    BSSpinLock* lock;

    SpinLockGuard(BSSpinLock* target) : lock(target)
    {
        FUN_1400244d0(lock, 0);
    }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

// Calls a function on each element, last to first, while it keeps returning one.
int FUN_140227d40(LockedContainer* container, void* context)
{
    SpinLockGuard guard(&container->lock);
    int result = 1;
    for (int64_t index = static_cast<int>(container->items.base.size) - 1; index >= 0 && result == 1; --index) {
        void* item = static_cast<void**>(container->items.allocator.data)[index];
        result = FUN_140217720(context, item);
    }
    return result;
}
}   // namespace f4m_140227d40
