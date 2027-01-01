#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/dynamics/phantom/hkpphantom.h"
#include "havok/physics2012/dynamics/phantom/hkpphantomtype.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkMotionState;
class hkpCdPointCollector;
class hkpCollidable;
class hkpRayHitCollector;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkpLinearCastInput;
struct hkpWorldRayCastInput;
struct hkpWorldRayCastOutput;

class hkpAabbPhantom : public hkpPhantom {
public:
    class OrderByUid {
    public:
        hkBool operator()(const hkpCollidable *, const hkpCollidable *);
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkpAabbPhantom);
    static const hkClass &staticClass();
    hkpAabbPhantom(hkFinishLoadedObjectFlag);
    hkpAabbPhantom(const hkAabb &, unsigned int);
    virtual ~hkpAabbPhantom();
    virtual hkpPhantomType getType() const;
    hkArray<hkpCollidable *, hkContainerHeapAllocator> &getOverlappingCollidables();
    void castRay(const hkpWorldRayCastInput &, hkpWorldRayCastOutput &) const;
    void castRay(const hkpWorldRayCastInput &, hkpRayHitCollector &) const;
    void linearCast(const hkpCollidable *const, const hkpLinearCastInput &, hkpCdPointCollector &, hkpCdPointCollector *) const;
    virtual void calcAabb(hkAabb &);
    virtual void addOverlappingCollidable(hkpCollidable *);
    virtual hkBool isOverlappingCollidableAdded(const hkpCollidable *);
    virtual void removeOverlappingCollidable(hkpCollidable *);
    virtual hkpPhantom *clone() const;
    void setAabb(const hkAabb &);
    const hkAabb &getAabb() const;
protected:
    virtual hkMotionState *getMotionState();
public:
    virtual void deallocateInternalArrays();
    virtual void ensureDeterministicOrder();
    static const hkInternalClassMember Members[];
protected:
    hkAabb m_aabb;
    hkArray<hkpCollidable *, hkContainerHeapAllocator> m_overlappingCollidables;
public:
    hkBool m_orderDirty;
};
