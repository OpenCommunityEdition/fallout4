#include "havok/cloth/setup/types/hclvertexfloatinput.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/cloth/hclclothdata.h"
#include "havok/source/cloth/setup/execution/hclclothsetupexecution.h"
#include "havok/source/cloth/setup/execution/hclusersetupruntimedisplaydata.h"
#include "havok/source/cloth/setup/setupmesh/hclsetupmesh.h"
#include "havok/source/cloth/setup/setupmesh/hclsetupmeshsection.h"
#include "havok/source/common/base/types/hkbasetypes.h"

hclClothData *hclClothSetupExecution::getClothData() const {
    return m_clothData;
}

const hclUserSetupRuntimeDisplayData &hclClothSetupExecution::_getUserSetupRuntimeDisplayData() const {
    return m_userSetupRuntimeDisplayData;
}

bool hclClothSetupExecution::Dependency::operator==(const hclClothSetupExecution::Dependency &arDependency) const {
    return m_target == arDependency.m_target && m_source == arDependency.m_source && m_readOnly == arDependency.m_readOnly;
}

void hclClothSetupExecution::_invalidateExecution() {
    m_executionValid = false;
}

hkBool hclClothSetupExecution::isValid() const {
    return m_executionValid;
}

hkResult hclClothSetupExecution::_validateFloatChannel(const char *apString, const hclVertexFloatInput &arHclVertexFloatInput,
                                                       const hclSetupMeshSection *apHclSetupMeshSection, float afValue, float afValue2,
                                                       bool abValue) {
    return _validateVertexChannel(apString, hclSetupMesh::HCL_VERTEX_CHANNEL_FLOAT, arHclVertexFloatInput, apHclSetupMeshSection, afValue,
        afValue2, abValue);
}

hkResult hclClothSetupExecution::_validateDistanceChannel(const char *apString, const hclVertexFloatInput &arHclVertexFloatInput,
                                                          const hclSetupMeshSection *apHclSetupMeshSection, float afValue, float afValue2,
                                                          bool abValue) {
    return _validateVertexChannel(apString, hclSetupMesh::HCL_VERTEX_CHANNEL_DISTANCE, arHclVertexFloatInput, apHclSetupMeshSection,
        afValue, afValue2, abValue);
}

hkResult hclClothSetupExecution::_validateAngleChannel(const char *apString, const hclVertexFloatInput &arHclVertexFloatInput,
                                                       const hclSetupMeshSection *apHclSetupMeshSection, float afValue, float afValue2,
                                                       bool abValue) {
    return _validateVertexChannel(apString, hclSetupMesh::HCL_VERTEX_CHANNEL_ANGLE, arHclVertexFloatInput, apHclSetupMeshSection, afValue,
        afValue2, abValue);
}

hclClothData::Platform hclClothSetupExecution::_getTargetPlatform() {
    return m_options.m_targetPlatform;
}
