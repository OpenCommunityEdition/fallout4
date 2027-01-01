#pragma once
#include "havok/source/common/base/container/blockstream/hkblockstream.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambaserange.h"
#include "havok/source/common/base/thread/task/hktask.h"

class hkCommand;
class hkStringBuf;
class hknpCommandGrid;
class hknpNarrowPhaseTask;
class hknpSimulationContext;
struct hknpBodyIdPair;
namespace hknpConstraintAtomSolverSetup { struct ConstraintGroups; struct ConstraintStates; }

class hknpPrepare2ndRoundNarrowPhaseTask : public hkTask {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpPrepare2ndRoundNarrowPhaseTask(hknpSimulationContext &, hkBlockStream<hknpBodyIdPair> &, hknpConstraintAtomSolverSetup::ConstraintStates *, hknpConstraintAtomSolverSetup::ConstraintGroups *);
    void setOutputTasks(hknpNarrowPhaseTask *, hknpNarrowPhaseTask *);
    void addCommands(hknpCommandGrid *, hkBlockStream<hkCommand>::Writer &) const;
    virtual void process();
    virtual void getName(hkStringBuf &, hkStringBuf *) const;
    hknpSimulationContext & m_simulationContext;  // 0x10
    hkBlockStream<hknpBodyIdPair> & m_newBodyPairsStream;  // 0x18
    hknpConstraintAtomSolverSetup::ConstraintStates * m_constraintStates;  // 0x20
    hknpNarrowPhaseTask * m_2ndRoundNarrowPhaseTask;  // 0x28
    hkBlockStreamBase::LinkedRange m_commandRange;  // 0x30
    hknpConstraintAtomSolverSetup::ConstraintGroups * m_reactivatedConstraintGroups;  // 0x50
    bool m_runningInParallelWithFirstRound;  // 0x58
};
