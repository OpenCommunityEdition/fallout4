#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df1430
// finishLoadedObjectBSIStateManagerModifierBSIStateManagerStateListener   bsistatemanagermodifierreflection.cpp:171
namespace f4m_141df1440 {
extern unsigned char DAT_142e78188[];

void finishLoadedObjectBSIStateManagerModifierBSIStateManagerStateListener_f(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = 0;
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e78188);
    }
}
}   // namespace f4m_141df1440
