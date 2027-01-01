#include <xmmintrin.h>
#include "bshavok/bhkworld.h"
#include "bshavok/bhkworldm.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/source/physics/physics/dynamics/world/hknpworldcinfo.h"

bhkWorldM::bhkWorldM(const hknpWorldCinfo &arInfo, const hkVector4f &arWorldSize, const hkVector4f &arBorderSize) : bhkWorld(arInfo),
                     WorldTotalSize(arWorldSize), BorderSize(arBorderSize), BroadPhaseSize(arInfo.m_broadPhaseAabb.m_max) {}

bhkWorldM::~bhkWorldM() {}

void bhkWorldM::CalcNewCenter(hkVector4f &arCenter) {
    float fc = arCenter(0);
    float fbpSize = fc < 0.0f ? -1 : 1;
    fc += (BroadPhaseSize(0) - WorldTotalSize(0)) * fbpSize;
    if (fbpSize * fc > 0.0f)
        arCenter(0) -= fc;
    float fworldSize = arCenter(1);
    float fSign = fworldSize < 0.0f ? -1 : 1;
    fworldSize += (BroadPhaseSize(1) - WorldTotalSize(1)) * fSign;
    if (fSign * fworldSize > 0.0f)
        arCenter(1) -= fworldSize;
    float fOver = arCenter(2);
    float fValue = fOver < 0.0f ? -1 : 1;
    fOver += (BroadPhaseSize(2) - WorldTotalSize(2)) * fValue;
    if (fValue * fOver > 0.0f)
        arCenter(2) -= fOver;
}
