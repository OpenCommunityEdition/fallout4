#include "f4_common.h"
#include <windows.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x142ae30b0
// `dynamic initializer for 'hkThreadNumber''   hkjobqueue.cpp:37
namespace f4m_142ae30c0 {
extern uint32_t hkThreadNumber_f;
extern uint32_t destroy_hkThreadNumber;

void atexit_f(uint32_t* key);

void init_hkThreadNumber()
{
    uint32_t key = TlsAlloc();
    hkThreadNumber_f = key;
    atexit_f(&destroy_hkThreadNumber);
}
}   // namespace f4m_142ae30c0
