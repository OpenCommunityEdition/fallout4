#pragma once
#include "havok/physics/physics/dynamics/body/hknpbodymanager.h"
#include "havok/physics/physics/dynamics/motion/hknpmotion.h"

inline void hknpMotionManager::MotionIterator::next() {
    for (++m_index; m_index <= m_motionManager.m_peakMotionIndex; ++m_index) {
        if (m_motionManager.m_motions[m_index].isValid()) {
            return;
        }
    }
    m_index = hknpMotionId::INVALID;
}

inline hknpMotionId hknpMotionManager::MotionIterator::getMotionId() const {
    return hknpMotionId(m_index);
}

inline const hknpMotion &hknpMotionManager::MotionIterator::getMotion() const {
    return m_motionManager.getMotionBuffer()[m_index];
}

inline const hkArray<hknpMotionId, hkContainerHeapAllocator> &hknpMotionManager::getSolverIdToMotionIdForCell(int cellIndex) const {
    return m_activeMotionGrid[cellIndex].m_solverIdToMotionId;
}

inline int hknpMotionManager::getNumCells() const {
    return m_activeMotionGrid.getSize();
}

inline unsigned int hknpMotionManager::getCapacity() const {
    return m_motions.getCapacity();
}

inline bool hknpMotionManager::isFull() const {
    return !m_firstFreeMotionId.isValid();
}

inline hknpMotionId hknpMotionManager::getPeakMotionId() const {
    return hknpMotionId(m_peakMotionIndex);
}

inline unsigned int hknpMotionManager::isMotionValid(hknpMotionId id) const {
    return id.value() <= m_peakMotionIndex && m_motions[id.value()].isValid();
}

inline hknpMotion *hknpMotionManager::accessMotionBuffer() {
    return m_motions.begin();
}

inline const hknpMotion *hknpMotionManager::getMotionBuffer() const {
    return m_motions.begin();
}

inline void hknpMotionManager::updateCellIdx(hknpMotion &motion, hknpMotionId motionId, unsigned char newCellIndex) {
    if (motion.m_cellIndex != newCellIndex) {
        if (motion.isActive()) {
            removeActiveMotion(motion, motionId);
            motion.m_cellIndex = newCellIndex;
            addActiveMotion(motion, motionId);
        } else {
            motion.m_cellIndex = newCellIndex;
        }
        m_bodyManager->updateBodyToCellIndexTable(motion.m_firstAttachedBodyId, newCellIndex);
    }
}

inline void hknpMotionManager::overrideCellIndexInternal(hknpMotion &motion, unsigned char cellIndex) {
    motion.m_cellIndex = cellIndex;
}
