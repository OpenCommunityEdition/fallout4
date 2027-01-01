#include <xmmintrin.h>
#include "bshavok/bhkworld.h"
#include "bshavok/bhkworldm.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/source/physics/physics/dynamics/world/hknpworldcinfo.h"

bhkWorldM::bhkWorldM(const hknpWorldCinfo &arInfo, const hkVector4f &arWorldSize, const hkVector4f &arBorderSize) : bhkWorld(arInfo),
                     WorldTotalSize(arWorldSize), BorderSize(arBorderSize), BroadPhaseSize(arInfo.m_broadPhaseAabb.m_max) {}

bhkWorldM::~bhkWorldM() {}
