#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkBlockStreamAllocator;
class hkBool;
class hkIntSpaceUtil;
class hknpBody;
class hknpBodyQuality;
class hknpConstraint;
class hknpCsAbstractJacGrid;
class hknpMotion;
class hknpMotionProperties;
class hknpSimulationContext;
class hknpSolverData;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
class hknpSpaceSplitter;
struct hknpBodyId;
struct hknpDeactivationState;
struct hknpIdxRange;
struct hknpSolverInfo;

class __declspec(align(16)) hknpSolverStepInfo {
public:
    enum DmaChannels {
        DMA_ID_SPLITTER = 4,
        DMA_ID_MOTION_IDS,
        DMA_ID_SOLVER_STATE,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpSolverStepInfo);
    hkPadSpu<hkBlockStreamAllocator *> m_tempAllocator;
    hkPadSpu<hkBlockStreamAllocator *> m_heapAllocator;
    hknpSimulationContext *m_simulationContext;
    hknpSolverData *m_solverData;
    hkPadSpu<hkBool> m_updateBodiesOnLastSubIntegrationStep;
    hkPadSpu<const hknpSolverInfo *> m_solverInfo;
    hkPadSpu<const hknpSpaceSplitter *> m_spaceSplitter;
    hkPadSpu<const hkIntSpaceUtil *> m_intSpaceUtil;
    hkPadSpu<hknpIdxRange *> m_motionGridEntriesStart;
    hkPadSpu<hknpBody *> m_bodies;
    hkPadSpu<hknpMotion *> m_motions;
    hkPadSpu<const hknpBodyQuality *> m_qualities;
    hkPadSpu<hknpSolverVelocity *> m_solverVelocities;
    hkPadSpu<const hknpConstraint *> m_constraints;
    hkPadSpu<hknpCsAbstractJacGrid *> m_jacGrids[3];
    hkPadSpu<hknpSolverSumVelocity *> m_solverSumVelocities;
    hkPadSpu<hknpDeactivationState *> m_deactivationStates;
    hkPadSpu<const hknpMotionProperties *> m_motionProperties;
    hkPadSpu<unsigned int> m_numMotionProperties;
    hkPadSpu<const hknpBodyId *> m_dynamicBodyIds;
    hkPadSpu<unsigned int> m_numDynamicBodyIds;
    hkPadSpu<unsigned int *> m_numBodyChunksUpdated;
    unsigned int m_numBodyChunksUpdatedVar;
};
