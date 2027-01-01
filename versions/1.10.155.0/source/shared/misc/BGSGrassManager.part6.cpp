#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <string.h>
#include <type_traits>
#include <emmintrin.h>
#include "NiPoint3.h"

// @f4 0x140192820
// BGSGrassManager::CheckCreateFromDensity   bgsgrassmanager.cpp:442
namespace f4m_140192830 {
namespace BSRandom { int Int(int aMin, int aMax); }

class BGSGrassManager
{
public:
    bool CheckCreateFromDensity(float fgrassSizeInv, const float* apfDensityA, float afX, float afY);
};

// src: PC_PDB_2019 0x140192830
bool BGSGrassManager::CheckCreateFromDensity(float fgrassSizeInv, const float* apfDensityA, float afX, float afY)
{
    float fx = afX * 2.0f * fgrassSizeInv;
    float fy = afY * 2.0f * fgrassSizeInv;
    int ix = (int)fx;
    int iy = (int)fy;
    fx -= (float)ix;
    fy -= (float)iy;
    float d00 = apfDensityA[iy * 3 + ix];
    float d01 = apfDensityA[iy * 3 + ix + 1];
    float d10 = apfDensityA[(iy + 1) * 3 + ix];
    float d11 = apfDensityA[(iy + 1) * 3 + ix + 1];
    float density = ((1.0f - fx) * d00 + fx * d01) * (1.0f - fy) + ((1.0f - fx) * d10 + fx * d11) * fy;
    int threshold = (int)(__int64)(density * 32768.0f);
    return threshold != 0 && BSRandom::Int(0, 0x7fff) < threshold;
}
}   // namespace f4m_140192830
