#pragma once
#include "havok/common/base/types/hkhandle.h"
#include "havok/geometry/collide/datastructures/planar/primitives/hkcdplanargeometryprimitives.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/geometry/collide/datastructures/planar/predicates/hkcdplanargeometrypredicates.h"

class hkAabb;
class hkBitField;
class hkClass;
class hkCriticalSection;
class hkFinishLoadedObjectFlag;
class hkIntVector;
class hkSimdFloat32;
class hkcdPlanarGeometryPlanesCollection;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkQTransform;
template <class T, T U, class V> struct hkHandle;
namespace hkcdPlanarGeometryPrimitives { struct PlaneIdDiscriminant; struct Plane; }

class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject {
public:
    enum Bounds {
        BOUND_POS_X,
        BOUND_NEG_X,
        BOUND_POS_Y,
        BOUND_NEG_Y,
        BOUND_POS_Z,
        BOUND_NEG_Z,
        NUM_BOUNDS,
    };
    typedef hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;
    typedef hkcdPlanarGeometryPredicates::OrientationCacheBase<12> OrientationCache;
    HK_DECLARE_CLASS_ALLOCATOR(hkcdPlanarGeometryPlanesCollection);
    static const hkClass &staticClass();
    hkcdPlanarGeometryPlanesCollection(hkFinishLoadedObjectFlag);
    hkcdPlanarGeometryPlanesCollection(const hkcdPlanarGeometryPlanesCollection &);
    hkcdPlanarGeometryPlanesCollection(const hkAabb &, int);
    hkcdPlanarGeometryPlanesCollection();
    virtual ~hkcdPlanarGeometryPlanesCollection();
    void applyTransform(const hkQTransform &, int, bool, int, int);
    void computeMaxNumUsedBits(int &, int &) const;
    void append(const hkcdPlanarGeometryPlanesCollection &, hkArray<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkContainerHeapAllocator> *);
    void weldPlanes(hkArray<int, hkContainerHeapAllocator> *);
    void removePlanes(const hkBitField &, hkArray<int, hkContainerHeapAllocator> *);
    static hkcdPlanarGeometryPlanesCollection *createMergedCollection(const hkcdPlanarGeometryPlanesCollection *, const hkcdPlanarGeometryPlanesCollection *, hkArray<int, hkContainerHeapAllocator> *);
    static void computeMappingBetweenPlaneSets(const hkcdPlanarGeometryPlanesCollection *, const hkcdPlanarGeometryPlanesCollection *, hkArray<int, hkContainerHeapAllocator> &);
    void getPlane(hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkcdPlanarGeometryPrimitives::Plane &) const;
    hkcdPlanarGeometryPrimitives::Plane &accessPlane(hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>);
    hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> addPlane(const hkcdPlanarGeometryPrimitives::Plane &plane) {
        const hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> planeId(m_planes.getSize());
        m_planes.pushBack(plane);
        return planeId;
    }
    hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> allocPlane();
    int getNumPlanes() const { return m_planes.getSize(); }
    void clear();
    const hkcdPlanarGeometryPrimitives::Plane &getBoundaryPlane(Bounds) const;
    hkcdPlanarGeometryPredicates::OrientationCacheBase<12> *getOrientationCache() const;
    void clearCaches();
    void lock() const;
    void unlock() const;
    const hkVector4f &getPositionOffset() const { return m_offsetAndScale; }
    void setPositionOffset(const hkVector4f &offset) { m_offsetAndScale.setXYZ(offset); }
    const hkSimdFloat32 getPositionScale() const { return m_offsetAndScale.getComponent<3>(); }
    void setPositionScale(const hkSimdFloat32 &scale) { m_offsetAndScale.setW(scale); }
    // Positions have 32 bits after the offset and the scale.
    void convertWorldPosition(const hkVector4f &position, hkIntVector &fixedPosition) const {
        hkVector4f v;
        v.setSub(position, m_offsetAndScale);
        v.setMul(m_offsetAndScale.getComponent<3>(), v);
        fixedPosition.setConvertF32toU32(v);
    }
    void convertFixedPosition(const hkIntVector &fixedPosition, hkVector4f &position) const {
        hkSimdFloat32 invScale;
        invScale.setReciprocal<HK_ACC_FULL, HK_DIV_IGNORE>(m_offsetAndScale.getComponent<3>());
        hkVector4f v;
        fixedPosition.convertS32ToF32(v);
        v.mul(invScale);
        position.setAdd(v, m_offsetAndScale);
    }
    void convertWorldDirection(const hkVector4f &direction, hkIntVector &fixedDirection) const {
        hkVector4f v;
        v.setMul(m_offsetAndScale.getComponent<3>(), direction);
        fixedDirection.setConvertF32toS32(v);
    }
protected:
    void createBoundaryPlanes();
public:
    static const hkInternalClassMember Members[];
protected:
    hkVector4f m_offsetAndScale;
    hkArray<hkcdPlanarGeometryPrimitives::Plane, hkContainerHeapAllocator> m_planes;
    hkcdPlanarGeometryPredicates::OrientationCacheBase<12> *m_cache;
    hkCriticalSection *m_criticalAccess;
};
