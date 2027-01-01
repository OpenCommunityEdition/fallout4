#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/dynamics/action/hkpaction.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkStepInfo;
class hkpEntity;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkpArrayAction : public hkpAction {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpArrayAction);
    static const hkClass &staticClass();
    hkpArrayAction(hkFinishLoadedObjectFlag);
    hkpArrayAction();
    hkpArrayAction(const hkArray<hkpEntity *, hkContainerHeapAllocator> &, unsigned __int64);
    void addEntity(hkpEntity *);
    void removeEntity(hkpEntity *);
    virtual void getEntities(hkArray<hkpEntity *, hkContainerHeapAllocator> &);
    virtual void entityRemovedCallback(hkpEntity *);
    virtual void applyAction(const hkStepInfo &) = 0;
    virtual ~hkpArrayAction();
protected:
    void _referenceBodies();
public:
    static const hkInternalClassMember Members[];
protected:
    hkArray<hkpEntity *, hkContainerHeapAllocator> m_entities;
};
