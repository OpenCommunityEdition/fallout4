#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSTArray_inst.h"
#include <string.h>
#include "BSSpinLock.h"
#include "BSReadWriteLock.h"
#include "Setting.h"
#include "BSFixedString.h"
#include "BSTEventSink.h"
#include "BSIntrusiveRefCounted.h"
#include <stddef.h>


// 1.10.163: 0x1416a9990
namespace f4m_1416a9990 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);
void FUN_1416a8670(void* target, uint64_t* entry);

struct Owner_140804e60_1416a9990 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t capacityAndFlags;
    uint32_t unk44;
    union {
        uint64_t* heapEntries;
        uint64_t localEntries[1];
    };
    uint32_t entryCount;
    uint32_t unk54;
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
    uint64_t unkC0;
    BSSpinLock lock;
    uint64_t unkD0;
    uint32_t currentIndex;
};

struct ContextScope_140804e60_1416a9990 {
    ContextScope_140804e60_1416a9990(uint32_t value) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~ContextScope_140804e60_1416a9990() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

struct Locker_140804e60_1416a9990 {
    Locker_140804e60_1416a9990(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~Locker_140804e60_1416a9990()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

void FUN_1416a9990(Owner_140804e60_1416a9990* self, void* target)
{
    ContextScope_140804e60_1416a9990 context(0x73);
    Locker_140804e60_1416a9990 locker(&self->lock);
    uint32_t index = self->currentIndex;
    if (index < self->entryCount) {
        uint64_t* entries = (self->capacityAndFlags & 0x80000000) ? self->localEntries : self->heapEntries;
        FUN_1416a8670(target, &entries[index]);
    }
}
}   // namespace f4m_1416a9990
