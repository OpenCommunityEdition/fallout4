#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/dynamics/phantom/hkpphantomtype.h"
#include "havok/physics2012/dynamics/phantom/hkpshapephantom.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkTransformf;
class hkVector4f;
class hkpCdBodyPairCollector;
class hkpCdPointCollector;
class hkpCollidable;
class hkpCollisionAgent;
class hkpPhantom;
class hkpShape;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkpCollisionInput;
struct hkpLinearCastInput;

class hkpCachingShapePhantom : public hkpShapePhantom {
public:
    struct CollisionDetail {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(CollisionDetail);
        hkpCollisionAgent *m_agent;
        hkpCollidable *m_collidable;
    };
    class OrderByUid {
    public:
        hkBool operator()(const CollisionDetail &, const CollisionDetail &);
    };
    typedef CollisionDetail hkpCollisionDetail;
    HK_DECLARE_CLASS_ALLOCATOR(hkpCachingShapePhantom);
    static const hkClass &staticClass();
    hkpCachingShapePhantom(hkFinishLoadedObjectFlag);
    hkpCachingShapePhantom(const hkpShape *, const hkTransformf &, unsigned int);
    virtual ~hkpCachingShapePhantom();
    virtual hkpPhantomType getType() const;
    virtual void setPositionAndLinearCast(const hkVector4f &, const hkpLinearCastInput &, hkpCdPointCollector &, hkpCdPointCollector *);
    virtual void setTransformAndLinearCast(const hkTransformf &, const hkpLinearCastInput &, hkpCdPointCollector &, hkpCdPointCollector *);
    virtual hkpPhantom *clone() const;
    virtual void getClosestPoints(hkpCdPointCollector &, const hkpCollisionInput *);
    virtual void ensureDeterministicOrder();
    virtual void getPenetrations(hkpCdBodyPairCollector &, const hkpCollisionInput *);
    hkArray<CollisionDetail, hkContainerHeapAllocator> &getCollisionDetails();
    virtual void addOverlappingCollidable(hkpCollidable *);
    virtual void removeOverlappingCollidable(hkpCollidable *);
    virtual hkBool isOverlappingCollidableAdded(const hkpCollidable *);
    virtual void updateShapeCollectionFilter();
    virtual void deallocateInternalArrays();
    static const hkInternalClassMember Members[];
protected:
    hkArray<CollisionDetail, hkContainerHeapAllocator> m_collisionDetails;
public:
    hkBool m_orderDirty;
};
