#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/geometry/collide/datastructures/planar/predicates/hkcdplanargeometrypredicates.h"
#include "havok/source/common/base/container/array/hkarray.h"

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
template <class T, int U, class V> struct hkHandle;
namespace hkcdPlanarGeometryPrimitives { class PlaneIdDiscriminant; struct Plane; }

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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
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
    static hkcdPlanarGeometryPlanesCollection * createMergedCollection(const hkcdPlanarGeometryPlanesCollection *, const hkcdPlanarGeometryPlanesCollection *, hkArray<int, hkContainerHeapAllocator> *);
    static void computeMappingBetweenPlaneSets(const hkcdPlanarGeometryPlanesCollection *, const hkcdPlanarGeometryPlanesCollection *, hkArray<int, hkContainerHeapAllocator> &);
    void getPlane(hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkcdPlanarGeometryPrimitives::Plane &) const;
    hkcdPlanarGeometryPrimitives::Plane & accessPlane(hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>);
    hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> addPlane(const hkcdPlanarGeometryPrimitives::Plane &);
    hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> allocPlane();
    int getNumPlanes() const;
    void clear();
    const hkcdPlanarGeometryPrimitives::Plane & getBoundaryPlane(hkcdPlanarGeometryPlanesCollection::Bounds) const;
    hkcdPlanarGeometryPredicates::OrientationCacheBase<12> * getOrientationCache() const;
    void clearCaches();
    void lock() const;
    void unlock() const;
    const hkVector4f & getPositionOffset() const;
    void setPositionOffset(const hkVector4f &);
    const hkSimdFloat32 getPositionScale() const;
    void setPositionScale(const hkSimdFloat32 &);
    void convertWorldPosition(const hkVector4f &, hkIntVector &) const;
    void convertFixedPosition(const hkIntVector &, hkVector4f &) const;
    void convertWorldDirection(const hkVector4f &, hkIntVector &) const;
protected:
    void createBoundaryPlanes();
public:
    static const hkInternalClassMember Members[0];
protected:
    hkVector4f m_offsetAndScale;  // 0x10
    hkArray<hkcdPlanarGeometryPrimitives::Plane, hkContainerHeapAllocator> m_planes;  // 0x20
    hkcdPlanarGeometryPredicates::OrientationCacheBase<12> * m_cache;  // 0x30
    hkCriticalSection * m_criticalAccess;  // 0x38
};
