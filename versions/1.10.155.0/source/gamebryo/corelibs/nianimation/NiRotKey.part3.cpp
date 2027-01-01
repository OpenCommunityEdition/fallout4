#include "f4_common.h"
#include <stdint.h>

// @f4 0x141c2ddb0
// NiRotKey::Interpolate   nirotkey.cpp:146
namespace f4m_141c2ddc0 {
// src: PC_PDB_2019 0x141c2ddc0

extern float DAT_142c48d60;

class NiQuaternion
{
public:
    float m_fw;
    float m_fx;
    float m_fy;
    float m_fz;

    NiQuaternion(float fw, float fx, float fy, float fz);
};

class NiAnimationKey
{
public:
    float m_fTime;
};

class NiRotKey
{
protected:
    // src: PC_PDB_2019 0x141c2ddc0
    static void Interpolate(float fTime, const NiAnimationKey* pKey0,
                            const NiAnimationKey* pKey1, void* pResult);
};

void NiRotKey::Interpolate(float fTime, const NiAnimationKey* pKey0,
                           const NiAnimationKey* pKey1, void* pResult)
{
    *static_cast<NiQuaternion*>(pResult) = NiQuaternion(DAT_142c48d60, 0.0f, 0.0f, 0.0f);
}
}   // namespace f4m_141c2ddc0

// @f4 0x142af1310
// `dynamic initializer for 'theNiRotKeyautoloader''   nirotkey.cpp:21
namespace f4m_142af1320 {
extern uint32_t NiRotKeyautoloaderresult;

uint32_t NiRotKey_RegisterLoader();

// Startup initializer: caches the value computed once at load.
void init_theNiRotKeyautoloader()
{
    NiRotKeyautoloaderresult = NiRotKey_RegisterLoader();
}
}   // namespace f4m_142af1320
