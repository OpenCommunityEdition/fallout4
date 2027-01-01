#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/broadphase/hkpbroadphasehandle.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hkpTypedBroadPhaseHandle : public hkpBroadPhaseHandle {
public:
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpTypedBroadPhaseHandle);
    hkpTypedBroadPhaseHandle(hkFinishLoadedObjectFlag flag) : hkpBroadPhaseHandle(flag) {}
    hkpTypedBroadPhaseHandle(void *, int);
    hkpTypedBroadPhaseHandle(int);
    int getType() const { return m_type; }
    void setOwner(void *);
    void *getOwner() const;
    unsigned int getCollisionFilterInfo() const { return m_collisionFilterInfo; }
    void setCollisionFilterInfo(unsigned int);
protected:
    void setType(int);
public:
    static const hkInternalClassMember Members[];
protected:
    signed char m_type;
    signed char m_ownerOffset;
public:
    signed char m_objectQualityType;
    unsigned int m_collisionFilterInfo;
};
