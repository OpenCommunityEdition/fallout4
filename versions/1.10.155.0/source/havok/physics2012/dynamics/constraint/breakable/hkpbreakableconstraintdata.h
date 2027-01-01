#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/constraint/atom/bridge/hkpbridgeconstraintatom.h"
#include "havok/physics/constraint/data/hkpconstraintdata.h"
#include "havok/physics/constraint/data/wrapper/hkpwrappedconstraintdata.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkpConstraintInstance;
class hkpConstraintQueryIn;
class hkpConstraintQueryOut;
struct hkInternalClassMember;
struct hkpConstraintRuntime;

class hkpBreakableConstraintData : public hkpWrappedConstraintData {
public:
    struct Runtime {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Runtime);
        hkBool m_isBroken;
        float m_linearVelcityA[3];
        float m_linearVelcityB[3];
        float m_angularVelcityA[3];
        float m_angularVelcityB[3];
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkpBreakableConstraintData);
    static const hkClass &staticClass();
    hkpBreakableConstraintData(hkFinishLoadedObjectFlag);
protected:
    hkpBreakableConstraintData();
public:
    hkpBreakableConstraintData(hkpConstraintData *);
    virtual ~hkpBreakableConstraintData();
    void setThreshold(float thresh) { m_solverResultLimit = thresh; }
    void setRemoveWhenBroken(hkBool tf) { m_removeWhenBroken = tf; }
    void setRevertBackVelocityOnBreak(hkBool);
    hkBool getRemoveWhenBroken() const { return m_removeWhenBroken; }
    hkBool getRevertBackVelocityOnBreak() const;
    hkBool getIsBroken(const hkpConstraintInstance *instance);
    void setBroken(hkpConstraintInstance *, hkBool, float);
    float getThreshold() const;
    virtual int getType() const;
    virtual hkpWrappedConstraintData *deepClone() const;
    Runtime *getRuntime(hkpConstraintRuntime *runtime);
    virtual void getRuntimeInfo(hkBool, hkpConstraintData::RuntimeInfo &) const;
    static void postFinish(void *);
    void SetWrappedConstraintData(hkpConstraintData *);
    void buildNopJacobian(const hkpConstraintQueryIn &, hkpConstraintQueryOut &);
    virtual void buildJacobian(const hkpConstraintQueryIn &, hkpConstraintQueryOut &);
    virtual hkBool isBuildJacobianCallbackRequired() const;
    virtual void buildJacobianCallback(const hkpConstraintQueryIn &, const hkpConstraintQueryOut &);
    virtual void getConstraintInfo(hkpConstraintData::ConstraintInfo &) const;
    static const hkInternalClassMember Members[];
    hkpBridgeAtoms m_atoms;
    unsigned short m_childRuntimeSize;
    unsigned short m_childNumSolverResults;
    float m_solverResultLimit;
    hkBool m_removeWhenBroken;
    hkBool m_revertBackVelocityOnBreak;
};
