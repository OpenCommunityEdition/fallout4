#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/physics/constraint/data/hkpconstraintdata.h"
#include "havok/physics/constraint/data/wrapper/hkpwrappedconstraintdata.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkpConstraintData;
class hkpConstraintQueryIn;
class hkpConstraintQueryOut;
struct hkInternalClassMember;

struct hknpBridgeConstraintAtom : public hkpConstraintAtom {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpBridgeConstraintAtom);
    static const hkClass &staticClass();
    hknpBridgeConstraintAtom(hkFinishLoadedObjectFlag flag) : hkpConstraintAtom(flag) {}
    hknpBridgeConstraintAtom();
    hkpConstraintAtom *next();
    int numSolverResults() const { return m_numSolverResults; }
    void init(hkpConstraintData *, bool);
    static const hkInternalClassMember Members[];
    int m_numSolverResults;
    hkpConstraintData *m_constraintData;
    unsigned char m_padding[4];
};

class hknpMalleableConstraintData : public hkpWrappedConstraintData {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hknpMalleableConstraintData);
    static const hkClass &staticClass();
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
    virtual hkpWrappedConstraintData *deepClone() const;
    static const hkInternalClassMember Members[];
    hknpBridgeConstraintAtom m_atom;
    hkBool m_wantsRuntime;
    float m_strength;
};
