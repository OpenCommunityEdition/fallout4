#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/physics/constraint/data/hkpconstraintinfo.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkpConstraintQueryIn;
class hkpConstraintQueryOut;
class hkpSolverResults;
struct hkInternalClassMember;
struct hkResult;
struct hkpConstraintRuntime;

class hkpConstraintData : public hkReferencedObject {
public:
    enum ConstraintType {
        CONSTRAINT_TYPE_BALLANDSOCKET,
        CONSTRAINT_TYPE_HINGE,
        CONSTRAINT_TYPE_LIMITEDHINGE,
        CONSTRAINT_TYPE_POINTTOPATH,
        CONSTRAINT_TYPE_PRISMATIC = 6,
        CONSTRAINT_TYPE_RAGDOLL,
        CONSTRAINT_TYPE_STIFFSPRING,
        CONSTRAINT_TYPE_WHEEL,
        CONSTRAINT_TYPE_GENERIC,
        CONSTRAINT_TYPE_CONTACT,
        CONSTRAINT_TYPE_BREAKABLE,
        CONSTRAINT_TYPE_MALLEABLE,
        CONSTRAINT_TYPE_POINTTOPLANE,
        CONSTRAINT_TYPE_PULLEY,
        CONSTRAINT_TYPE_ROTATIONAL,
        CONSTRAINT_TYPE_HINGE_LIMITS = 18,
        CONSTRAINT_TYPE_RAGDOLL_LIMITS,
        CONSTRAINT_TYPE_CUSTOM,
        CONSTRAINT_TYPE_RACK_AND_PINION,
        CONSTRAINT_TYPE_COG_WHEEL,
        CONSTRAINT_TYPE_FIXED,
        CONSTRAINT_TYPE_DEFORMABLE_FIXED,
        CONSTRAINT_TYPE_LINEAR_SLACK,
        BEGIN_CONSTRAINT_CHAIN_TYPES = 100,
        CONSTRAINT_TYPE_STIFF_SPRING_CHAIN = 100,
        CONSTRAINT_TYPE_BALL_SOCKET_CHAIN,
        CONSTRAINT_TYPE_POWERED_CHAIN,
    };
    struct ConstraintInfo : public hkpConstraintInfo {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ConstraintInfo);
        ConstraintInfo() : m_extraSchemaSize(0) {}
        hkpConstraintAtom *m_atoms;
        unsigned int m_sizeOfAllAtoms;
        unsigned int m_extraSchemaSize;
    };
    struct RuntimeInfo {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(RuntimeInfo);
        int m_sizeOfExternalRuntime;
        int m_numSolverResults;
    };
    virtual int getType() const = 0;
    virtual void getConstraintInfo(ConstraintInfo &) const = 0;
    virtual hkBool isValid() const = 0;
    virtual void setMaximumLinearImpulse(float);
    virtual void setMaximumAngularImpulse(float);
    virtual void setBreachImpulse(float);
    virtual float getMaximumLinearImpulse() const;
    virtual float getMaximumAngularImpulse() const;
    virtual float getBreachImpulse() const;
    virtual void setBodyToNotify(int);
    virtual unsigned char getNotifiedBodyIndex() const;
    virtual void setSolvingMethod(hkpConstraintAtom::SolvingMethod);
    virtual hkResult setInertiaStabilizationFactor(const float);
    virtual hkResult getInertiaStabilizationFactor(float &) const;
    virtual void getRuntimeInfo(hkBool, RuntimeInfo &) const = 0;
    virtual hkpSolverResults *getSolverResults(hkpConstraintRuntime *) const;
    virtual void addInstance(hkpConstraintRuntime *, int) const;
    virtual void buildJacobian(const hkpConstraintQueryIn &, hkpConstraintQueryOut &);
    virtual hkBool isBuildJacobianCallbackRequired() const;
    virtual void buildJacobianCallback(const hkpConstraintQueryIn &, const hkpConstraintQueryOut &);
    HK_DECLARE_CLASS_ALLOCATOR(hkpConstraintData);
    static const hkClass &staticClass();
    hkpConstraintData(hkFinishLoadedObjectFlag);
    hkpConstraintData();
    virtual ~hkpConstraintData() {}
    static void getConstraintInfoUtil(const hkpConstraintAtom *, int, ConstraintInfo &);
    static const hkInternalClassMember Members[];
    unsigned __int64 m_userData;
};

#include "havok/physics/constraint/data/hkpconstraintdata.inl"
