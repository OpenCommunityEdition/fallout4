#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x140f8c360
// AnimationGraph::AnimationGraph   animationgraph.cpp:20
namespace f4m_140f8c370 {
extern void* DAT_145ac72f8;

void* AnimationGraph_ctor(void* object)
{
    DAT_145ac72f8 = object;
    return object;
}
}   // namespace f4m_140f8c370
