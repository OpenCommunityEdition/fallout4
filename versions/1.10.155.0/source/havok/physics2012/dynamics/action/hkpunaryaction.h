#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/dynamics/action/hkpaction.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkStepInfo;
class hkpEntity;
class hkpRigidBody;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
template <class T, class U> class hkArray;

class hkpUnaryAction : public hkpAction {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpUnaryAction);
    static const hkClass &staticClass();
    hkpUnaryAction(hkFinishLoadedObjectFlag);
    hkpUnaryAction(hkpEntity *, unsigned __int64);
    virtual ~hkpUnaryAction();
    virtual void getEntities(hkArray<hkpEntity *, hkContainerHeapAllocator> &);
    virtual void entityRemovedCallback(hkpEntity *);
    void setEntity(hkpEntity *);
    hkpEntity *getEntity() { return m_entity; }
    hkpRigidBody *getRigidBody();
    virtual void applyAction(const hkStepInfo &) = 0;
    virtual const hkClass *getClassType() const;
    static const hkInternalClassMember Members[];
protected:
    hkpEntity *m_entity;
};
