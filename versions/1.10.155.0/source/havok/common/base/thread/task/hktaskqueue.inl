#pragma once

inline hkTask *hkTaskQueue::getTask(const PrioritizedTask &task) const {
    const GraphInfo &info = getGraphInfo(task.m_graphId);
    hkTask *t = info.m_scheduler.getTask(task.getTaskId());
    return t ? t : const_cast<EmptyTask *>(&m_emptyTask);
}

inline const hkTaskQueue::GraphInfo &hkTaskQueue::getGraphInfo(GraphId graphId) const {
    return m_graphInfos[graphId];
}

inline hkTaskQueue::GraphInfo &hkTaskQueue::accessGraphInfo(GraphId graphId) {
    return m_graphInfos[graphId];
}

// Returns whether the queue was closed.
inline bool hkTaskQueue::open() {
    m_queueLock.enter();
    const bool isOpen = m_isQueueOpen;
    const bool wasClosed = !isOpen;
    if (!isOpen) {
        m_isQueueOpen = true;
    }
    m_queueLock.leave();
    return wasClosed;
}

inline void hkTaskQueue::GraphInfo::FreeListArrayOperations::setEmpty(GraphInfo &info, unsigned int next) {
    reinterpret_cast<unsigned int &>(info) = next;
    info.m_isEmpty = true;
}

inline unsigned int hkTaskQueue::GraphInfo::FreeListArrayOperations::getNext(const GraphInfo &info) {
    return reinterpret_cast<const unsigned int &>(info);
}

inline unsigned int hkTaskQueue::GraphInfo::FreeListArrayOperations::isEmpty(const GraphInfo &info) {
    return info.m_isEmpty;
}

inline void hkTaskQueue::GraphInfo::checkThreadOwnership() const {}
