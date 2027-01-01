#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/cloth/cloth/action/hclaction.h"
#include "havok/source/cloth/cloth/buffer/hclbuffer.h"
#include "havok/source/cloth/cloth/cloth/hclclothdata.h"
#include "havok/source/cloth/cloth/cloth/hclclothinstance.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothinstance.h"
#include "havok/source/cloth/cloth/transformset/hcltransformset.h"
#include "havok/source/common/base/container/array/hkarray.h"

hclClothInstance::~hclClothInstance() {
    const_cast<hclClothData *>(m_clothData)->removeReference();
    for (int i = 0; i < m_buffers.getSize(); ++i) {
        if (m_buffers[i])
            m_buffers[i]->removeReference();
    }
    for (int j = 0; j < m_simClothInstances.getSize(); ++j) {
        if (m_simClothInstances[j])
            m_simClothInstances[j]->removeReference();
    }
    for (int k = 0; k < m_actions.getSize(); ++k)
        const_cast<hclAction *>(m_actions[k])->removeReference();
    for (int l = 0; l < m_transformSets.getSize(); ++l) {
        if (m_transformSets[l])
            m_transformSets[l]->removeReference();
    }
}

void hclClothInstance::setBuffer(unsigned int auiValue, hclBuffer *apHclBuffer) {
    apHclBuffer->addReference();
    if (m_buffers[static_cast<int>(auiValue)])
        m_buffers[static_cast<int>(auiValue)]->removeReference();
    m_buffers[static_cast<int>(auiValue)] = apHclBuffer;
    apHclBuffer->m_currentShadowIndex = static_cast<int>(auiValue);
}

void hclClothInstance::addAction(const hclAction *apHclAction) {
    apHclAction->addReference();
    m_actions.pushBack(apHclAction);
}
