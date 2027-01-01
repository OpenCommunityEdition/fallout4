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
struct hkResult;
struct hkpConstraintRuntime;

class hkpHingeConstraintData : public hkpConstraintData {
public:
    struct Runtime {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkpSolverResults m_solverResults[5];  // 0x0
    };
    struct Atoms {
        enum Axis {
            AXIS_AXLE,
        };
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
        hkpSetupStabilizationAtom m_setupStabilization;  // 0x90
        hkp2dAngConstraintAtom m_2dAng;  // 0xa0
        hkpBallSocketConstraintAtom m_ballSocket;  // 0xb0
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkpHingeConstraintData(hkFinishLoadedObjectFlag);
    hkpHingeConstraintData();
    void setInBodySpace(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &);
    void setInWorldSpace(const hkTransformf &, const hkTransformf &, const hkVector4f &, const hkVector4f &);
    static hkpHingeConstraintData::Runtime * getRuntime(hkpConstraintRuntime *);
    virtual int getType() const;
    virtual hkBool isValid() const;
    virtual void getConstraintInfo(hkpConstraintData::ConstraintInfo &) const;
    virtual void setBreachImpulse(float);
    virtual float getBreachImpulse() const;
    virtual void setBodyToNotify(int);
    virtual unsigned char getNotifiedBodyIndex() const;
    virtual void setSolvingMethod(hkpConstraintAtom::SolvingMethod);
    virtual hkResult getInertiaStabilizationFactor(float &) const;
    virtual hkResult setInertiaStabilizationFactor(const float);
    virtual void getRuntimeInfo(hkBool, hkpConstraintData::RuntimeInfo &) const;
    static const hkInternalClassMember Members[0];
    hkpHingeConstraintData::Atoms m_atoms;  // 0x20
};
