#include "havok/common/visualize/hkprocessfactory.h"
#include "havok/source/cloth/cloth/utilities/visualdebugger/simclothviewer/hclsimclothviewer.h"
#include "havok/source/cloth/cloth/world/hclworld.h"
#include "havok/source/common/base/object/hksingleton.h"

void hclSimParticlePositionViewer::registerViewer() {
    m_tag = hkSingleton<hkProcessFactory>::s_instance->registerProcess("Cloth Sim - Positions", create);
}

void hclSimNormalsViewer::registerViewer() {
    m_tag = hkSingleton<hkProcessFactory>::s_instance->registerProcess("Cloth Sim - Normals", create);
}

void hclSimStandardLinksViewer::registerViewer() {
    m_tag = hkSingleton<hkProcessFactory>::s_instance->registerProcess("Cloth Sim - Standard/Compressible Links", create);
}

void hclSimStretchLinksViewer::registerViewer() {
    m_tag = hkSingleton<hkProcessFactory>::s_instance->registerProcess("Cloth Sim - Stretch Links", create);
}

void hclSimBendLinksViewer::registerViewer() {
    m_tag = hkSingleton<hkProcessFactory>::s_instance->registerProcess("Cloth Sim - Bend Links", create);
}

void hclSimBendStiffnessViewer::registerViewer() {
    m_tag = hkSingleton<hkProcessFactory>::s_instance->registerProcess("Cloth Sim - Bend Stiffness", create);
}

void hclSimVolumeTransformsViewer::registerViewer() {
    m_tag = hkSingleton<hkProcessFactory>::s_instance->registerProcess("Cloth Sim - Volume Transforms", create);
}

void hclSimClothViewerBase::worldAddedCallback(hclWorld *apHclWorld) {
    if (apHclWorld && !apHclWorld->containsWorldListener(this))
        apHclWorld->addWorldListener(this);
}

void hclSimClothViewerBase::worldRemovedCallback(hclWorld *apHclWorld) {
    if (apHclWorld && apHclWorld->containsWorldListener(this))
        apHclWorld->removeWorldListener(this);
}
