#pragma once
#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"
#include "havok/source/physics/constraintsolver/solve/hkpsolverresults.h"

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
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkpSolverResults m_solverResults[6];  // 0x0
    };
    struct Atoms {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        Atoms(hkFinishLoadedObjectFlag);
        Atoms();
        const hkpConstraintAtom * getAtoms() const;
        int getSizeOfAllAtoms() const;
        static const hkInternalClassMember Members[0];
        hkpSetLocalTransformsConstraintAtom m_transforms;  // 0x0
        hkpDeformableLinConstraintAtom m_lin;  // 0x90
        hkpDeformableAngConstraintAtom m_ang;  // 0xf0
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkpDeformableFixedConstraintData(hkFinishLoadedObjectFlag);
    hkpDeformableFixedConstraintData();
    void setInBodySpace(const hkTransformf &, const hkTransformf &);
    void setInWorldSpace(const hkTransformf &, const hkTransformf &, const hkTransformf &, const hkTransformf &);
    void setLinearLimit(float);
    void setLinearOffset(const hkVector4f &);
    void setLinearStrength(const hkSymmetricMatrix3Impl<float> &, const hkSymmetricMatrix3Impl<float> &);
    void setAngularLimit(float);
    void setAngularOffset(const hkQuaternionf &);
    void setAngularStrength(const hkSymmetricMatrix3Impl<float> &, const hkSymmetricMatrix3Impl<float> &);
    static hkpDeformableFixedConstraintData::Runtime * getRuntime(hkpConstraintRuntime *);
    virtual int getType() const;
    virtual hkBool isValid() const;
    virtual void getConstraintInfo(hkpConstraintData::ConstraintInfo &) const;
    virtual void getRuntimeInfo(hkBool, hkpConstraintData::RuntimeInfo &) const;
    static const hkInternalClassMember Members[0];
    hkpDeformableFixedConstraintData::Atoms m_atoms;  // 0x20
};
