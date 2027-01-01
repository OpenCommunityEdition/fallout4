#pragma once
#include "havok/common/base/container/commandstream/hkcommandstream.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkhandle.h"
#include "havok/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/physics/physics/dynamics/solver/event/hknpsolverevents.h"
#include "havok/physics/physics/dynamics/solver/hknpconstraintsolver.h"

class hkCommand;
class hkOstream;
class hkSimdFloat32;
class hknpCsContactJacGrid;
class hknpSimulationThreadContext;
class hknpSolverData;
class hknpWorld;
struct hknpBodyId;
struct hknpConstraintIdDiscriminant;

class hknpInternalCommand : public hkCommand {
public:
    enum SecondaryType {
        CMD_CELL_INDEX_MODIFIED,
        CMD_ATOM_SOLVER_FORCE_CLIPPED,
        CMD_VALIDATE_TRIGGER_EVENT,
        CMD_MOTION_WELD_TOI,
        CMD_ADD_CONSTRAINT_RANGE,
        CMD_EMPTY,
    };
    hknpInternalCommand(hknpBodyId bodyId, unsigned short subType, int sizeInBytes) : hkCommand(TYPE_PHYSICS_INTERNAL, subType, sizeInBytes) {
        m_bodyId = bodyId;
    }
    hknpBodyId m_bodyId;
};

struct hknpEmptyInternalCommand : public hknpInternalCommand {
    hknpEmptyInternalCommand(hknpBodyId);
    void printCommand(hknpWorld *, hkOstream &) const {}
    void checkIsEmptyCommand() const {}
};

struct hknpCellIndexModifiedCommand : public hknpInternalCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpCellIndexModifiedCommand);
    hknpCellIndexModifiedCommand(hknpBodyId id, unsigned char oldIndex, unsigned char newIndex);
    void printCommand(hknpWorld *, hkOstream &) const;
    unsigned char m_oldCellIndex;
    unsigned char m_newCellIndex;
};

struct hknpAtomSolverForceClippedCommand : public hknpInternalCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpAtomSolverForceClippedCommand);
    hknpAtomSolverForceClippedCommand(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> constraintId, int atomIndex, const hkSimdFloat32 &impulseFactor)
        : hknpInternalCommand(hknpBodyId(0), CMD_ATOM_SOLVER_FORCE_CLIPPED, sizeof(hknpAtomSolverForceClippedCommand)), m_constraintId(constraintId), m_atomIndex(atomIndex) {}
    void printCommand(hknpWorld *, hkOstream &) const;
    float m_impulseFactor;
    hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> m_constraintId;
    int m_atomIndex;
};

struct hknpValidateTriggerEventCommand : public hknpContactSolverEvent {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpValidateTriggerEventCommand);
    hknpValidateTriggerEventCommand(hknpBodyId idA, hknpBodyId idB)
        : hknpContactSolverEvent(static_cast<hknpEventType::Enum>(hknpInternalCommand::CMD_VALIDATE_TRIGGER_EVENT), sizeof(hknpValidateTriggerEventCommand), idA, idB) {
        m_primaryType = TYPE_PHYSICS_INTERNAL;
    }
    void printCommand(hknpWorld *, hkOstream &) const;
};

struct hknpMotionWeldTOICommand : public hknpContactSolverEvent {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpMotionWeldTOICommand);
    hknpMotionWeldTOICommand(hknpBodyId idA, hknpBodyId idB);
    void printCommand(hknpWorld *, hkOstream &) const;
};

struct hknpAddContactConstraintRangeCommand : public hknpInternalCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpAddContactConstraintRangeCommand);
    hknpAddContactConstraintRangeCommand(hknpBodyId bodyId);
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpCsContactJacRange m_range;
    hknpCsContactJacGrid *m_grid;
    int m_linkIndex;
    unsigned int m_sortKey;
};

class hknpInternalCommandProcessor : public hkSecondaryCommandDispatcher {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hknpInternalCommandProcessor);
    hknpInternalCommandProcessor(hknpWorld *apHknpWorld) {
        m_world = apHknpWorld;
        m_simulationThreadContext = 0;
        m_solverData = 0;
    }
    void beginDispatch(hknpSolverData *solverData, hknpSimulationThreadContext *simulationThreadContext) {
        m_solverData = solverData;
        m_simulationThreadContext = simulationThreadContext;
    }
    void endDispatch() {
        m_solverData = 0;
        m_simulationThreadContext = 0;
    }
    virtual void exec(const hkCommand &);
    virtual void print(const hkCommand &, hkOstream &) const;
    hknpWorld *m_world;
    hknpSolverData *m_solverData;
    hknpSimulationThreadContext *m_simulationThreadContext;
};

#include "havok/physics/physics/dynamics/world/commands/hknpinternalcommands.inl"
