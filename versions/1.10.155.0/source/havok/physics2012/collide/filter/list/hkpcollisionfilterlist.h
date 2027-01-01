#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/filter/hkpcollisionfilter.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkpCdBody;
class hkpCollidable;
class hkpShapeContainer;
class hkpWorld;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkpCollisionInput;
struct hkpShapeRayCastInput;
struct hkpWorldRayCastInput;

class hkpCollisionFilterList : public hkpCollisionFilter {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpCollisionFilterList);
    static const hkClass &staticClass();
    hkpCollisionFilterList(hkFinishLoadedObjectFlag);
    hkpCollisionFilterList(const hkArray<hkpCollisionFilter *, hkContainerHeapAllocator> &);
    hkpCollisionFilterList();
    virtual ~hkpCollisionFilterList();
    const hkArray<hkpCollisionFilter *, hkContainerHeapAllocator> &getCollisionFilters() const;
    void addCollisionFilter(hkpCollisionFilter *);
    void removeCollisionFilter(hkpCollisionFilter *);
    virtual hkBool isCollisionEnabled(const hkpWorldRayCastInput &, const hkpCollidable &) const;
    virtual hkBool isCollisionEnabled(const hkpShapeRayCastInput &, const hkpShapeContainer &, unsigned int) const;
    virtual hkBool isCollisionEnabled(const hkpCollisionInput &, const hkpCdBody &, const hkpCdBody &, const hkpShapeContainer &, const hkpShapeContainer &, unsigned int, unsigned int) const;
    virtual hkBool isCollisionEnabled(const hkpCollisionInput &, const hkpCdBody &, const hkpCdBody &, const hkpShapeContainer &, unsigned int) const;
    virtual hkBool isCollisionEnabled(const hkpCollidable &, const hkpCollidable &) const;
    virtual void init(hkpWorld *);
    static const hkInternalClassMember Members[];
protected:
    hkArray<hkpCollisionFilter *, hkContainerHeapAllocator> m_collisionFilters;
};
