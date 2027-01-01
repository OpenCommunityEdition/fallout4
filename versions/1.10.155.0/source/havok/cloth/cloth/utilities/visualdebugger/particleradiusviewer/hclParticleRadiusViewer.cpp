#include "havok/common/visualize/hkprocessfactory.h"
#include "havok/source/cloth/cloth/utilities/visualdebugger/particleradiusviewer/hclparticleradiusviewer.h"
#include "havok/source/cloth/cloth/world/hclworld.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/object/hksingleton.h"

void hclParticleRadiusViewer::registerViewer() {
    m_tag = hkSingleton<hkProcessFactory>::s_instance->registerProcess("Cloth Sim - Particle Radius", create);
}

void hclParticleRadiusViewer::worldAddedCallback(hclWorld *apHclWorld) {
    if (apHclWorld) {
        for (int i = 0; i < apHclWorld->m_clothInstances.getSize(); ++i)
            clothAddedCallback(apHclWorld->m_clothInstances[i]);
        if (!apHclWorld->containsWorldListener(this))
            apHclWorld->addWorldListener(this);
    }
}

void hclParticleRadiusViewer::worldRemovedCallback(hclWorld *apHclWorld) {
    if (apHclWorld) {
        for (int i = 0; i < apHclWorld->m_clothInstances.getSize(); ++i)
            clothRemovedCallback(apHclWorld->m_clothInstances[i]);
        if (apHclWorld->containsWorldListener(this))
            apHclWorld->removeWorldListener(this);
    }
}
