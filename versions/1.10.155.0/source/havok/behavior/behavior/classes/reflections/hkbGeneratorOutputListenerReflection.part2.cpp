#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x142af96e0
// `dynamic initializer for 'hkbGeneratorOutputListenerClass''   hkbgeneratoroutputlistenerreflection.cpp:52
namespace f4m_142af96f0 {
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbGeneratorOutputListenerClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hkbGeneratorOutputListenerClass()
{
    hkClass_ctor(hkbGeneratorOutputListenerClass_f, "hkbGeneratorOutputListener", hkReferencedObjectClass_f, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142af96f0
