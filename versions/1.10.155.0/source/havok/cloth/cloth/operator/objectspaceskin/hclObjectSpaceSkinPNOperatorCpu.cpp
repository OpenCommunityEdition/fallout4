#include "havok/cloth/cloth/buffer/usage/hclbufferusagetracker.h"
#include "havok/cloth/cloth/operator/objectspaceskin/hclobjectspaceskinoperator.h"
#include "havok/cloth/cloth/operator/objectspaceskin/hclobjectspaceskinpnoperator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/buffer/usage/hclbufferusage.h"
#include "havok/source/cloth/cloth/cloth/hclclothinstance.h"
#include "havok/source/cloth/cloth/operator/hcloperator.h"
#include "havok/source/cloth/cloth/operator/hcloperatortype.h"
#include "havok/source/common/base/container/array/hkarray.h"

hclObjectSpaceSkinPNOperator::hclObjectSpaceSkinPNOperator() : hclObjectSpaceSkinOperator(HCL_OPERATOR_OBJECTSPACE_SKIN_PN) {
    m_name = "Object-Space Skin Operator (PN)";
}

hclObjectSpaceSkinPNOperator::~hclObjectSpaceSkinPNOperator() {}

unsigned int hclObjectSpaceSkinPNOperator::spuElfsSupported() const {
    return 1;
}

hkBool hclObjectSpaceSkinPNOperator::spuSupported(const hclClothInstance *apHclClothInstance) const {
    return hkBool(true);
}

void hclObjectSpaceSkinPNOperator::getBufferUsage(hclBufferUsageTracker &arHclBufferUsageTracker) const {
    m_objectSpaceDeformer.flagVerticesWritten(arHclBufferUsageTracker, m_outputBufferIndex, hclBufferUsage::COMPONENT_POSITION);
    m_objectSpaceDeformer.flagVerticesWritten(arHclBufferUsageTracker, m_outputBufferIndex, hclBufferUsage::COMPONENT_NORMAL);
}
