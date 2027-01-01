#include "havok/cloth/cloth/operator/skin/hclskinoperator.h"
#include "havok/cloth/cloth/operator/skin/hclskinoperator.local.h"
#include "havok/cloth/cloth/transformset/usage/hcltransformsetusagetracker.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/cloth/hclclothinstance.h"
#include "havok/source/cloth/cloth/transformset/usage/hcltransformsetusage.h"
#include "havok/source/common/base/container/array/hkarray.h"

unsigned int hclSkinOperator::spuElfsSupported() const {
    return 1;
}

hkBool hclSkinOperator::spuSupported(const hclClothInstance *apHclClothInstance) const {
    return hkBool(true);
}

const void *LinearBlendSkinning::getBones(const hclSkinningParameters &arHclSkinningParameters) {
    return arHclSkinningParameters.m_compositeMatrices;
}

void hclSkinOperator::getTransformSetUsage(hclTransformSetUsageTracker &arHclTransformSetUsageTracker) const {
    for (int i = 0; i < m_boneInfluences.getSize(); ++i)
        arHclTransformSetUsageTracker.flagTransformRead(m_transformSetIndex, m_boneInfluences[i].m_boneIndex,
            hclTransformSetUsage::COMPONENT_TRANSFORM);
}

const void *DualQuaternionSkinning::getBones(const hclSkinningParameters &arHclSkinningParameters) {
    return arHclSkinningParameters.m_dualQuaternions;
}

void EmptySkinInputOutput::prefetchNext(void const *__restrict aVoidconst__restrict, unsigned int auiValue) {}

void EmptySkinInputOutput::getCurrentVector(void const *__restrict aVoidconst__restrict, hkVector4f &arVector4f) {}

void EmptySkinInputOutput::next(void const *__restrict &arVoidconst__restrict, unsigned int auiValue) {}

void EmptySkinInputOutput::transformDirection(const hkVector4f &arVector4f, const hkMatrix4f &arMatrix4f, hkVector4f &arVector4f2) {}

void EmptySkinInputOutput::transformDirection(const hkVector4f &arVector4f, const hkQuaternionf &arQuaternionf, hkVector4f &arVector4f2) {}

void EmptySkinInputOutput::storeBlend(void *__restrict aVoid__restrict, const hkVector4f &arVector4f) {}

void EmptySkinInputOutput::next(void *__restrict &arVoid__restrict, unsigned int auiValue) {}
