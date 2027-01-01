#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/cloth/cloth/buffer/hclbuffer.h"
#include "havok/source/cloth/cloth/cloth/hclclothinstance.h"
#include "havok/source/cloth/cloth/utilities/instantiation/hclinstantiationutil.h"

void hclInstantiationUtil::addDisplayBuffer(unsigned int auiValue, hclBuffer *apHclBuffer) {
    m_input->m_clothInstance->setBuffer(auiValue, apHclBuffer);
    apHclBuffer->removeReference();
}

void hclInstantiationUtil::addStaticBuffer(unsigned int auiValue, hclBuffer *apHclBuffer) {
    m_input->m_clothInstance->setBuffer(auiValue, apHclBuffer);
    apHclBuffer->removeReference();
}

void hclInstantiationUtil::addScratchBuffer(unsigned int auiValue, hclBuffer *apHclBuffer) {
    m_input->m_clothInstance->setBuffer(auiValue, apHclBuffer);
    apHclBuffer->removeReference();
}

void hclInstantiationUtil::addCurrentPositionsBuffer(unsigned int bufferIndex, hclBuffer *positionsBuffer) {
    hclClothInstance *instance = m_input->m_clothInstance;
    positionsBuffer->m_worldFromMesh.setIdentity();
    positionsBuffer->m_meshFromWorld.setIdentity();
    instance->setBuffer(bufferIndex, positionsBuffer);
    positionsBuffer->removeReference();
}

void hclInstantiationUtil::addPreviousPositionsBuffer(unsigned int bufferIndex, hclBuffer *positionsBuffer) {
    hclClothInstance *clothInstance = m_input->m_clothInstance;
    positionsBuffer->m_worldFromMesh.setIdentity();
    positionsBuffer->m_meshFromWorld.setIdentity();
    clothInstance->setBuffer(bufferIndex, positionsBuffer);
    positionsBuffer->removeReference();
}

void hclInstantiationUtil::addShadowBuffer(unsigned int auiValue, hclBuffer *apHclBuffer) {
    m_input->m_clothInstance->setBuffer(auiValue, apHclBuffer);
    apHclBuffer->removeReference();
}

void hclInstantiationUtil::addStaticShadowBuffer(unsigned int auiValue, hclBuffer *apHclBuffer) {
    m_input->m_clothInstance->setBuffer(auiValue, apHclBuffer);
    apHclBuffer->removeReference();
}
