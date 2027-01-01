#pragma once
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkpSolverResults;
class hkpWrappedConstraintData;
struct hkInternalClassMember;
struct hkpConstraintRuntime;

class hkpWrappedConstraintData : public hkpConstraintData {
public:
    virtual const hkpConstraintData * getWrappedConstraintData() const;
    virtual hkpConstraintData * accessWrappedConstraintData();
    virtual hkpWrappedConstraintData * deepClone() const = 0;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkpWrappedConstraintData(hkFinishLoadedObjectFlag);
    hkpWrappedConstraintData(hkpConstraintData *);
    virtual void getConstraintInfo(hkpConstraintData::ConstraintInfo &) const;
    virtual hkBool isValid() const;
    virtual void getRuntimeInfo(hkBool, hkpConstraintData::RuntimeInfo &) const;
    virtual hkpSolverResults * getSolverResults(hkpConstraintRuntime *) const;
    static const hkInternalClassMember Members[0];
protected:
    hkRefPtr<hkpConstraintData> m_constraintData;  // 0x18
};
