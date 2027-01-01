#pragma once
#include "havok/source/common/base/container/blockstream/hkblockstream.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambaserange.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/collide/shape/convex/triangle/hknptriangleshape.h"
#include "havok/source/physics/physics/dynamics/world/grid/hknpgrid.h"
#include "havok/source/physics/physics/hknptypes.h"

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
template <class T> class hknpGrid;
namespace hkBlockStreamBase { class LinkedRange; }

class hknpCommandGrid : public hknpGrid<hkBlockStreamBase::LinkedRange> {
public:
    void dispatchCommands(hkPrimaryCommandDispatcher *);
};

class hknpSimulationThreadContext {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpSimulationThreadContext();
    void init(hknpWorld *, hknpCommandGrid *, hkBlockStreamAllocator *, int, bool, bool);
    void appendCommands(hkBlockStream<hkCommand> *);
    void dispatchCommands(hkPrimaryCommandDispatcher *);
    void shutdownThreadContext(hkThreadLocalBlockStreamAllocator *, hkThreadLocalBlockStreamAllocator *);
    void resetCommandStreamAndWriter(hkThreadLocalBlockStreamAllocator *, hkThreadLocalBlockStreamAllocator *);
    void finalizeCommandWriters();
    void beginCommands(int) const;
    void beginCommandsManual() const;
    void execCommand(const hkCommand & command) const;
    void appendCommand(const hkCommand &) const;
    hkCommand * beginCommand(int size) const;
    void endCommand(const hkCommand * command) const;
    void endCommands(int) const;
    void endCommandsManual(hkBlockStreamBase::LinkedRange *) const;
    hknpContactConstraintSolver * getContactSolver() const;
    int getContactSolverType() const;
    hkPadSpu<hknpWorld *> m_world;  // 0x0
    hkPadSpu<const hknpBodyQuality *> m_qualities;  // 0x8
    hkPadSpu<unsigned int> m_numQualities;  // 0x10
    hkPadSpu<const hknpMaterial *> m_materials;  // 0x18
    hkPadSpu<unsigned int> m_numMaterials;  // 0x20
    hkPadSpu<const hknpMotionProperties *> m_motionProperties;  // 0x28
    hkPadSpu<hknpModifierManager *> m_modifierManager;  // 0x30
    hkPadSpu<const hknpShapeTagCodec *> m_shapeTagCodec;  // 0x38
    hknpContactSolverType::Enum m_contactSolverType;  // 0x40
    hknpInplaceTriangleShape m_triangleShapePrototype0;  // 0x50
    hknpInplaceTriangleShape m_triangleShapePrototype1;  // 0x140
    hkPadSpu<hknpTriangleShape *> m_triangleShapePrototypes[2];  // 0x230
    hkPadSpu<hknpDeactivationThreadData *> m_deactivationData;  // 0x240
    hkPadSpu<hknpSolverStepInfo *> m_solverStepInfo;  // 0x248
    hkPadSpu<hknpDeactivationStepInfo *> m_deactivationStepInfo;  // 0x250
    hkPadSpu<hknpGrid<hknpIdxRange> *> m_cellIdxToGlobalSolverId;  // 0x258
    hkPadSpu<hknpSpaceSplitterData *> m_spaceSplitterData;  // 0x260
    hkPadSpu<bool> m_useHeapMemoryForJacobians;  // 0x268
    hkPadSpu<hkThreadLocalBlockStreamAllocator *> m_tempAllocator;  // 0x270
    hkPadSpu<hkThreadLocalBlockStreamAllocator *> m_heapAllocator;  // 0x278
    hkPadSpu<hkThreadLocalBlockStreamAllocator *> m_jacobianAllocator;  // 0x280
    hknpCsContactJacInjector * m_jacInjectors[3];  // 0x288
    hkBlockStream<hkCommand> m_commandBlockStream;  // 0x2a0
    hkPadSpu<hkBlockStreamCommandWriter *> m_commandWriter;  // 0x3a0
    hkPadSpu<hknpCommandGrid *> m_commandGrid;  // 0x3a8
    hkBlockStreamBase::LinkedRange m_currentGridEntryRange;  // 0x3b0
    int m_currentGridEntryDebug;  // 0x3d0
};
