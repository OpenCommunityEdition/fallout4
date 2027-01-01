#pragma once
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/constraint/atom/bridge/hkpbridgeconstraintatom.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"
#include "havok/source/physics/constraintsolver/solve/hkpsolverresults.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkRotationf;
class hkVector4f;
class hkpConstraintQueryIn;
class hkpConstraintQueryOut;
class hkpParametricCurve;
struct hkInternalClassMember;
struct hkpConstraintRuntime;

class hkpPointToPathConstraintData : public hkpConstraintData {
public:
    enum OrientationConstraintType {
        CONSTRAIN_ORIENTATION_INVALID,
        CONSTRAIN_ORIENTATION_NONE,
        CONSTRAIN_ORIENTATION_ALLOW_SPIN,
        CONSTRAIN_ORIENTATION_TO_PATH,
        CONSTRAIN_ORIENTATION_MAX_ID,
    };
    struct Runtime {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkpSolverResults m_solverResults[8];  // 0x0
        float m_parametricPosition;  // 0x40
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkpPointToPathConstraintData(hkFinishLoadedObjectFlag);
    hkpPointToPathConstraintData();
    virtual ~hkpPointToPathConstraintData();
    void setInWorldSpace(const hkTransformf &, const hkTransformf &, const hkVector4f &, hkpParametricCurve *, const hkTransformf &);
    void setInBodySpace(const hkVector4f &, const hkVector4f &, hkpParametricCurve *);
    void setPath(hkpParametricCurve *);
    hkpParametricCurve * getPath() const;
    void setOrientationType(hkpPointToPathConstraintData::OrientationConstraintType otype);
    void setAttachedBodyPivotTransform(const hkTransformf &);
    void setAttachedBodyPivotOrientation(const hkRotationf &);
    void setReferenceBodyPathTransform(const hkTransformf &);
    void setMaxFrictionForce(float fmag);
    float getMaxFrictionForce();
    const hkTransformf & getConstraintToLocalTransform(int) const;
    void calcPivot(const hkTransformf &, hkVector4f &) const;
    static hkpPointToPathConstraintData::Runtime * getRuntime(hkpConstraintRuntime *);
    virtual int getType() const;
    virtual hkBool isValid() const;
    virtual void getConstraintInfo(hkpConstraintData::ConstraintInfo &) const;
    virtual void getRuntimeInfo(hkBool, hkpConstraintData::RuntimeInfo &) const;
    virtual void buildJacobian(const hkpConstraintQueryIn &, hkpConstraintQueryOut &);
    static const hkInternalClassMember Members[0];
    hkpBridgeAtoms m_atoms;  // 0x20
protected:
    hkpParametricCurve * m_path;  // 0x40
public:
    float m_maxFrictionForce;  // 0x48
    hkEnum<hkpPointToPathConstraintData::OrientationConstraintType, signed char> m_angularConstrainedDOF;  // 0x4c
    hkTransformf m_transform_OS_KS[2];  // 0x50
};
