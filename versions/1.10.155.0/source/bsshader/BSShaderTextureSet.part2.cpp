#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x1427bd490
// BSShaderTextureSet::SetAllowDegradeOverride   bsshadertextureset.cpp:23
namespace f4m_1427bd4a0 {
// The thread-local byte written by the setter.  src: reasoned name
extern "C" __declspec(thread) uint8_t bAllowDegrade;

// Stores the flag in this thread's slot.  src: reasoned name
void ThreadFlag_Set(uint8_t value)
{
    bAllowDegrade = value;
}
}   // namespace f4m_1427bd4a0
