#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/physics/constraint/data/hkpconstraintdata.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkpSolverResults;
class hkpWrappedConstraintData;
struct hkInternalClassMember;
struct hkpConstraintRuntime;

class hkpWrappedConstraintData : public hkpConstraintData {
public:
    virtual const hkpConstraintData *getWrappedConstraintData() const;
    virtual hkpConstraintData *accessWrappedConstraintData();
    virtual hkpWrappedConstraintData *deepClone() const = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hkpWrappedConstraintData);
    static const hkClass &staticClass();
    hkpWrappedConstraintData(hkFinishLoadedObjectFlag);
    hkpWrappedConstraintData(hkpConstraintData *);
    virtual void getConstraintInfo(hkpConstraintData::ConstraintInfo &) const;
    virtual hkBool isValid() const;
    virtual void getRuntimeInfo(hkBool, hkpConstraintData::RuntimeInfo &) const;
    virtual hkpSolverResults *getSolverResults(hkpConstraintRuntime *) const;
    static const hkInternalClassMember Members[];
protected:
    hkRefPtr<hkpConstraintData> m_constraintData;
};
