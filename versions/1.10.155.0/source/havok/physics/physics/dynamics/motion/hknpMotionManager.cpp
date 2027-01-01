#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotion.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionid.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionmanager.h"

hknpMotionManager::MotionIterator::MotionIterator(const hknpMotionManager &arHknpMotionManager) : m_motionManager(arHknpMotionManager),
                                                  m_index(1) {
    if (arHknpMotionManager.m_peakMotionIndex >= 1) {
        do {
            if (arHknpMotionManager.m_motions[static_cast<int>(m_index)].m_spaceSplitterWeight != 0)
                return;
            m_index = static_cast<int>(m_index) + 1;
        } while (m_index <= arHknpMotionManager.m_peakMotionIndex);
    }
    m_index = 0x7FFFFFFF;
}

int hknpMotionManager::calcNumActiveMotions() const {
    int numActiveMotions = 0;
    for (int cellIndex = 0; cellIndex < m_activeMotionGrid.getSize(); ++cellIndex)
        numActiveMotions += m_activeMotionGrid[cellIndex].m_solverIdToMotionId.getSize() - 1;
    return numActiveMotions;
}

void hknpMotionManager::checkConsistency() const {}
