#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/collide/shape/heightfield/hkpheightfieldshape.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkTransformf;
class hkVector4fComparison;
class hkpCdBody;
class hkpRayHitCollector;
class hkpSampledHeightFieldBaseCinfo;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkcdRay;
struct hkpShapeRayCastInput;
struct hkpShapeRayCastOutput;

class hkpSampledHeightFieldShape : public hkpHeightFieldShape {
public:
    enum HeightFieldType {
        HEIGHTFIELD_STORAGE,
        HEIGHTFIELD_COMPRESSED,
        HEIGHTFIELD_USER,
        HEIGHTFIELD_MAX_ID,
    };
    struct AABBStackElement {
        hkAabb aabb;
        int level;
        int x;
        int z;
    };
    struct CoarseMinMaxLevel {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(CoarseMinMaxLevel);
        static const hkClass &staticClass();
        CoarseMinMaxLevel(const CoarseMinMaxLevel &);
        CoarseMinMaxLevel(hkFinishLoadedObjectFlag flag) : m_minMaxData(flag) {}
        CoarseMinMaxLevel();
        static const hkInternalClassMember Members[];
        hkArray<hkVector4f, hkContainerHeapAllocator> m_minMaxData;
        int m_xRes;
        int m_zRes;
    };
    typedef void (hkpSampledHeightFieldShape::*RayCastInternalFunc)(const hkpShapeRayCastInput &, const hkpCdBody &, hkpRayHitCollector &) const;
    typedef void (hkpSampledHeightFieldShape::*SphereCastInternalFunc)(const hkpHeightFieldShape::hkpSphereCastInput &, const hkpCdBody &, hkpRayHitCollector &) const;
    virtual void getCoarseMinMax(int, int, int, hkVector4f &, hkVector4f &) const;
    virtual float getHeightAtImpl(int, int) const;
    virtual hkBool getTriangleFlipImpl() const;
    HK_DECLARE_CLASS_ALLOCATOR(hkpSampledHeightFieldShape);
    static const hkClass &staticClass();
    hkpSampledHeightFieldShape(hkFinishLoadedObjectFlag);
    hkpSampledHeightFieldShape();
    hkpSampledHeightFieldShape(const hkpSampledHeightFieldBaseCinfo &, HeightFieldType);
    virtual ~hkpSampledHeightFieldShape();
    void getCinfo(hkpSampledHeightFieldBaseCinfo &) const;
    float getHeightAt(int, int) const;
    hkBool getTriangleFlip() const { return getTriangleFlipImpl(); }
    void buildCoarseMinMaxTree(int);
    void setMinMaxTreeCoarseness(int);
    virtual void getAabb(const hkTransformf &, float, hkAabb &) const;
    virtual void collideSpheres(const hkpHeightFieldShape::CollideSpheresInput &, hkVector4f *) const;
    virtual void castSphere(const hkpHeightFieldShape::hkpSphereCastInput &, const hkpCdBody &, hkpRayHitCollector &) const;
    virtual hkBool castRay(const hkpShapeRayCastInput &, hkpShapeRayCastOutput &) const;
    virtual void castRayWithCollector(const hkpShapeRayCastInput &, const hkpCdBody &, hkpRayHitCollector &) const;
    void castRayDefault(const hkpShapeRayCastInput &, const hkpCdBody &, hkpRayHitCollector &) const;
    void castRayDda(const hkpShapeRayCastInput &, const hkpCdBody &, hkpRayHitCollector &) const;
    void castRayCoarseTree(const hkpShapeRayCastInput &, const hkpCdBody &, hkpRayHitCollector &) const;
    void castSphereDefault(const hkpHeightFieldShape::hkpSphereCastInput &, const hkpCdBody &, hkpRayHitCollector &) const;
    void castSphereDda(const hkpHeightFieldShape::hkpSphereCastInput &, const hkpCdBody &, hkpRayHitCollector &) const;
    void castSphereCoarseTree(const hkpHeightFieldShape::hkpSphereCastInput &, const hkpCdBody &, hkpRayHitCollector &) const;
protected:
    void castRayDdaInternal(const hkpShapeRayCastInput &, const hkpCdBody &, hkBool, float, hkpRayHitCollector &) const;
    void castRayCoarseTreeInternal(const hkVector4f &, const hkVector4f &, const hkpCdBody &, hkpRayHitCollector &) const;
    void _getHeightAndNormalAt(int, int, float, float, hkVector4f &, float &, int &) const;
    void calcMinMax(int, int, int, float &, float &) const;
    void findStartCell(AABBStackElement &, const hkVector4f &, const hkVector4f &) const;
    void rayTriangleQuadCheck(const hkcdRay &, hkAabb &, int, int, const hkVector4fComparison &, const hkpCdBody &, hkpRayHitCollector &) const;
public:
    void getHeightAndNormalAt(int, int, float, float, hkVector4f &, float &, int &) const;
    static const hkInternalClassMember Members[];
    static void (hkpSampledHeightFieldShape::*s_rayCastFunc)(const hkpShapeRayCastInput &, const hkpCdBody &, hkpRayHitCollector &) const;
    static void (hkpSampledHeightFieldShape::*s_sphereCastFunc)(const hkpHeightFieldShape::hkpSphereCastInput &, const hkpCdBody &, hkpRayHitCollector &) const;
    hkArray<CoarseMinMaxLevel, hkContainerHeapAllocator> m_coarseTreeData;
    int m_coarseness;
    float m_raycastMinY;
    float m_raycastMaxY;
    int m_xRes;
    int m_zRes;
    float m_heightCenter;
    hkBool m_useProjectionBasedHeight;
    hkEnum<HeightFieldType, unsigned char> m_heightfieldType;
    hkVector4f m_intToFloatScale;
    hkVector4f m_floatToIntScale;
    hkVector4f m_floatToIntOffsetFloorCorrected;
    hkVector4f m_extents;
};
