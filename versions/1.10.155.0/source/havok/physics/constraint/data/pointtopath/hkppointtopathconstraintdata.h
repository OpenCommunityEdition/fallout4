#pragma once
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/constraint/atom/bridge/hkpbridgeconstraintatom.h"
#include "havok/physics/constraint/data/hkpconstraintdata.h"
#include "havok/physics/constraintsolver/solve/hkpsolverresults.h"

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
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Runtime);
        hkpSolverResults m_solverResults[8];
        float m_parametricPosition;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkpPointToPathConstraintData);
    static const hkClass &staticClass();
    hkpPointToPathConstraintData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag), m_atoms(flag) {}
    hkpPointToPathConstraintData();
    virtual ~hkpPointToPathConstraintData();
    void setInWorldSpace(const hkTransformf &, const hkTransformf &, const hkVector4f &, hkpParametricCurve *, const hkTransformf &);
    void setInBodySpace(const hkVector4f &, const hkVector4f &, hkpParametricCurve *);
    void setPath(hkpParametricCurve *);
    hkpParametricCurve *getPath() const;
    void setOrientationType(OrientationConstraintType otype);
    void setAttachedBodyPivotTransform(const hkTransformf &);
    void setAttachedBodyPivotOrientation(const hkRotationf &);
    void setReferenceBodyPathTransform(const hkTransformf &);
    void setMaxFrictionForce(float fmag);
    float getMaxFrictionForce();
    const hkTransformf &getConstraintToLocalTransform(int) const;
    void calcPivot(const hkTransformf &, hkVector4f &) const;
    static Runtime *getRuntime(hkpConstraintRuntime *runtime) { return reinterpret_cast<Runtime *>(runtime); }
    virtual int getType() const;
    virtual hkBool isValid() const;
    virtual void getConstraintInfo(hkpConstraintData::ConstraintInfo &) const;
    virtual void getRuntimeInfo(hkBool, hkpConstraintData::RuntimeInfo &) const;
    virtual void buildJacobian(const hkpConstraintQueryIn &, hkpConstraintQueryOut &);
    static const hkInternalClassMember Members[];
    hkpBridgeAtoms m_atoms;
protected:
    hkpParametricCurve *m_path;
public:
    float m_maxFrictionForce;
    hkEnum<OrientationConstraintType, signed char> m_angularConstrainedDOF;
    hkTransformf m_transform_OS_KS[2];
};

#include "havok/physics/constraint/data/pointtopath/hkppointtopathconstraintdata.inl"
