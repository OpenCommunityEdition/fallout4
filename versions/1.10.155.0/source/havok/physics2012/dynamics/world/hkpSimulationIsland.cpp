#include "havok/physics2012/dynamics/constraint/hkpconstraintinstance.h"
#include "havok/physics2012/dynamics/constraint/hkpconstraintowner.h"
#include "havok/physics2012/dynamics/world/hkpsimulationisland.h"
#include "havok/source/physics/constraint/data/hkpconstraintinfo.h"

hkpSimulationIsland::~hkpSimulationIsland() {
}

void hkpSimulationIsland::isValid() {}

void hkpSimulationIsland::addCallbackRequest(hkpConstraintInstance *apConstraintInstance, int aiValue) {
    apConstraintInstance->m_internal->m_callbackRequest |= static_cast<unsigned char>(aiValue);
}

void hkpSimulationIsland::mergeConstraintInfo(hkpSimulationIsland &arSimulationIsland) {
    m_constraintInfo.m_maxSizeOfSchema = m_constraintInfo.m_maxSizeOfSchema > arSimulationIsland.m_constraintInfo.m_maxSizeOfSchema ?
        m_constraintInfo.m_maxSizeOfSchema : arSimulationIsland.m_constraintInfo.m_maxSizeOfSchema;
    m_constraintInfo.m_sizeOfSchemas += arSimulationIsland.m_constraintInfo.m_sizeOfSchemas;
    m_constraintInfo.m_numSolverResults += arSimulationIsland.m_constraintInfo.m_numSolverResults;
    m_constraintInfo.m_numSolverElemTemps += arSimulationIsland.m_constraintInfo.m_numSolverElemTemps;
}

void hkpSimulationIsland::markForWrite() {}
