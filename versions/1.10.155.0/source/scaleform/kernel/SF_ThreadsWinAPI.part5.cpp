#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <string.h>

// @f4 0x1420401f0
// Scaleform::Mutex::TryAcquire   sf_threadswinapi.cpp:251
namespace f4m_142040200 {
struct LockObject_142040200
{
    HANDLE handle;      
    uint32_t unk08;     
    uint32_t count;     
};

struct LockHolder_142040200
{
    void* unk00;                    
    LockObject_142040200* lock;     
};

bool Scaleform_Mutex_TryAcquire(LockHolder_142040200* holder)
{
    LockObject_142040200* lock = holder->lock;
    if (WaitForSingleObject(lock->handle, 0) != WAIT_OBJECT_0)
        return false;
    ++lock->count;
    return true;
}
}   // namespace f4m_142040200
