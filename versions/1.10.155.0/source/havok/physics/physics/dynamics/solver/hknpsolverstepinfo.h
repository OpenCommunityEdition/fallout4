#pragma once
#include "havok/source/common/base/types/hkbasetypes.h"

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

class hknpSolverStepInfo {
public:
    enum DmaChannels {
        DMA_ID_SPLITTER = 4,
        DMA_ID_MOTION_IDS,
        DMA_ID_SOLVER_STATE,
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkPadSpu<hkBlockStreamAllocator *> m_tempAllocator;  // 0x0
    hkPadSpu<hkBlockStreamAllocator *> m_heapAllocator;  // 0x8
    hknpSimulationContext * m_simulationContext;  // 0x10
    hknpSolverData * m_solverData;  // 0x18
    hkPadSpu<hkBool> m_updateBodiesOnLastSubIntegrationStep;  // 0x20
    hkPadSpu<const hknpSolverInfo *> m_solverInfo;  // 0x28
    hkPadSpu<const hknpSpaceSplitter *> m_spaceSplitter;  // 0x30
    hkPadSpu<const hkIntSpaceUtil *> m_intSpaceUtil;  // 0x38
    hkPadSpu<hknpIdxRange *> m_motionGridEntriesStart;  // 0x40
    hkPadSpu<hknpBody *> m_bodies;  // 0x48
    hkPadSpu<hknpMotion *> m_motions;  // 0x50
    hkPadSpu<const hknpBodyQuality *> m_qualities;  // 0x58
    hkPadSpu<hknpSolverVelocity *> m_solverVelocities;  // 0x60
    hkPadSpu<const hknpConstraint *> m_constraints;  // 0x68
    hkPadSpu<hknpCsAbstractJacGrid *> m_jacGrids[3];  // 0x70
    hkPadSpu<hknpSolverSumVelocity *> m_solverSumVelocities;  // 0x88
    hkPadSpu<hknpDeactivationState *> m_deactivationStates;  // 0x90
    hkPadSpu<const hknpMotionProperties *> m_motionProperties;  // 0x98
    hkPadSpu<unsigned int> m_numMotionProperties;  // 0xa0
    hkPadSpu<const hknpBodyId *> m_dynamicBodyIds;  // 0xa8
    hkPadSpu<unsigned int> m_numDynamicBodyIds;  // 0xb0
    hkPadSpu<unsigned int *> m_numBodyChunksUpdated;  // 0xb8
    unsigned int m_numBodyChunksUpdatedVar;  // 0xc0
};
