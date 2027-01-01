#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/cloth/cloth/action/hclaction.h"
#include "havok/source/cloth/cloth/buffer/hclbuffer.h"
#include "havok/source/cloth/cloth/cloth/hclclothinstance.h"
#include "havok/source/common/base/container/array/hkarray.h"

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
