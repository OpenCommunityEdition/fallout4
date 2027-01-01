#pragma once
#include "havok/common/base/container/blockstream/hkblockstream.h"
#include "havok/common/base/container/blockstream/hkblockstreambaserange.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/collide/shape/convex/triangle/hknptriangleshape.h"
#include "havok/physics/physics/dynamics/world/grid/hknpgrid.h"
#include "havok/physics/physics/hknptypes.h"

class hkBlockStreamAllocator;
class hkBlockStreamCommandWriter;
class hkCommand;
class hkPrimaryCommandDispatcher;
class hkThreadLocalBlockStreamAllocator;
class hknpBodyQuality;
class hknpCommandGrid;
class hknpContactConstraintSolver;
class hknpDeactivationStepInfo;
class hknpMaterial;
class hknpModifierManager;
class hknpMotionProperties;
class hknpShapeTagCodec;
class hknpSolverStepInfo;
class hknpTriangleShape;
class hknpWorld;
struct hknpCsContactJacInjector;
struct hknpDeactivationThreadData;
struct hknpIdxRange;
struct hknpSpaceSplitterData;
template <class TYPE> class hknpGrid;
namespace hkBlockStreamBase { class LinkedRange; }

class hknpCommandGrid : public hknpGrid<hkBlockStreamBase::LinkedRange> {
public:
    void dispatchCommands(hkPrimaryCommandDispatcher *);
};

class hknpSimulationThreadContext {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpSimulationThreadContext);
    hknpSimulationThreadContext();
    void init(hknpWorld *, hknpCommandGrid *, hkBlockStreamAllocator *, int, bool, bool);
    void appendCommands(hkBlockStream<hkCommand> *);
    void dispatchCommands(hkPrimaryCommandDispatcher *);
    void shutdownThreadContext(hkThreadLocalBlockStreamAllocator *, hkThreadLocalBlockStreamAllocator *);
    void resetCommandStreamAndWriter(hkThreadLocalBlockStreamAllocator *, hkThreadLocalBlockStreamAllocator *);
    void finalizeCommandWriters();
    void beginCommands(int currentCellIndex) const;
    void beginCommandsManual() const;
    void execCommand(const hkCommand &command) const;
    void appendCommand(const hkCommand &) const;
    hkCommand *beginCommand(int size) const;
    void endCommand(const hkCommand *command) const {}
    void endCommands(int currentCellIndex) const;
    void endCommandsManual(hkBlockStreamBase::LinkedRange *range) const;
    hknpContactConstraintSolver *getContactSolver() const;
    int getContactSolverType() const { return m_contactSolverType; }
    hkPadSpu<hknpWorld *> m_world;
    hkPadSpu<const hknpBodyQuality *> m_qualities;
    hkPadSpu<unsigned int> m_numQualities;
    hkPadSpu<const hknpMaterial *> m_materials;
    hkPadSpu<unsigned int> m_numMaterials;
    hkPadSpu<const hknpMotionProperties *> m_motionProperties;
    hkPadSpu<hknpModifierManager *> m_modifierManager;
    hkPadSpu<const hknpShapeTagCodec *> m_shapeTagCodec;
    hknpContactSolverType::Enum m_contactSolverType;
    hknpInplaceTriangleShape m_triangleShapePrototype0;
    hknpInplaceTriangleShape m_triangleShapePrototype1;
    hkPadSpu<hknpTriangleShape *> m_triangleShapePrototypes[2];
    hkPadSpu<hknpDeactivationThreadData *> m_deactivationData;
    hkPadSpu<hknpSolverStepInfo *> m_solverStepInfo;
    hkPadSpu<hknpDeactivationStepInfo *> m_deactivationStepInfo;
    hkPadSpu<hknpGrid<hknpIdxRange> *> m_cellIdxToGlobalSolverId;
    hkPadSpu<hknpSpaceSplitterData *> m_spaceSplitterData;
    hkPadSpu<bool> m_useHeapMemoryForJacobians;
    hkPadSpu<hkThreadLocalBlockStreamAllocator *> m_tempAllocator;
    hkPadSpu<hkThreadLocalBlockStreamAllocator *> m_heapAllocator;
    hkPadSpu<hkThreadLocalBlockStreamAllocator *> m_jacobianAllocator;
    hknpCsContactJacInjector *m_jacInjectors[3];
    hkBlockStream<hkCommand> m_commandBlockStream;
    hkPadSpu<hkBlockStreamCommandWriter *> m_commandWriter;
    hkPadSpu<hknpCommandGrid *> m_commandGrid;
    mutable hkBlockStreamBase::LinkedRange m_currentGridEntryRange;
    int m_currentGridEntryDebug;
};

#include "havok/physics/physics/dynamics/simulation/hknpsimulationthreadcontext.inl"
