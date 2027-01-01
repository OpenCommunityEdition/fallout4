#include "havok/cloth/cloth/operator/skin/hclskinoperator.local.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"

const void *LinearBlendSkinning::getBones(const hclSkinningParameters &arHclSkinningParameters) {
    return arHclSkinningParameters.m_compositeMatrices;
}

const void *DualQuaternionSkinning::getBones(const hclSkinningParameters &arHclSkinningParameters) {
    return arHclSkinningParameters.m_dualQuaternions;
}

void EmptySkinInputOutput::transformDirection(const hkVector4f &arVector4f, const hkMatrix4f &arMatrix4f, hkVector4f &arVector4f2) {}

void EmptySkinInputOutput::transformDirection(const hkVector4f &arVector4f, const hkQuaternionf &arQuaternionf, hkVector4f &arVector4f2) {}
