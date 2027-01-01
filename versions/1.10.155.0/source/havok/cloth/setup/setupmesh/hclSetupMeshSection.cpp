#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/source/cloth/setup/setupmesh/hclsetupmesh.h"
#include "havok/source/cloth/setup/setupmesh/hclsetupmeshsection.h"

hclSetupMeshSection::~hclSetupMeshSection() {
}

const char *hclSetupMeshSection::getSectionName() const {
    return getMeshInterface()->getMeshName();
}

void hclSetupMeshSection::getWorldFromMeshTransform(hkMatrix4f &arMatrix4f) const {
    getMeshInterface()->getWorldFromMeshTransform(arMatrix4f);
}

unsigned int hclSetupMeshSection::getNumberOfBoneInfluences(unsigned int auiValue) const {
    return 0;
}

void hclSetupMeshSection::getBoneInfluence(unsigned int auiValue, unsigned int auiValue2, unsigned int &arValue, float &arValue2) const {
    arValue = 0xFFFFFFFF;
    arValue2 = 0.0f;
}
