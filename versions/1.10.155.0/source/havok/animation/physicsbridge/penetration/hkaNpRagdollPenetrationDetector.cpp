#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/animation/physicsbridge/penetration/hkanpragdollpenetrationdetector.h"
#include "havok/source/common/base/container/array/hkarray.h"

void hkaNpRagdollPenetrationDetector::resetBoneStates() {
    for (int i = 0; i < m_boneStates.getSize(); ++i)
        m_boneStates[i] = HK_YESP;
    m_ragdollIsOut = false;
}

hkaNpRagdollPenetrationDetector::BonePenetration::~BonePenetration() {}
