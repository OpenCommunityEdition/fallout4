#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <wchar.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include <memory>
#include "BSExtraData.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <stdlib.h>
#include "BSSpinLock.h"
#include <stdarg.h>
#include <stdio.h>

// @f4 0x140046150
// ExtraDataList::RemoveExtra   extradatalist.h:858
namespace f4m_140046150 {
// src: PC_PDB_2019 0x140046150
struct BSReadWriteLock
{
    void LockForWrite() throw();
    void UnlockWrite() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_140046150
{
    explicit BSAutoWriteLock_140046150(BSReadWriteLock* l) throw() : lock(l) { lock->LockForWrite(); }
    ~BSAutoWriteLock_140046150() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

class BSExtraData;

struct BaseExtraList
{
    void RemoveExtra(BSExtraData* extra, bool deleteIt) throw();

    char data[0x18];
};

class ExtraDataList
{
public:
    void RemoveExtra(BSExtraData* extra, bool deleteIt);

    char pad00[8];
    BaseExtraList extraData;        // 0x08
    BSReadWriteLock extraLock;      // 0x20
};

void ExtraDataList::RemoveExtra(BSExtraData* extra, bool deleteIt)
{
    BSAutoWriteLock_140046150 guard(&extraLock);
    extraData.RemoveExtra(extra, deleteIt);
}
}   // namespace f4m_140046150
