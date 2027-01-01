#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/cloth/animationbridge/setup/transformset/hclskeletontransformsetsetupobject.h"
#include "havok/source/cloth/cloth/transformset/hcltransformsetdefinition.h"
#include "havok/source/cloth/setup/execution/hclclothsetupexecution.h"
#include "havok/source/common/base/container/array/hkarray.h"

unsigned int hclSkeletonTransformSetSetupObject::getNumberOfTransforms() const {
    return m_skeleton->m_bones.getSize();
}

int hclSkeletonTransformSetSetupObject::getTransformParentIndex(unsigned int auiValue) const {
    return m_skeleton->m_parentIndices[static_cast<short>(static_cast<unsigned short>(auiValue))];
}

hclTransformSetDefinition *hclSkeletonTransformSetSetupObject::_createTransformSetDefinition(const hclClothSetupExecution &arHclClothSetupExecution) const {
    hclTransformSetDefinition *pHclTransformSetDefinition = new hclTransformSetDefinition;
    pHclTransformSetDefinition->m_name = m_name;
    pHclTransformSetDefinition->m_type = 1;
    pHclTransformSetDefinition->m_numTransforms = m_skeleton->m_bones.getSize();
    return pHclTransformSetDefinition;
}
