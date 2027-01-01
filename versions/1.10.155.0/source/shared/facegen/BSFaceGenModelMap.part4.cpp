#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <string.h>
#include <new>
#include <atomic>
#include "BSTArray.h"
#include <DirectXMath.h>

// @f4 0x140680a10
// BSFaceGenModelMap::Remove   bsfacegenmodelmap.cpp:58
namespace f4m_140680a20 {
class BSReadWriteLock
{
public:
    void BSReadWriteLock_LockForWrite() throw();     // LockForWrite
    void UnlockWrite() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_140680a20
{
    explicit BSAutoWriteLock_140680a20(BSReadWriteLock* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForWrite(); }
    ~BSAutoWriteLock_140680a20() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

void BSCRC32_GenerateCRC(uint32_t& crc, uint64_t data, uint32_t seed) throw();

struct Table_140680a20
{
    char pad00[0x20];
    void* entries;          // 0x20
    bool BSTScatterTableKernel_ConditionalRemoveAt(void* entries, uint32_t hash, const uint64_t* key, void* out) throw();
};

struct Registry_140680a20
{
    char pad00[8];
    Table_140680a20 table;  // 0x08
    BSReadWriteLock lock;   // 0x30

    bool BSFaceGenModelMap_Remove(const uint64_t* key);
};

bool Registry_140680a20::BSFaceGenModelMap_Remove(const uint64_t* key)
{
    BSAutoWriteLock_140680a20 guard(&lock);
    Table_140680a20* t = &table;
    uint32_t hash;
    BSCRC32_GenerateCRC(hash, *key, 0);
    bool out;
    return t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, key, &out);
}
}   // namespace f4m_140680a20
