#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraint/data/wrapper/hkpwrappedconstraintdata.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkpConstraintData;
struct hkInternalClassMember;

class hknpBreakableConstraintData : public hkpWrappedConstraintData {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hknpBreakableConstraintData);
    static const hkClass &staticClass();
    hknpBreakableConstraintData(hkFinishLoadedObjectFlag);
    hknpBreakableConstraintData(hkpConstraintData *);
    float getBreakingThreshold() const;
    void setBreakingThreshold(float);
    virtual int getType() const;
    virtual hkpWrappedConstraintData *deepClone() const;
    static const hkInternalClassMember Members[];
protected:
    float m_threshold;
};
