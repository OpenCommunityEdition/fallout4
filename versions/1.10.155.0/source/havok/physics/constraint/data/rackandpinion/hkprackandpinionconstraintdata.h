#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/physics/constraint/data/hkpconstraintdata.h"
#include "havok/physics/constraintsolver/solve/hkpsolverresults.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkTransformf;
class hkVector4f;
struct hkInternalClassMember;
struct hkpConstraintAtom;
struct hkpConstraintRuntime;

class hkpRackAndPinionConstraintData : public hkpConstraintData {
public:
    enum Type {
        TYPE_RACK_AND_PINION,
        TYPE_SCREW,
    };
    struct Runtime {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Runtime);
        hkpSolverResults m_solverResults[1];
        float m_initialAngleOffset;
        float m_prevAngle;
        int m_revolutionCounter;
    };
    struct Atoms {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Atoms);
        static const hkClass &staticClass();
        Atoms(hkFinishLoadedObjectFlag flag) : m_transforms(flag), m_rackAndPinion(flag) {}
        Atoms();
        const hkpConstraintAtom *getAtoms() const { return &m_transforms; }
        int getSizeOfAllAtoms() const { return 160; }
        static const hkInternalClassMember Members[];
        hkpSetLocalTransformsConstraintAtom m_transforms;
        hkpRackAndPinionConstraintAtom m_rackAndPinion;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkpRackAndPinionConstraintData);
    static const hkClass &staticClass();
    hkpRackAndPinionConstraintData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag), m_atoms(flag) {}
    hkpRackAndPinionConstraintData();
    void setInWorldSpace(const hkTransformf &, const hkTransformf &, const hkVector4f &, const hkVector4f &, const hkVector4f &, float, Type);
    void setInBodySpace(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, float, Type);
    Runtime *getRuntime(hkpConstraintRuntime *);
    virtual int getType() const;
    virtual hkBool isValid() const;
    virtual void getConstraintInfo(hkpConstraintData::ConstraintInfo &) const;
    virtual void getRuntimeInfo(hkBool, hkpConstraintData::RuntimeInfo &) const;
    static const hkInternalClassMember Members[];
    Atoms m_atoms;
};
