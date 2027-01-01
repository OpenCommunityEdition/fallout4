#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraint/atom/bridge/hkpbridgeconstraintatom.h"
#include "havok/physics/constraint/data/hkpconstraintdata.h"
#include "havok/physics2012/dynamics/constraint/chain/hkpconstraintchaindata.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkpConstraintQueryIn;
class hkpConstraintQueryOut;
class hkpSolverResults;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkpConstraintRuntime;

class hkpBallSocketChainData : public hkpConstraintChainData {
public:
    struct Runtime {
        const hkpSolverResults *getSolverResults() const;
    };
    struct ConstraintInfo {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ConstraintInfo);
        static const hkClass &staticClass();
        static const hkInternalClassMember Members[];
        hkVector4f m_pivotInA;
        hkVector4f m_pivotInB;
    };
    static const hkClass &staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkpBallSocketChainData);
    hkpBallSocketChainData(hkFinishLoadedObjectFlag);
    hkpBallSocketChainData();
    virtual ~hkpBallSocketChainData();
    virtual hkBool isValid() const;
    virtual int getType() const;
    virtual int getNumConstraintInfos();
    void addConstraintInfoInBodySpace(const hkVector4f &, const hkVector4f &);
    void useStabilizedCode(bool);
    static Runtime *getRuntime(hkpConstraintRuntime *);
    static const Runtime *getRuntime(const hkpConstraintRuntime *);
    virtual void buildJacobian(const hkpConstraintQueryIn &, hkpConstraintQueryOut &);
    void buildJacobian_Unstabilized(const hkpConstraintQueryIn &, hkpConstraintQueryOut &);
    void buildJacobian_Stabilized(const hkpConstraintQueryIn &, hkpConstraintQueryOut &);
    virtual void getConstraintInfo(hkpConstraintData::ConstraintInfo &) const;
    virtual void getRuntimeInfo(hkBool, hkpConstraintData::RuntimeInfo &) const;
    static const hkInternalClassMember Members[];
    hkpBridgeAtoms m_atoms;
    hkArray<ConstraintInfo, hkContainerHeapAllocator> m_infos;
    float m_tau;
    float m_damping;
    float m_cfm;
    float m_maxErrorDistance;
private:
    bool m_useStabilizedCode;
};
