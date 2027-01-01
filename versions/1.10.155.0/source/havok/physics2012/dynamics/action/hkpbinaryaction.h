#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/dynamics/action/hkpaction.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkStepInfo;
class hkpEntity;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
template <class T, class U> class hkArray;

class hkpBinaryAction : public hkpAction {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpBinaryAction);
    static const hkClass &staticClass();
    hkpBinaryAction(hkFinishLoadedObjectFlag);
    hkpBinaryAction(hkpEntity *, hkpEntity *, unsigned __int64);
    virtual void getEntities(hkArray<hkpEntity *, hkContainerHeapAllocator> &);
    virtual void entityRemovedCallback(hkpEntity *);
    void setEntityA(hkpEntity *);
    hkpEntity *getEntityA();
    void setEntityB(hkpEntity *);
    hkpEntity *getEntityB();
    virtual void applyAction(const hkStepInfo &) = 0;
    virtual const hkClass *getClassType() const;
    virtual ~hkpBinaryAction();
protected:
    void _referenceBodies();
public:
    static const hkInternalClassMember Members[];
protected:
    hkpEntity *m_entityA;
    hkpEntity *m_entityB;
};
