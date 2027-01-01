#pragma once
#include "havok/common/base/container/blockstream/hkblockstream.h"
#include "havok/common/base/container/blockstream/hkblockstreambaserange.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/thread/task/hktask.h"

class hkCommand;
class hkStringBuf;
class hknpCommandGrid;
class hknpNarrowPhaseTask;
class hknpSimulationContext;
struct hknpBodyIdPair;
namespace hknpConstraintAtomSolverSetup { struct ConstraintGroups; struct ConstraintStates; }

class hknpPrepare2ndRoundNarrowPhaseTask : public hkTask {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hknpPrepare2ndRoundNarrowPhaseTask);
    hknpPrepare2ndRoundNarrowPhaseTask(hknpSimulationContext &, hkBlockStream<hknpBodyIdPair> &, hknpConstraintAtomSolverSetup::ConstraintStates *, hknpConstraintAtomSolverSetup::ConstraintGroups *);
    void setOutputTasks(hknpNarrowPhaseTask *, hknpNarrowPhaseTask *);
    void addCommands(hknpCommandGrid *, hkBlockStream<hkCommand>::Writer &) const;
    virtual void process();
    virtual void getName(hkStringBuf &, hkStringBuf *) const;
    hknpSimulationContext &m_simulationContext;
    hkBlockStream<hknpBodyIdPair> &m_newBodyPairsStream;
    hknpConstraintAtomSolverSetup::ConstraintStates *m_constraintStates;
    hknpNarrowPhaseTask *m_2ndRoundNarrowPhaseTask;
    hkBlockStreamBase::LinkedRange m_commandRange;
    hknpConstraintAtomSolverSetup::ConstraintGroups *m_reactivatedConstraintGroups;
    bool m_runningInParallelWithFirstRound;
};
