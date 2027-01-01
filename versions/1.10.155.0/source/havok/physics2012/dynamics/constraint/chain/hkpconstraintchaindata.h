#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraint/data/hkpconstraintdata.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hkpConstraintChainData : public hkpConstraintData {
public:
    virtual int getNumConstraintInfos() = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hkpConstraintChainData);
    static const hkClass &staticClass();
    hkpConstraintChainData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag) {}
    hkpConstraintChainData();
    static const hkInternalClassMember Members[];
};
