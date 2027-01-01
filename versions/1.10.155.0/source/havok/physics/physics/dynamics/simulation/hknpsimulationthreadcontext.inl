#pragma once
#include "havok/common/base/container/commandstream/hkcommandstream.h"
#include "havok/physics/physics/dynamics/solver/hknpconstraintsolver.h"
#include "havok/physics/physics/dynamics/world/modifiermanager/hknpmodifiermanager.h"

inline void hknpSimulationThreadContext::finalizeCommandWriters() {
    m_commandWriter->m_writer.finalize();
}

inline void hknpSimulationThreadContext::beginCommands(int currentCellIndex) const {
    m_currentGridEntryRange.setStartPoint(&m_commandWriter->m_writer);
}

inline void hknpSimulationThreadContext::beginCommandsManual() const {
    m_currentGridEntryRange.setStartPoint(&m_commandWriter->m_writer);
}

inline void hknpSimulationThreadContext::execCommand(const hkCommand &command) const {
    m_commandWriter->exec(command);
}

inline hkCommand *hknpSimulationThreadContext::beginCommand(int size) const {
    return static_cast<hkCommand *>(m_commandWriter->allocBuffer(size));
}

// The commands since beginCommands() go to the cell; the next ones begin here.
inline void hknpSimulationThreadContext::endCommands(int currentCellIndex) const {
    m_currentGridEntryRange.setEndPoint(&m_commandWriter->m_writer);
    m_commandGrid->addRange(m_commandWriter->m_writer, currentCellIndex, m_currentGridEntryRange);
    m_currentGridEntryRange.setStartPoint(&m_commandWriter->m_writer);
}

inline void hknpSimulationThreadContext::endCommandsManual(hkBlockStreamBase::LinkedRange *range) const {
    m_currentGridEntryRange.setEndPoint(&m_commandWriter->m_writer);
    *range = m_currentGridEntryRange;
    m_currentGridEntryRange.setStartPoint(&m_commandWriter->m_writer);
}

inline hknpContactConstraintSolver *hknpSimulationThreadContext::getContactSolver() const {
    return static_cast<hknpContactConstraintSolver *>(m_modifierManager->m_constraintSolvers[hknpConstraintSolverType::CONTACT_CONSTRAINT_SOLVER]);
}
