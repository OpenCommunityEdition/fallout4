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
class hkpPhantom;
class hkpShape;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkpCollisionInput;
struct hkpLinearCastInput;

class hkpSimpleShapePhantom : public hkpShapePhantom {
public:
    struct CollisionDetail {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(CollisionDetail);
        static const hkClass &staticClass();
        static const hkInternalClassMember Members[];
        hkpCollidable *m_collidable;
    };
    class OrderByUid {
    public:
        hkBool operator()(const CollisionDetail &, const CollisionDetail &);
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkpSimpleShapePhantom);
    static const hkClass &staticClass();
    hkpSimpleShapePhantom(hkFinishLoadedObjectFlag);
    hkpSimpleShapePhantom(const hkpShape *, const hkTransformf &, unsigned int);
    virtual ~hkpSimpleShapePhantom();
    virtual hkpPhantomType getType() const;
    virtual void setPositionAndLinearCast(const hkVector4f &, const hkpLinearCastInput &, hkpCdPointCollector &, hkpCdPointCollector *);
    virtual void setTransformAndLinearCast(const hkTransformf &, const hkpLinearCastInput &, hkpCdPointCollector &, hkpCdPointCollector *);
    virtual void getClosestPoints(hkpCdPointCollector &, const hkpCollisionInput *);
    virtual void ensureDeterministicOrder();
    virtual void getPenetrations(hkpCdBodyPairCollector &, const hkpCollisionInput *);
    virtual hkpPhantom *clone() const;
    virtual void addOverlappingCollidable(hkpCollidable *);
    virtual hkBool isOverlappingCollidableAdded(const hkpCollidable *);
    virtual void removeOverlappingCollidable(hkpCollidable *);
    hkArray<CollisionDetail, hkContainerHeapAllocator> &getCollisionDetails();
    virtual void deallocateInternalArrays();
    static const hkInternalClassMember Members[];
protected:
    hkArray<CollisionDetail, hkContainerHeapAllocator> m_collisionDetails;
public:
    hkBool m_orderDirty;
};
