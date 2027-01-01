#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1428cd250
// NiCullingProcess::SetIgnorePreprocess   nicullingprocess.h:113
namespace f4m_1428cd260 {
struct Obj {
    char m_pad_0x0[0x11e];
    unsigned char m_value;
};

void NiCullingProcess_SetIgnorePreprocess(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_1428cd260
