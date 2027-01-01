#include "f4_common.h"
#include <new>
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141e13960
// finishLoadedObjecthkaPredictiveCompressedAnimation   hkapredictivecompressedanimationreflection.cpp:179
namespace f4m_141e13970 {
// src: PC_PDB_2019 0x141e13970

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(bool finishing) : m_finishing(finishing) {}

    bool m_finishing;
};

class hkaPredictiveCompressedAnimation
{
public:
    hkaPredictiveCompressedAnimation(hkFinishLoadedObjectFlag flag);
};

void finishLoadedObjecthkaPredictiveCompressedAnimation(void* p, bool finishing)
{
    if (p)
        new (p) hkaPredictiveCompressedAnimation(hkFinishLoadedObjectFlag(finishing));
}
}   // namespace f4m_141e13970
