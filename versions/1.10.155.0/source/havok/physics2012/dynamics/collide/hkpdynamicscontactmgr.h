#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/agent/contactmgr/hkpcontactmgr.h"

class hkBool;
class hkContactPoint;
class hkpConstraintInstance;
class hkpContactPointProperties;
class hkpEntity;
class hkpWorld;
struct hkContainerHeapAllocator;
struct hkpBodyVelocity;
struct hkpSimpleConstraintInfoInitInput;
struct hkpToiEvent;
template <class T, class U> class hkArray;

class hkpDynamicsContactMgr : public hkpContactMgr {
public:
    virtual hkpContactPointProperties *getContactPointProperties(unsigned short) { return 0; }
    virtual hkContactPoint *getContactPoint(unsigned short) { return 0; }
    virtual void getAllContactPointIds(hkArray<unsigned short, hkContainerHeapAllocator> &) const {}
    virtual hkpContactMgr::Type getType() const = 0;
    virtual void toiCollisionResponseBeginCallback(const hkContactPoint &, hkpSimpleConstraintInfoInitInput &, hkpBodyVelocity &, hkpSimpleConstraintInfoInitInput &, hkpBodyVelocity &) {
    }
    virtual void toiCollisionResponseEndCallback(const hkContactPoint &, float, hkpSimpleConstraintInfoInitInput &, hkpBodyVelocity &, hkpSimpleConstraintInfoInitInput &, hkpBodyVelocity &) {
    }
    virtual hkpConstraintInstance *getConstraintInstance() { return 0; }
    virtual hkBool fireCallbacksForEarliestToi(hkpToiEvent &, float &);
    virtual void confirmToi(hkpToiEvent &, float, hkArray<hkpEntity *, hkContainerHeapAllocator> &) {}
    HK_DECLARE_CLASS_ALLOCATOR(hkpDynamicsContactMgr);
    hkpDynamicsContactMgr(hkpContactMgr::Type);
protected:
    hkpWorld *m_world;
};
