#include <string.h>
#include <windows.h>
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/action/hclaction.h"
#include "havok/source/cloth/cloth/buffer/hclbuffer.h"
#include "havok/source/cloth/cloth/cloth/hclclothdata.h"
#include "havok/source/cloth/cloth/cloth/hclclothinstance.h"
#include "havok/source/cloth/cloth/collide/hclcollidable.h"
#include "havok/source/cloth/cloth/operator/hcloperator.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothinstance.h"
#include "havok/source/cloth/cloth/state/hclclothstate.h"
#include "havok/source/cloth/cloth/transformset/hcltransformset.h"
#include "havok/source/cloth/cloth/world/hclworld.h"
#include "havok/source/cloth/cloth/world/hclworldlistener.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/thread/criticalsection/hkcriticalsection.h"
#include "havok/source/common/base/thread/jobqueue/hkjobqueue.h"

hkJobQueue::JobPopFuncResult _popClothJob(hkJobQueue &unused1, hkJobQueue::DynamicData *unused2, hkJobQueue::JobQueueEntry &source,
    hkJobQueue::JobQueueEntry &destination) {
    memcpy(&destination, &source, 256);
    return hkJobQueue::POP_QUEUE_ENTRY;
}

hkJobQueue::JobCreationStatus _finishClothJob(hkJobQueue &arJobQueue, hkJobQueue::DynamicData *apDynamicData,
                                              const hkJobQueue::JobQueueEntry &arJobQueueEntry,
                                              hkJobQueue::JobQueueEntryInput &arJobQueueEntryInput) {
    return hkJobQueue::NO_JOB_CREATED;
}

hclWorldListener::~hclWorldListener() {
}

hclWorld::Options::Options() :
    m_onTheFlyNotifications(true) {
}

hclWorld::~hclWorld() {
    for (int i = 0; i < m_clothInstances.getSize(); ++i)
        m_clothInstances[i]->removeReference();
    for (int j = 0; j < m_worldCollidables.getSize(); ++j)
        const_cast<hclCollidable *>(m_worldCollidables[j])->removeReference();
    for (int k = 0; k < m_actions.getSize(); ++k)
        const_cast<hclAction *>(m_actions[k])->removeReference();
}

void hclWorld::_calcBufferStrategy(int factor, bool &overflow, unsigned int &total) const {
    unsigned int maxValue = 0;
    total = maxValue;
    for (int i = 0; i < m_clothInstances.getSize(); ++i) {
        unsigned int maxItem = 0;
        unsigned int sum = 0;
        hclClothInstance *element = m_clothInstances[i];
        const hclClothState *group = element->m_clothData->m_clothStateDatas[element->m_currentState];
        for (int j = 0; j < group->m_operators.getSize(); ++j) {
            const hclOperator *item = element->m_clothData->m_operators[group->m_operators[j]];
            unsigned int uiValue = const_cast<hclOperator *>(item)->_getOperatorTempMemorySize(element);
            if (uiValue > maxItem)
                maxItem = uiValue;
            sum += const_cast<hclOperator *>(item)->_getStepTempMemorySize(this, element);
        }
        sum += maxItem;
        for (int k = 0; k < group->m_usedBuffers.getSize(); ++k) {
            hclBuffer *pHclBuffer = element->m_buffers[group->m_usedBuffers[k].m_bufferIndex];
            if (pHclBuffer)
                sum += pHclBuffer->_getRuntimeBufferSize();
        }
        total += sum;
        if (sum > maxValue)
            maxValue = sum;
    }
    unsigned int limit = maxValue * factor;
    if (total > limit) {
        total = limit;
        overflow = true;
    } else {
        overflow = false;
    }
}

int hclWorld::calcStepBufferSize(int aiValue) const {
    bool bResult;
    unsigned int uiValue;
    _calcBufferStrategy(aiValue, bResult, uiValue);
    return uiValue;
}

void hclWorld::_returnBuffer(void *target) {
    EnterCriticalSection(&m_buffersCriticalSection.m_section);
    __int64 count = m_buffers.getSize();
    int index = 0;
    __int64 i = 0;
    if (count > 0) {
        void * const *entry = m_buffers.begin();
        do {
            if (*entry == target) {
                m_bufferInUse[index] = false;
                break;
            }
            ++i;
            ++index;
            entry = &entry[1];
        } while (i < count);
    }
    LeaveCriticalSection(&m_buffersCriticalSection.m_section);
}

bool hclWorld::_reusingBuffers() const {
    return m_buffers.getSize() > 0;
}

bool clothInstanceTimeIsMore(hclClothInstance *apHclClothInstance, hclClothInstance *apHclClothInstance2) {
    return apHclClothInstance2->m_stateTiming < apHclClothInstance->m_stateTiming;
}

void hclWorld::firePostSimulateCallback(float afValue) {
    for (int i = 0; i < m_worldListeners.getSize(); ++i)
        m_worldListeners[i]->postSimulationCallback(this, afValue);
}

void hclWorld::finishStepMultiThreaded(float afValue) {
    firePostSimulateCallback(afValue);
}

void hclWorld::addClothInstance(hclClothInstance *clothInstance) {
    clothInstance->addReference();
    m_clothInstances.pushBack(clothInstance);
    for (int i = 0; i < clothInstance->m_simClothInstances.getSize(); ++i) {
        hclSimClothInstance *sim = clothInstance->m_simClothInstances[i];
        for (int j = 0; j < sim->m_instanceCollidables.getSize(); ++j) {
            for (int k = 0; k < m_worldListeners.getSize(); ++k)
                m_worldListeners[k]->collidableAddedCallback(sim->m_instanceCollidables[j]);
        }
    }
    for (int l = 0; l < m_worldListeners.getSize(); ++l)
        m_worldListeners[l]->clothAddedCallback(clothInstance);
}

void hclWorld::addWorldListener(hclWorldListener *apHclWorldListener) {
    m_worldListeners.pushBack(apHclWorldListener);
}

void hclWorld::addAction(const hclAction *apHclAction) {
    apHclAction->addReference();
    m_actions.pushBack(apHclAction);
}

void hclWorld::setOnTheFlyNotificationsEnabled(hkBool aBool) {
    m_onTheFlyNotifications = aBool;
}

hkBool hclWorld::getOnTheFlyNotificationsEnabled() const {
    return hkBool(m_onTheFlyNotifications);
}

void hclWorld::triggerPreStepNotifications() const {
    for (int i = 0; i < m_clothInstances.getSize(); ++i) {
        hclClothInstance *pHclClothInstance = m_clothInstances[i];
        const hclClothState *pHclClothState =
            pHclClothInstance->m_clothData->m_clothStateDatas[static_cast<int>(pHclClothInstance->m_currentState)];
        for (int j = 0; j < pHclClothState->m_usedBuffers.getSize(); ++j)
            pHclClothInstance->m_buffers[static_cast<int>(pHclClothState->m_usedBuffers[j].m_bufferIndex)]->notifyBeginAccess(pHclClothState->m_usedBuffers[j].m_bufferUsage);
        for (int k = 0; k < pHclClothState->m_usedTransformSets.getSize(); ++k)
            pHclClothInstance->m_transformSets[static_cast<int>(pHclClothState->m_usedTransformSets[k].m_transformSetIndex)]->notifyBeginAccess(pHclClothState->m_usedTransformSets[k].m_transformSetUsage);
    }
}

void hclWorld::triggerPostStepNotifications() const {
    for (int i = 0; i < m_clothInstances.getSize(); ++i) {
        hclClothInstance *pHclClothInstance = m_clothInstances[i];
        const hclClothState *pHclClothState =
            pHclClothInstance->m_clothData->m_clothStateDatas[static_cast<int>(pHclClothInstance->m_currentState)];
        for (int j = 0; j < pHclClothState->m_usedBuffers.getSize(); ++j)
            pHclClothInstance->m_buffers[static_cast<int>(pHclClothState->m_usedBuffers[j].m_bufferIndex)]->notifyEndAccess();
        for (int k = 0; k < pHclClothState->m_usedTransformSets.getSize(); ++k)
            pHclClothInstance->m_transformSets[static_cast<int>(pHclClothState->m_usedTransformSets[k].m_transformSetIndex)]->notifyEndAccess();
    }
}

void hclWorld::_checkForRaceConditions() const {}

void hclWorld::useLockedCache(bool abValue) {
    m_useLockedCache = abValue;
}

bool hclWorld::_useLockedCache() const {
    return m_useLockedCache;
}
