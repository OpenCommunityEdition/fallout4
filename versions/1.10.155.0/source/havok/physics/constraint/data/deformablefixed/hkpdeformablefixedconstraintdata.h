#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/physics/constraint/data/hkpconstraintdata.h"
#include "havok/physics/constraintsolver/solve/hkpsolverresults.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkQuaternionf;
class hkTransformf;
class hkVector4f;
struct hkInternalClassMember;
struct hkpConstraintAtom;
struct hkpConstraintRuntime;
template <class T> class hkSymmetricMatrix3Impl;

class hkpDeformableFixedConstraintData : public hkpConstraintData {
public:
    struct Runtime {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Runtime);
        hkpSolverResults m_solverResults[6];
    };
    struct Atoms {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Atoms);
        static const hkClass &staticClass();
        Atoms(hkFinishLoadedObjectFlag flag) : m_transforms(flag), m_lin(flag), m_ang(flag) {}
        Atoms();
        const hkpConstraintAtom *getAtoms() const { return &m_transforms; }
        int getSizeOfAllAtoms() const { return 336; }
        static const hkInternalClassMember Members[];
        hkpSetLocalTransformsConstraintAtom m_transforms;
        hkpDeformableLinConstraintAtom m_lin;
        hkpDeformableAngConstraintAtom m_ang;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkpDeformableFixedConstraintData);
    static const hkClass &staticClass();
    hkpDeformableFixedConstraintData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag), m_atoms(flag) {}
    hkpDeformableFixedConstraintData();
    void setInBodySpace(const hkTransformf &, const hkTransformf &);
    void setInWorldSpace(const hkTransformf &, const hkTransformf &, const hkTransformf &, const hkTransformf &);
    void setLinearLimit(float);
    void setLinearOffset(const hkVector4f &);
    void setLinearStrength(const hkSymmetricMatrix3Impl<float> &arSymmetricMatrix3Impl, const hkSymmetricMatrix3Impl<float> &arSymmetricMatrix3Impl2) {
        m_atoms.m_lin.m_yieldStrengthDiag = arSymmetricMatrix3Impl.m_diag;
        m_atoms.m_lin.m_yieldStrengthOffDiag = arSymmetricMatrix3Impl.m_offDiag;
        m_atoms.m_lin.m_ultimateStrengthDiag = arSymmetricMatrix3Impl2.m_diag;
        m_atoms.m_lin.m_ultimateStrengthOffDiag = arSymmetricMatrix3Impl2.m_offDiag;
    }
    void setAngularLimit(float);
    void setAngularOffset(const hkQuaternionf &);
    void setAngularStrength(const hkSymmetricMatrix3Impl<float> &yieldStrength, const hkSymmetricMatrix3Impl<float> &ultimateStrength);
    static Runtime *getRuntime(hkpConstraintRuntime *);
    virtual int getType() const;
    virtual hkBool isValid() const;
    virtual void getConstraintInfo(hkpConstraintData::ConstraintInfo &) const;
    virtual void getRuntimeInfo(hkBool, hkpConstraintData::RuntimeInfo &) const;
    static const hkInternalClassMember Members[];
    Atoms m_atoms;
};

#include "havok/physics/constraint/data/deformablefixed/hkpdeformablefixedconstraintdata.inl"
