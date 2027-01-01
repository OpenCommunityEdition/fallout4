#include <xmmintrin.h>
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/physics/physics/dynamics/simulation/spacesplitter/hknpspacesplitter.h"
#include "havok/source/physics/physics/collide/hknpcollideshareddata.h"
#include "havok/source/physics/physics/dynamics/solver/hknpsolverinfo.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"

void hknpModifierSharedData::initSt(hknpWorld *apHknpWorld) {
    hkSimdFloat32 kCollisionTolerance = apHknpWorld->m_collisionTolerance;
    m_solverInfo = &apHknpWorld->m_solverInfo;
    hknpSpaceSplitter *pSpaceSplitter = apHknpWorld->m_spaceSplitter;
    m_collisionTolerance = kCollisionTolerance;
    m_spaceSplitter = pSpaceSplitter;
}
