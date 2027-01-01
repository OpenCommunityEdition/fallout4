#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraint/atom/bridge/hkpbridgeconstraintatom.h"
#include "havok/physics/constraint/data/hkpconstraintdata.h"
#include "havok/physics2012/dynamics/constraint/constraintkit/hkpgenericconstraintscheme.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkVector4f;
class hkpConstraintQueryIn;
class hkpConstraintQueryOut;
class hkpGenericConstraintDataParameters;
struct hkInternalClassMember;

class hkpGenericConstraintData : public hkpConstraintData {
public:
    typedef int hkpParameterIndex;
    HK_DECLARE_CLASS_ALLOCATOR(hkpGenericConstraintData);
    static const hkClass &staticClass();
    hkpGenericConstraintData(hkFinishLoadedObjectFlag);
    hkpGenericConstraintData();
    virtual ~hkpGenericConstraintData();
    hkVector4f *getParameters(int);
    void setParameters(int, int, const hkVector4f *);
    virtual hkBool isValid() const;
    hkpGenericConstraintDataScheme *getScheme();
protected:
    void constrainAllLinearW(int *&, hkVector4f *&, const hkpGenericConstraintDataScheme &, hkpGenericConstraintDataParameters &, const hkpConstraintQueryIn &, hkpConstraintQueryOut &) const;
    void constrainLinearW(int *&, hkVector4f *&, const hkpGenericConstraintDataScheme &, hkpGenericConstraintDataParameters &, const hkpConstraintQueryIn &, hkpConstraintQueryOut &) const;
    void constrainToAngularW(int *&, hkVector4f *&, const hkpGenericConstraintDataScheme &, hkpGenericConstraintDataParameters &, const hkpConstraintQueryIn &, hkpConstraintQueryOut &) const;
    void constrainAllAngularW(int *&, hkVector4f *&, const hkpGenericConstraintDataScheme &, hkpGenericConstraintDataParameters &, const hkpConstraintQueryIn &, hkpConstraintQueryOut &) const;
    void setLinearLimitW(int *&, hkVector4f *&, const hkpGenericConstraintDataScheme &, hkpGenericConstraintDataParameters &, const hkpConstraintQueryIn &, hkpConstraintQueryOut &) const;
    void setAngularLimitW(int *&, hkVector4f *&, const hkpGenericConstraintDataScheme &, hkpGenericConstraintDataParameters &, const hkpConstraintQueryIn &, hkpConstraintQueryOut &) const;
    void setConeLimitW(int *&, hkVector4f *&, const hkpGenericConstraintDataScheme &, hkpGenericConstraintDataParameters &, const hkpConstraintQueryIn &, hkpConstraintQueryOut &) const;
    void setTwistLimitW(int *&, hkVector4f *&, const hkpGenericConstraintDataScheme &, hkpGenericConstraintDataParameters &, const hkpConstraintQueryIn &, hkpConstraintQueryOut &) const;
    void setAngularMotorW(int *&, hkVector4f *&, hkpGenericConstraintDataScheme &, hkpGenericConstraintDataParameters &, const hkpConstraintQueryIn &, hkpConstraintQueryOut &) const;
    void setLinearMotorW(int *&, hkVector4f *&, hkpGenericConstraintDataScheme &, hkpGenericConstraintDataParameters &, const hkpConstraintQueryIn &, hkpConstraintQueryOut &) const;
    void setAngularFrictionW(int *&, hkVector4f *&, hkpGenericConstraintDataScheme &, hkpGenericConstraintDataParameters &, const hkpConstraintQueryIn &, hkpConstraintQueryOut &) const;
    void setLinearFrictionW(int *&, hkVector4f *&, hkpGenericConstraintDataScheme &, hkpGenericConstraintDataParameters &, const hkpConstraintQueryIn &, hkpConstraintQueryOut &) const;
    void hatchScheme(hkpGenericConstraintDataScheme *, const hkpConstraintQueryIn &, hkpConstraintQueryOut &);
public:
    virtual void buildJacobian(const hkpConstraintQueryIn &, hkpConstraintQueryOut &);
    virtual void getConstraintInfo(hkpConstraintData::ConstraintInfo &) const;
    virtual int getType() const;
    virtual void getRuntimeInfo(hkBool, hkpConstraintData::RuntimeInfo &) const;
    static const hkInternalClassMember Members[];
    hkpBridgeAtoms m_atoms;
protected:
    hkpGenericConstraintDataScheme m_scheme;
};
