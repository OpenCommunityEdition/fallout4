#pragma once
#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"
#include "havok/source/physics/constraintsolver/solve/hkpsolverresults.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkTransformf;
class hkVector4f;
struct hkInternalClassMember;
struct hkpConstraintAtom;
struct hkpConstraintRuntime;

class hkpStiffSpringConstraintData : public hkpConstraintData {
public:
    struct Runtime {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkpSolverResults m_solverResults[1];  // 0x0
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
        hkpSetLocalTranslationsConstraintAtom m_pivots;  // 0x0
        hkpSetupStabilizationAtom m_setupStabilization;  // 0x30
        hkpStiffSpringConstraintAtom m_spring;  // 0x40
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkpStiffSpringConstraintData(hkFinishLoadedObjectFlag);
    hkpStiffSpringConstraintData();
    void setInWorldSpace(const hkTransformf & bodyATransform, const hkTransformf & bodyBTransform, const hkVector4f & pivotAW, const hkVector4f & pivotBW);
    void setInBodySpace(const hkVector4f &, const hkVector4f &, float);
    float getSpringMinLength() const;
    float getSpringMaxLength() const;
    void setSpringLength(float length);
    void setSpringLength(float minLength, float maxLength);
    const hkpStiffSpringConstraintData::Runtime * getRuntime(hkpConstraintRuntime *);
    virtual hkBool isValid() const;
    virtual int getType() const;
    virtual void getConstraintInfo(hkpConstraintData::ConstraintInfo &) const;
    virtual void getRuntimeInfo(hkBool, hkpConstraintData::RuntimeInfo &) const;
    static const hkInternalClassMember Members[0];
    hkpStiffSpringConstraintData::Atoms m_atoms;  // 0x20
};
