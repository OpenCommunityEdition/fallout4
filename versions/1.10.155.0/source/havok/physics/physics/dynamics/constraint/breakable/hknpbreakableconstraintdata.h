#pragma once
#include "havok/physics/constraint/data/wrapper/hkpwrappedconstraintdata.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkpConstraintData;
struct hkInternalClassMember;

class hknpBreakableConstraintData : public hkpWrappedConstraintData {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpBreakableConstraintData(hkFinishLoadedObjectFlag);
    hknpBreakableConstraintData(hkpConstraintData *);
    float getBreakingThreshold() const;
    void setBreakingThreshold(float);
    virtual int getType() const;
    virtual hkpWrappedConstraintData * deepClone() const;
    static const hkInternalClassMember Members[0];
protected:
    float m_threshold;  // 0x20
};
