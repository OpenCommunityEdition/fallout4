#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/action/hclaction.h"
#include "havok/source/cloth/cloth/cloth/hclclothinstance.h"
#include "havok/source/cloth/cloth/world/hclworld.h"
#include "havok/source/cloth/cloth/world/hclworldlistener.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/thread/jobqueue/hkjobqueue.h"

hkJobQueue::JobCreationStatus _finishClothJob(hkJobQueue &arJobQueue, hkJobQueue::DynamicData *apDynamicData,
                                              const hkJobQueue::JobQueueEntry &arJobQueueEntry,
                                              hkJobQueue::JobQueueEntryInput &arJobQueueEntryInput) {
    return hkJobQueue::NO_JOB_CREATED;
}

hclWorldListener::~hclWorldListener() {}

int hclWorld::calcStepBufferSize(int aiValue) const {
    bool bResult;
    unsigned int uiValue;
    _calcBufferStrategy(aiValue, bResult, uiValue);
    return uiValue;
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

void hclWorld::_checkForRaceConditions() const {}

void hclWorld::useLockedCache(bool abValue) {
    m_useLockedCache = abValue;
}

bool hclWorld::_useLockedCache() const {
    return m_useLockedCache;
}
