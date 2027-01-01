#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/visualize/hkprocessfactory.h"
#include "havok/source/cloth/cloth/action/hclaction.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothinstance.h"
#include "havok/source/cloth/cloth/utilities/visualdebugger/clothpickingaction/hclclothpickingaction.h"
#include "havok/source/cloth/cloth/utilities/visualdebugger/geometryviewer/hclgeometryviewer.h"
#include "havok/source/cloth/cloth/world/hclworld.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/object/hksingleton.h"

extern unsigned char _cmds[3];

void hclGeometryViewer::registerViewer() {
    m_tag = hkSingleton<hkProcessFactory>::s_instance->registerProcess("Cloth Geometry", create);
}

void hclGeometryViewer::worldAddedCallback(hclWorld *apHclWorld) {
    apHclWorld->addWorldListener(this);
    for (int i = 0; i < apHclWorld->m_clothInstances.getSize(); ++i)
        clothAddedCallback(apHclWorld->m_clothInstances[i]);
}

void hclGeometryViewer::worldRemovedCallback(hclWorld *apHclWorld) {
    apHclWorld->removeWorldListener(this);
    for (int i = 0; i < apHclWorld->m_clothInstances.getSize(); ++i)
        clothRemovedCallback(apHclWorld->m_clothInstances[i]);
}

void hclGeometryViewer::getConsumableCommands(unsigned char *&arValue, int &arValue2) {
    arValue = &_cmds[0];
    arValue2 = 3;
}

void hclGeometryViewer::dragObject(const hkVector4f &arVector4f) {
    if (m_action)
        m_action->dragTo(arVector4f);
}

void hclGeometryViewer::releaseObject() {
    if (m_pickedCloth) {
        m_pickedCloth->removeAction(m_action);
        m_pickedCloth = 0;
        m_action->removeReference();
        m_action = 0;
    }
}
