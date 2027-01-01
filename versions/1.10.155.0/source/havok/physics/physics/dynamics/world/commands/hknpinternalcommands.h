#pragma once
#include "havok/source/common/base/container/commandstream/hkcommandstream.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/solver/event/hknpsolverevents.h"
#include "havok/source/physics/physics/dynamics/solver/hknpconstraintsolver.h"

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
    hknpInternalCommand(hknpBodyId bodyId, unsigned short subType, int sizeInBytes);
    hknpBodyId m_bodyId;  // 0x8
};

struct hknpEmptyInternalCommand : public hknpInternalCommand {
    hknpEmptyInternalCommand(hknpBodyId);
    void printCommand(hknpWorld *, hkOstream &) const;
    void checkIsEmptyCommand() const;
};

struct hknpCellIndexModifiedCommand : public hknpInternalCommand {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpCellIndexModifiedCommand(hknpBodyId id, unsigned char oldIndex, unsigned char newIndex);
    void printCommand(hknpWorld *, hkOstream &) const;
    unsigned char m_oldCellIndex;  // 0xc
    unsigned char m_newCellIndex;  // 0xd
};

struct hknpAtomSolverForceClippedCommand : public hknpInternalCommand {
    static void * operator new(unsigned __int64 n, void * p);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpAtomSolverForceClippedCommand(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> constraintId, int atomIndex, const hkSimdFloat32 & impulseFactor);
    void printCommand(hknpWorld *, hkOstream &) const;
    float m_impulseFactor;  // 0xc
    hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> m_constraintId;  // 0x10
    int m_atomIndex;  // 0x14
};

struct hknpValidateTriggerEventCommand : public hknpContactSolverEvent {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpValidateTriggerEventCommand(hknpBodyId, hknpBodyId);
    void printCommand(hknpWorld *, hkOstream &) const;
};

struct hknpMotionWeldTOICommand : public hknpContactSolverEvent {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpMotionWeldTOICommand(hknpBodyId idA, hknpBodyId idB);
    void printCommand(hknpWorld *, hkOstream &) const;
};

struct hknpAddContactConstraintRangeCommand : public hknpInternalCommand {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpAddContactConstraintRangeCommand(hknpBodyId);
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpCsContactJacRange m_range;  // 0x10
    hknpCsContactJacGrid * m_grid;  // 0x60
    int m_linkIndex;  // 0x68
    unsigned int m_sortKey;  // 0x6c
};

class hknpInternalCommandProcessor : public hkSecondaryCommandDispatcher {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpInternalCommandProcessor(hknpWorld *);
    void beginDispatch(hknpSolverData *, hknpSimulationThreadContext *);
    void endDispatch();
    virtual void exec(const hkCommand &);
    virtual void print(const hkCommand &, hkOstream &) const;
    hknpWorld * m_world;  // 0x10
    hknpSolverData * m_solverData;  // 0x18
    hknpSimulationThreadContext * m_simulationThreadContext;  // 0x20
};
