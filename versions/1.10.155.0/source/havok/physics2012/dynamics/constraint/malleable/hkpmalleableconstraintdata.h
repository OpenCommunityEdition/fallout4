#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraint/atom/bridge/hkpbridgeconstraintatom.h"
#include "havok/physics/constraint/data/hkpconstraintdata.h"
#include "havok/physics/constraint/data/wrapper/hkpwrappedconstraintdata.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkpConstraintQueryIn;
class hkpConstraintQueryOut;
struct hkInternalClassMember;

class hkpMalleableConstraintData : public hkpWrappedConstraintData {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpMalleableConstraintData);
    static const hkClass &staticClass();
    hkpMalleableConstraintData(hkFinishLoadedObjectFlag);
protected:
    hkpMalleableConstraintData();
public:
    hkpMalleableConstraintData(hkpConstraintData *);
    virtual ~hkpMalleableConstraintData();
    void setStrength(const float tau) { m_strength = tau; }
    float getStrength() const;
    virtual int getType() const;
    virtual void getConstraintInfo(hkpConstraintData::ConstraintInfo &) const;
    virtual hkpWrappedConstraintData *deepClone() const;
    virtual void buildJacobian(const hkpConstraintQueryIn &, hkpConstraintQueryOut &);
    static const hkInternalClassMember Members[];
    hkpBridgeAtoms m_atoms;
    float m_strength;
};
