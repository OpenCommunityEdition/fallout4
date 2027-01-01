#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x14174c6e0
// finishLoadedObjecthkRootLevelContainer   hkrootlevelcontainerreflection.cpp:122
namespace f4m_14174c6f0 {
void hkRootLevelContainer_ctor(void* param);

void finishLoadedObjecthkRootLevelContainer_f(void* param)
{
    if (param != nullptr)
    {
        hkRootLevelContainer_ctor(param);
    }
}
}   // namespace f4m_14174c6f0

// @f4 0x14174c700
// cleanupLoadedObjecthkRootLevelContainer   hkrootlevelcontainerreflection.cpp:128
namespace f4m_14174c710 {
// src: PC_PDB_2019 0x14174c710
// The reflection cleanup invokes the object's scalar deleting destructor with
// the "keep allocation" flag cleared.
extern "C" void hkRootLevelContainer_scalar_deleting_destructor(void* p, int flags);

void cleanupLoadedObjecthkRootLevelContainer_f(void* p)
{
    hkRootLevelContainer_scalar_deleting_destructor(p, 0);
}
}   // namespace f4m_14174c710
