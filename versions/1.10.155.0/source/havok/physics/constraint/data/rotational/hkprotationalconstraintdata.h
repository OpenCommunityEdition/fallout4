#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/physics/constraint/data/hkpconstraintdata.h"
#include "havok/physics/constraintsolver/solve/hkpsolverresults.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkQuaternionf;
struct hkInternalClassMember;
struct hkpConstraintAtom;
struct hkpConstraintRuntime;

class hkpRotationalConstraintData : public hkpConstraintData {
public:
    struct Runtime {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Runtime);
        hkpSolverResults m_solverResults[3];
    };
    struct Atoms {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Atoms);
        static const hkClass &staticClass();
        Atoms(hkFinishLoadedObjectFlag flag) : m_rotations(flag), m_ang(flag) {}
        Atoms();
        const hkpConstraintAtom *getAtoms() const { return &m_rotations; }
        int getSizeOfAllAtoms() const { return 128; }
        static const hkInternalClassMember Members[];
        hkpSetLocalRotationsConstraintAtom m_rotations;
        hkpAngConstraintAtom m_ang;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkpRotationalConstraintData);
    static const hkClass &staticClass();
    hkpRotationalConstraintData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag), m_atoms(flag) {}
    hkpRotationalConstraintData();
    void setInBodySpace(const hkQuaternionf &);
    void setInWorldSpace(const hkQuaternionf &, const hkQuaternionf &);
    const Runtime *getRuntime(hkpConstraintRuntime *);
    virtual int getType() const;
    virtual hkBool isValid() const;
    virtual void getConstraintInfo(hkpConstraintData::ConstraintInfo &) const;
    virtual void getRuntimeInfo(hkBool, hkpConstraintData::RuntimeInfo &) const;
    static const hkInternalClassMember Members[];
    Atoms m_atoms;
};
