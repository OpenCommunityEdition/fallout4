#pragma once
#include "havok/common/base/container/pointermap/hkmap.inl"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/physics/physics/dynamics/body/hknpbody.h"

inline hknpBodyManager::BodyIterator::BodyIterator(const hknpBodyManager &manager) : m_bodyManager(manager), m_bodyIndex(0) {
    next();
}

inline void hknpBodyManager::BodyIterator::next() {
    const int peakIndex = m_bodyManager.getPeakBodyId().value();
    while (++m_bodyIndex <= peakIndex) {
        if (m_bodyManager.m_bodies[m_bodyIndex].isValid()) {
            return;
        }
    }
    m_bodyIndex = -1;
}

inline hknpBodyId hknpBodyManager::BodyIterator::getBodyId() const {
    return hknpBodyId(m_bodyIndex);
}

inline const hknpBody &hknpBodyManager::BodyIterator::getBody() const {
    return m_bodyManager.m_bodies[m_bodyIndex];
}

inline unsigned int hknpBodyManager::getCapacity() const {
    return m_bodies.getCapacity();
}

inline const hknpBody *hknpBodyManager::getBodyBuffer() const {
    return m_bodies.begin();
}

inline hknpBody *hknpBodyManager::accessBodyBuffer() {
    return m_bodies.begin();
}

inline bool hknpBodyManager::isFull() const {
    return !m_firstFreeBodyId.isValid();
}

inline void hknpBodyManager::destroyBody(hknpBodyId id) {
    m_bodies[id.value()].destroy();
    setScheduledBodyFlags(id, DESTROYED);
    ++m_numMarkedBodies;
}

inline unsigned int hknpBodyManager::getNumActiveBodies() const {
    return m_activeBodyIds.getSize();
}

inline hknpBodyId hknpBodyManager::getPeakBodyId() const {
    return hknpBodyId(m_peakBodyIndex);
}

inline hknpBodyManager::BodyIterator hknpBodyManager::getBodyIterator() const {
    return BodyIterator(*this);
}

inline const hknpBody &hknpBodyManager::getBody(hknpBodyId id) const {
    return m_bodies[id.value()];
}

inline hknpBody &hknpBodyManager::accessBody(hknpBodyId id) {
    return m_bodies[id.value()];
}

// For all bodies that are attached to the same motion.
inline void hknpBodyManager::updateBodyToCellIndexTable(hknpBodyId firstId, unsigned char cellIndex) {
    hknpBodyId bodyId = firstId;
    do {
        hknpBody &body = m_bodies[bodyId.value()];
        if (body.isActive()) {
            m_bodyIdToCellIndexMap[bodyId.value()] = cellIndex;
        }
        body.m_flags.orWith(hknpCollisionFlags::TEMP_BODY_OR_AABB_IS_MODIFIED);
        bodyId = body.m_nextAttachedBodyId;
    } while (bodyId != firstId);
}

inline const char *hknpBodyManager::getBodyName(hknpBodyId id) const {
    if (id.value() < static_cast<unsigned int>(m_bodyNames.getSize())) {
        return m_bodyNames[id.value()].cString();
    }
    return 0;
}

inline unsigned int hknpBodyManager::removeSingleBodyFromPendingAddLists(hknpBodyId id) {
    const unsigned int changeIndex = m_scheduledBodyChangeIndices[id.value()];
    if (changeIndex == hknpBodyId::INVALID) {
        return 0;
    }
    ScheduledBodyChange &change = m_scheduledBodyChanges[changeIndex];
    if (!change.m_scheduledBodyFlags.anyIsSet(ADD_ACTIVE | ADD_INACTIVE)) {
        return 0;
    }
    hkArray<hknpBodyId, hkContainerHeapAllocator> &pendingIds =
        change.m_scheduledBodyFlags.anyIsSet(ADD_ACTIVE) ? m_bodiesToAddAsActive : m_bodiesToAddAsInactive;
    const int index = change.m_pendingAddIndex;
    const int lastIndex = pendingIds.getSize() - 1;
    if (index != lastIndex) {
        const hknpBodyId lastId = pendingIds[lastIndex];
        m_scheduledBodyChanges[m_scheduledBodyChangeIndices[lastId.value()]].m_pendingAddIndex = index;
        pendingIds[index] = lastId;
    }
    pendingIds.popBack();
    change.m_pendingAddIndex = hknpBodyId::INVALID;
    change.m_scheduledBodyFlags.clear(ADD_ACTIVE | ADD_INACTIVE);
    return 1;
}

inline bool hknpBodyManager::isBodyWaitingToBeAdded(hknpBodyId id) const {
    const unsigned int changeIndex = m_scheduledBodyChangeIndices[id.value()];
    if (changeIndex == hknpBodyId::INVALID) {
        return false;
    }
    return m_scheduledBodyChanges[changeIndex].m_pendingAddIndex != hknpBodyId::INVALID;
}

__forceinline void hknpBodyManager::setScheduledBodyFlags(hknpBodyId id, hkFlags<ScheduledBodyFlagsEnum, unsigned short> flags) {
    unsigned int &changeIndex = m_scheduledBodyChangeIndices[id.value()];
    ScheduledBodyChange *change;
    if (changeIndex != hknpBodyId::INVALID) {
        change = &m_scheduledBodyChanges[changeIndex];
    } else {
        changeIndex = m_scheduledBodyChanges.getSize();
        change = &m_scheduledBodyChanges.expandOne();
        change->clear();
        change->m_bodyId = id;
    }
    change->m_scheduledBodyFlags.orWith(flags.get());
}

template <class T>
inline void hknpBodyManager::setProperty(hknpBodyId bodyId, unsigned short key, const T &value) {
    PropertyBuffer *buf = m_propertyMap.getWithDefault(key, 0);
    if (!buf) {
        buf = PropertyBuffer::construct(sizeof(T), getCapacity(), 0);
        m_propertyMap.insert(key, buf);
    } else if (bodyId.value() >= static_cast<unsigned int>(buf->m_occupancy.getSize())) {
        PropertyBuffer *buf2 = PropertyBuffer::construct(sizeof(T), getCapacity(), buf);
        PropertyBuffer::destruct(buf);
        buf = buf2;
        m_propertyMap.insert(key, buf);
    }
    buf->m_occupancy.set(bodyId.value());
    static_cast<T *>(buf->m_properties)[bodyId.value()] = value;
}

template <class T>
inline T *hknpBodyManager::getProperty(hknpBodyId bodyId, unsigned short key) const {
    const PropertyBuffer *buf = m_propertyMap.getWithDefault(key, 0);
    if (buf) {
        const unsigned int index = bodyId.value();
        if (static_cast<unsigned int>(buf->m_occupancy.getSize()) > index && buf->m_occupancy.get(index)) {
            return &static_cast<T *>(buf->m_properties)[index];
        }
    }
    return 0;
}

inline unsigned char hknpBodyManager::getCellIndex(hknpBodyId bodyId) const {
    return m_bodyIdToCellIndexMap[bodyId.value()];
}
