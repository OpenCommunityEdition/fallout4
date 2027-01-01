#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/dynamics/action/hkpaction.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkStepInfo;
class hkpConstraintChainInstance;
class hkpEntity;
class hkpPhantom;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
template <class T, class U> class hkArray;

class hkpConstraintChainInstanceAction : public hkpAction {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpConstraintChainInstanceAction);
    static const hkClass &staticClass();
    hkpConstraintChainInstanceAction(hkFinishLoadedObjectFlag flag) : hkpAction(flag) {}
protected:
    hkpConstraintChainInstanceAction(hkpConstraintChainInstance *);
public:
    virtual ~hkpConstraintChainInstanceAction() {}
    virtual void applyAction(const hkStepInfo &);
    virtual hkpAction *clone(const hkArray<hkpEntity *, hkContainerHeapAllocator> &, const hkArray<hkpPhantom *, hkContainerHeapAllocator> &) const;
    virtual void entityRemovedCallback(hkpEntity *);
    hkpConstraintChainInstance *getConstraintInstance();
    virtual void getEntities(hkArray<hkpEntity *, hkContainerHeapAllocator> &);
    static const hkInternalClassMember Members[];
    hkpConstraintChainInstance *m_constraintInstance;
};
