#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/constraint/data/wrapper/hkpwrappedconstraintdata.h"
#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkpConstraintData;
class hkpConstraintQueryIn;
class hkpConstraintQueryOut;
struct hkInternalClassMember;

struct hknpBridgeConstraintAtom : public hkpConstraintAtom {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpBridgeConstraintAtom(hkFinishLoadedObjectFlag);
    hknpBridgeConstraintAtom();
    hkpConstraintAtom * next();
    int numSolverResults() const;
    void init(hkpConstraintData *, bool);
    static const hkInternalClassMember Members[0];
    int m_numSolverResults;  // 0x4
    hkpConstraintData * m_constraintData;  // 0x8
    unsigned char m_padding[4];  // 0x10
};

class hknpMalleableConstraintData : public hkpWrappedConstraintData {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpMalleableConstraintData(hkFinishLoadedObjectFlag);
    hknpMalleableConstraintData(hkpConstraintData *, bool);
    virtual ~hknpMalleableConstraintData();
    void setStrength(float);
    float getStrength() const;
    virtual int getType() const;
    virtual void getConstraintInfo(hkpConstraintData::ConstraintInfo &) const;
    virtual hkBool isValid() const;
    virtual void getRuntimeInfo(hkBool, hkpConstraintData::RuntimeInfo &) const;
    virtual void buildJacobian(const hkpConstraintQueryIn &, hkpConstraintQueryOut &);
    virtual hkpWrappedConstraintData * deepClone() const;
    static const hkInternalClassMember Members[0];
    hknpBridgeConstraintAtom m_atom;  // 0x20
    hkBool m_wantsRuntime;  // 0x38
    float m_strength;  // 0x3c
};
