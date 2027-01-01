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

class hkpRackAndPinionConstraintData : public hkpConstraintData {
public:
    enum Type {
        TYPE_RACK_AND_PINION,
        TYPE_SCREW,
    };
    struct Runtime {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkpSolverResults m_solverResults[1];  // 0x0
        float m_initialAngleOffset;  // 0x8
        float m_prevAngle;  // 0xc
        int m_revolutionCounter;  // 0x10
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
        hkpRackAndPinionConstraintAtom m_rackAndPinion;  // 0x90
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkpRackAndPinionConstraintData(hkFinishLoadedObjectFlag);
    hkpRackAndPinionConstraintData();
    void setInWorldSpace(const hkTransformf &, const hkTransformf &, const hkVector4f &, const hkVector4f &, const hkVector4f &, float, hkpRackAndPinionConstraintData::Type);
    void setInBodySpace(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, float, hkpRackAndPinionConstraintData::Type);
    hkpRackAndPinionConstraintData::Runtime * getRuntime(hkpConstraintRuntime *);
    virtual int getType() const;
    virtual hkBool isValid() const;
    virtual void getConstraintInfo(hkpConstraintData::ConstraintInfo &) const;
    virtual void getRuntimeInfo(hkBool, hkpConstraintData::RuntimeInfo &) const;
    static const hkInternalClassMember Members[0];
    hkpRackAndPinionConstraintData::Atoms m_atoms;  // 0x20
};
