#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/dynamics/constraint/hkpconstraintinstance.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkpConstraintChainData;
class hkpConstraintChainInstanceAction;
class hkpEntity;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkpConstraintChainInstance : public hkpConstraintInstance {
public:
    static const hkClass &staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkpConstraintChainInstance);
    hkpConstraintChainInstance(hkFinishLoadedObjectFlag flag) : hkpConstraintInstance(flag), m_chainedEntities(flag) {}
    hkpConstraintChainInstance(hkpConstraintChainData *);
    virtual ~hkpConstraintChainInstance();
    hkpConstraintChainData *getData() const;
    virtual void entityRemovedCallback(hkpEntity *);
    virtual hkpConstraintInstance::InstanceType getType() const;
    void addEntity(hkpEntity *);
    void insertEntityAtFront(hkpEntity *);
    int getNumConstraints();
    static const hkInternalClassMember Members[];
    hkArray<hkpEntity *, hkContainerHeapAllocator> m_chainedEntities;
    hkpConstraintChainInstanceAction *m_action;
    unsigned __int64 m_chainConnectedness;
};
