#include "havok/cloth/cloth/buffer/usage/hclbufferusagetracker.h"
#include "havok/cloth/cloth/operator/objectspaceskin/hclobjectspaceskinoperator.h"
#include "havok/cloth/cloth/operator/objectspaceskin/hclobjectspaceskinpntboperator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/buffer/usage/hclbufferusage.h"
#include "havok/source/cloth/cloth/cloth/hclclothinstance.h"
#include "havok/source/cloth/cloth/operator/hcloperator.h"
#include "havok/source/cloth/cloth/operator/hcloperatortype.h"
#include "havok/source/common/base/container/array/hkarray.h"

hclObjectSpaceSkinPNTBOperator::hclObjectSpaceSkinPNTBOperator() : hclObjectSpaceSkinOperator(HCL_OPERATOR_OBJECTSPACE_SKIN_PNTB) {
    m_name = "Object-Space Skin Operator (PNTB)";
}

hclObjectSpaceSkinPNTBOperator::~hclObjectSpaceSkinPNTBOperator() {}

unsigned int hclObjectSpaceSkinPNTBOperator::spuElfsSupported() const {
    return 1;
}

hkBool hclObjectSpaceSkinPNTBOperator::spuSupported(const hclClothInstance *apHclClothInstance) const {
    return hkBool(true);
}

void hclObjectSpaceSkinPNTBOperator::getBufferUsage(hclBufferUsageTracker &arHclBufferUsageTracker) const {
    m_objectSpaceDeformer.flagVerticesWritten(arHclBufferUsageTracker, m_outputBufferIndex, hclBufferUsage::COMPONENT_POSITION);
    m_objectSpaceDeformer.flagVerticesWritten(arHclBufferUsageTracker, m_outputBufferIndex, hclBufferUsage::COMPONENT_NORMAL);
    m_objectSpaceDeformer.flagVerticesWritten(arHclBufferUsageTracker, m_outputBufferIndex, hclBufferUsage::COMPONENT_TANGENT);
    m_objectSpaceDeformer.flagVerticesWritten(arHclBufferUsageTracker, m_outputBufferIndex, hclBufferUsage::COMPONENT_BITANGENT);
}
