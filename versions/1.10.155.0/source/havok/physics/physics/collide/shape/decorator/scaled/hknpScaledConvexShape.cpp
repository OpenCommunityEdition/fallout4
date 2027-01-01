#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <Windows.h>
#include <emmintrin.h>

// @f4 0x1416df470
// hknpScaledConvexShapeBase::hknpScaledConvexShapeBase   hknpscaledconvexshape.cpp:124
namespace f4m_1416df480 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void hknpDecoratorShape_ctor(ConstructedObject* object);

extern const char DAT_142dc1108;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* hknpScaledConvexShapeBase_ctor(ConstructedObject* object)
{
    hknpDecoratorShape_ctor(object);
    object->vtable = &DAT_142dc1108;
    return object;
}
}   // namespace f4m_1416df480

// @f4 0x1416df4a0
// hknpScaledConvexShapeBase::calcSize   hknpscaledconvexshape.cpp:130
namespace f4m_1416df4b0 {
struct Obj_1416df4b0
{
    int hknpScaledConvexShapeBase_calcSize();
};

int Obj_1416df4b0::hknpScaledConvexShapeBase_calcSize()
{
    return 0x60;
}
}   // namespace f4m_1416df4b0

// @f4 0x1416df620
// hknpScaledConvexShapeBase::getNumberOfSupportVertices   hknpscaledconvexshape.cpp:248
namespace f4m_1416df630 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
};


void hknpScaledConvexShapeBase_getNumberOfSupportVertices(Object* apArg1)
{
    apArg1->m30->vf8();
}
}   // namespace f4m_1416df630

// @f4 0x1416df640
// hknpScaledConvexShapeBase::getSupportVertices   hknpscaledconvexshape.cpp:254
namespace f4m_1416df650 {
class hkcdVertex : public hkVector4f
{
};

template <typename T>
class hkRelArray
{
public:
    const T* begin() const
    {
        return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset);
    }

    int getSize() const
    {
        return m_size;
    }

    hkUint16 m_size;
    hkUint16 m_offset;
};

class hknpShape : public hkReferencedObject
{
public:
    hkUint32 m_flags;
    hkUint8 m_type;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkUint8 m_pad17;
    hkReal m_convexRadius;
    hkUint32 m_pad1c;
    hkUint64 m_userData;
    hkUint64 m_properties;
};

class hknpConvexShape : public hknpShape
{
public:
    hkRelArray<hkcdVertex> m_vertices;
};

class hknpDecoratorShape : public hknpShape
{
public:
    const hknpShape* m_coreShape;
    hkUint64 m_pad38;
};

class hknpScaledConvexShapeBase : public hknpDecoratorShape
{
public:
    hkVector4f m_scale;
    hkVector4f m_translation;

    virtual hkcdVertex const* getSupportVertices(hkcdVertex* vertexBuffer, int bufferSize) const;
};

// src: PC_PDB_2019 0x1416df650
hkcdVertex const* hknpScaledConvexShapeBase::getSupportVertices(hkcdVertex* vertexBuffer, int bufferSize) const
{
    const hknpConvexShape* child = static_cast<const hknpConvexShape*>(m_coreShape);
    const hkcdVertex* src = child->m_vertices.begin();
    int numVertices = child->m_vertices.getSize();
    hkcdVertex* __restrict dst = vertexBuffer;

    for (int i = 0; i < numVertices; ++i)
    {
        hkVector4f t = src[i];
        hkVector4f v = m_scale;
        v.mul(t);
        v.add(m_translation);
        dst[i].setXYZ_W(v, t);
    }
    return vertexBuffer;
}
}   // namespace f4m_1416df650

// @f4 0x1416dfac0
// hknpScaledConvexShapeBase::getNumberOfFaces   hknpscaledconvexshape.cpp:585
namespace f4m_1416dfad0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
};


void hknpScaledConvexShapeBase_getNumberOfFaces(Object* apArg1)
{
    apArg1->m30->vf12();
}
}   // namespace f4m_1416dfad0

// @f4 0x1416dfae0
// hknpScaledConvexShapeBase::getFaceVertices   hknpscaledconvexshape.cpp:190
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_1416dfaf0 {
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class hkcdVertex : public hkVector4f {};
class hknpShapeSignals;
struct hknpShapeType {
    enum Enum : int;
};

class hknpShape : public hkReferencedObject
{
public:
    virtual ~hknpShape();
    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabb) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const hkcdVertex* getSupportVertices(hkcdVertex* vertices, int capacity) const;
    virtual void getSupportingVertex(const hkVector4f& direction, hkcdVertex* vertex) const;
    virtual void convertVertexIdsToVertices(const hkUint8* ids, int count, hkcdVertex* vertices) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int index, hkVector4f& plane, int& minHalfAngle) const;
    virtual int getFaceVertices(int index, hkVector4f& plane, hkcdVertex* const vertices) const;

private:
    hkUint8 m_shapeState[0x20];
};

class hknpDecoratorShape : public hknpShape
{
protected:
    const hknpShape* m_childShape;
};

class hknpScaledConvexShapeBase : public hknpDecoratorShape
{
public:
    virtual int getFaceVertices(int index, hkVector4f& plane, hkcdVertex* const vertices) const;

private:
    hkVector4f m_scale;
    hkVector4f m_translation;
};

// src: PC_PDB_2019 0x1416dfaf0
int hknpScaledConvexShapeBase::getFaceVertices(int index, hkVector4f& planeOut, hkcdVertex* const vertices) const
{
    const int numVertices = m_childShape->getFaceVertices(index, planeOut, vertices);
    hkVector4f plane = planeOut;
    for (int i = 0; i < numVertices; ++i) {
        hkcdVertex& vertex = vertices[i];
        hkVector4f scaled;
        scaled.setAddMul(m_translation, m_scale, vertex);
        vertex.setXYZ_W(scaled, vertex);
    }

    if (m_scale.getInt24W()) {
        hkVector4f scaledPlane;
        scaledPlane.setMul(m_scale.getComponent<0>(), plane);
        plane.setXYZ_W(plane, scaledPlane);
    } else {
        hkVector4f inverseScale;
        inverseScale.setReciprocal(m_scale);
        const hkSimdFloat32 distance = plane.getComponent<3>();
        plane.mul(inverseScale);
        const hkSimdFloat32 inverseLength = plane.lengthInverse<3, HK_ACC_MID, HK_SQRT_IGNORE>();
        plane.setXYZ_W(plane, distance);
        plane.mul(inverseLength);
    }
    const hkSimdFloat32 translatedDistance = plane.getComponent<3>() - m_translation.dot<3>(plane);
    plane.setXYZ_W(plane, translatedDistance);
    planeOut = plane;
    return numVertices;
}
}   // namespace f4m_1416dfaf0
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x1416e0040
// hknpScaledConvexShapeBase::calcMinAngleBetweenFaces   hknpscaledconvexshape.cpp:243
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1416e0050 {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class hknpShapeSignals;
class hkcdVertex;
struct hknpShapeType
{
    enum Enum { INVALID };
};

namespace hkcdGsk
{
struct Cache;
}

class hknpShape : public hkReferencedObject
{
public:
    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabb) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const hkcdVertex* getSupportVertices(hkcdVertex* vertices, int capacity) const;
    virtual void getSupportingVertex(hkVector4fParameter direction, hkcdVertex* vertex) const;
    virtual void convertVertexIdsToVertices(const hkUint8* ids, int count, hkcdVertex* vertices) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int index, hkVector4f& plane, int& minHalfAngle) const;
    virtual int getFaceVertices(int index, hkVector4f& plane, hkcdVertex* vertices) const;
    virtual int getSupportingFace(hkVector4fParameter surfacePoint, hkVector4fParameter direction,
                                  const hkcdGsk::Cache* cache, bool useB, unsigned int previousFace,
                                  hkVector4f& plane, int& minHalfAngle) const;
    virtual hkReal calcMinAngleBetweenFaces() const;

private:
    hkUint8 m_shapeState[0x20];
};

class hknpDecoratorShape : public hknpShape
{
protected:
    const hknpShape* m_childShape;
};

class hknpScaledConvexShapeBase : public hknpDecoratorShape
{
public:
    virtual hkReal calcMinAngleBetweenFaces() const;

private:
    hkVector4f m_scale;
};

// src: PC_PDB_2019 0x1416e0050
hkReal hknpScaledConvexShapeBase::calcMinAngleBetweenFaces() const
{
    const hkReal childAngle = m_childShape->calcMinAngleBetweenFaces();
    hkVector4f scale = m_scale;
    scale.normalize<3>();
    scale.setAbs(scale);
    return scale.horizontalMin<3>().getReal() * childAngle;
}
}   // namespace f4m_1416e0050
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1416e00f0
// hknpScaledConvexShapeBase::getLeafShapes   hknpscaledconvexshape.cpp:162
namespace f4m_1416e0100 {
// src: PC_PDB_2019 0x1416e0100

// Collects the leaf shapes a shape hands out. Only the flag word and the
// object the collector was started on are written here.
struct hknpShapeCollector
{
    unsigned char m_reserved00[0x50];
    unsigned int  m_flags;     // 0x50
    const void*   m_shape;     // 0x58
};

class hknpScaledConvexShapeBase
{
public:
    virtual int getLeafShapes(const int* shapes, int numShapes, hknpShapeCollector* collector) const;
};

int hknpScaledConvexShapeBase::getLeafShapes(const int* shapes, int numShapes,
                                             hknpShapeCollector* collector) const
{
    collector->m_flags &= ~8u;
    collector->m_shape = this;
    return 1;
}
}   // namespace f4m_1416e0100

// @f4 0x1416e24b0
// hknpScaledConvexShapeBase::queryPointImpl   hknpscaledconvexshape.cpp:533
namespace f4m_1416e24c0 {
// src: PC_PDB_2019 0x1416e24c0

// The shape query types are not part of the shared headers, so only what this forwarder needs is
// declared here.

struct hknpCollisionQueryContext
{
};

struct hknpPointQuery
{
};

struct hknpQueryFilterData
{
};

struct hknpShapeQueryInfo
{
};

class hknpCollisionQueryCollector
{
};

class hknpShape
{
public:
    virtual ~hknpShape();
};

class hknpShapeUtil
{
public:
    static void queryPointUsingSphereShape(hknpCollisionQueryContext* context, const hknpPointQuery& query,
                                           const hknpShape* shape, const hknpQueryFilterData& filterData,
                                           const hknpShapeQueryInfo& queryInfo,
                                           hknpCollisionQueryCollector* collector);
};

class hknpScaledConvexShapeBase : public hknpShape
{
public:
    virtual void queryPointImpl(hknpCollisionQueryContext* context, const hknpPointQuery& query,
                                const hknpQueryFilterData& filterData, const hknpShapeQueryInfo& queryInfo,
                                hknpCollisionQueryCollector* collector) const;
};

void hknpScaledConvexShapeBase::queryPointImpl(hknpCollisionQueryContext* context, const hknpPointQuery& query,
                                               const hknpQueryFilterData& filterData,
                                               const hknpShapeQueryInfo& queryInfo,
                                               hknpCollisionQueryCollector* collector) const
{
    hknpShapeUtil::queryPointUsingSphereShape(context, query, this, filterData, queryInfo, collector);
}
}   // namespace f4m_1416e24c0

// @f4 0x1416e24d0
// hknpScaledConvexShapeBase::queryAabbImpl   hknpscaledconvexshape.cpp:292
namespace f4m_1416e24e0 {
struct hknpCollisionQuery_1416e24e0 { unsigned char pad[0x20]; };
struct hknpAabbQuery_1416e24e0 : hknpCollisionQuery_1416e24e0 { hkAabb m_aabb; };
struct hknpShapeQueryInfo_1416e24e0 { unsigned char pad[0x18]; unsigned int m_key; };
struct hknpQueryFilterData_1416e24e0 {
    hkUint16 m_materialId;
    unsigned char pad02[2];
    hkUint32 m_collisionFilterInfo;
    hkUint64 m_userData;
};
struct hknpCollisionQueryContext_1416e24e0 { void* m_dispatcher; };

struct FilterInput_1416e24e0 {
    hkUint16 m_materialId;
    unsigned char pad02[2];
    hkUint32 m_collisionFilterInfo;
    hkUint64 m_userData;
    hkUint64 m_body;
    hkUint64 m_rootShape;
    hkUint64 m_parentShape;
    hkUint32 m_shapeKeyPath;
    unsigned char pad2c[4];
    const void* m_shape;
};

struct Dispatcher_1416e24e0 {
    virtual void d0() {}
    virtual void d1() {}
    virtual void d2() {}
    virtual void d3() {}
    virtual void d4() {}
    virtual bool queryAabb(unsigned int type, bool aabbOnly,
        const FilterInput_1416e24e0& queryInput, const FilterInput_1416e24e0& targetInput) { return false; }
};
struct ShapeBase_1416e24e0 {
    virtual void s0() {}
    virtual void s1() {}
    virtual void s2() {}
    virtual void s3() {}
    virtual void s4() {}
    virtual void s5() {}
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const {}
    virtual void s7() {}
    virtual void s8() {}
};

struct hknpScaledConvexShapeBase : ShapeBase_1416e24e0 {
    virtual void queryAabbImpl(hknpCollisionQueryContext_1416e24e0* queryContext,
        const hknpAabbQuery_1416e24e0& query, const hknpShapeQueryInfo_1416e24e0& queryShapeInfo,
        const hknpQueryFilterData_1416e24e0& targetShapeFilterData,
        const hknpShapeQueryInfo_1416e24e0& targetShapeInfo,
        hkArray<hkUint32, hkContainerHeapAllocator>* hits, hkAabb* nmpInOut) const;
};

extern hkTransformf DAT_143828620;
extern "C" void hknpQueryAabbNmpUtil_checkOverlapWithNmp(const hkAabb&, const hkAabb&, hkAabb*);

// src: PC_PDB_2019 0x1416e24e0
void hknpScaledConvexShapeBase::queryAabbImpl(hknpCollisionQueryContext_1416e24e0* queryContext,
    const hknpAabbQuery_1416e24e0& query, const hknpShapeQueryInfo_1416e24e0& queryShapeInfo,
    const hknpQueryFilterData_1416e24e0& targetShapeFilterData,
    const hknpShapeQueryInfo_1416e24e0& targetShapeInfo,
    hkArray<hkUint32, hkContainerHeapAllocator>* hits, hkAabb* nmpInOut) const
{
    FilterInput_1416e24e0 targetSide;
    FilterInput_1416e24e0 querySide;
    hkAabb targetAabb;
    calcAabb(DAT_143828620, targetAabb);

    if (!targetAabb.overlaps(query.m_aabb))
    {
        if (nmpInOut) hknpQueryAabbNmpUtil_checkOverlapWithNmp(query.m_aabb, targetAabb, nmpInOut);
        return;
    }

    Dispatcher_1416e24e0* dispatcher = *(Dispatcher_1416e24e0**)&query;
    if (!dispatcher) goto appendHit;

    querySide.m_materialId = *(const hkUint16*)((const char*)&query + 8);
    querySide.m_collisionFilterInfo = *(const hkUint32*)((const char*)&query + 0xc);
    querySide.m_userData = *(const hkUint64*)((const char*)&query + 0x10);
    querySide.m_body = *(const hkUint64*)&queryShapeInfo;
    querySide.m_rootShape = *(const hkUint64*)((const char*)&queryShapeInfo + 8);
    querySide.m_parentShape = *(const hkUint64*)((const char*)&queryShapeInfo + 0x10);
    querySide.m_shapeKeyPath = *(const hkUint32*)((const char*)&queryShapeInfo + 0x18);
    querySide.m_shape = 0;

    targetSide.m_materialId = targetShapeFilterData.m_materialId;
    targetSide.m_collisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
    targetSide.m_userData = targetShapeFilterData.m_userData;
    targetSide.m_body = *(const hkUint64*)&targetShapeInfo;
    targetSide.m_rootShape = *(const hkUint64*)((const char*)&targetShapeInfo + 8);
    targetSide.m_parentShape = *(const hkUint64*)((const char*)&targetShapeInfo + 0x10);
    targetSide.m_shapeKeyPath = *(const hkUint32*)((const char*)&targetShapeInfo + 0x18);
    targetSide.m_shape = this;

    if (!dispatcher->queryAabb(5, true, querySide, targetSide))
        return;

appendHit:
    hkUint32 key = targetShapeInfo.m_key;
    hits->pushBack(key);
}
}   // namespace f4m_1416e24e0

// @f4 0x1416e2690
// hknpScaledConvexShapeBase::queryAabbImpl   hknpscaledconvexshape.cpp:341
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1416e26a0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpBodyId
{
    __forceinline hknpBodyId() {}
    __forceinline explicit hknpBodyId(hkUint32 v) : m_serialAndIndex(v) {}
    static __forceinline hknpBodyId invalid() { return hknpBodyId(0x7fffffff); }
    hkUint32 m_serialAndIndex;
};

struct hknpMaterialId
{
    unsigned short m_value;
};

struct hknpShapeKeyPath
{
    hkUint32 m_key;
    int m_size;
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

class hknpBody
{
public:
    hkTransformf m_transform;
    hkVector4f m_unknown40;
    hkVector4f m_unknown50;
    hknpBodyId m_id;
};

class hknpShape;
class hknpShapeKeyMask;

struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<hkUint32> m_shapeIsScaled;
    hkPadSpu<hkUint32> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryType
{
    enum Enum { QUERY_AABB = 5 };
};

class hknpCollisionFilter
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };
    virtual ~hknpCollisionFilter();
    virtual void unknown08();
    virtual void unknown10();
    virtual void unknown18();
    virtual void unknown20();
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
                                    const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

struct hknpCollisionQuery
{
    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUint64 m_unknown18;
};

struct hknpAabbQuery : public hknpCollisionQuery
{
    hkAabb m_aabb;
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
        hkPadSpu<hkUint64> m_shapeUserData;
    };
    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hkUint64 m_queryType;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void unknown08();
    virtual void unknown10();
    virtual void addHit(const hknpCollisionResult& hit);
};

struct hknpCollisionQueryContext;

class hknpShape
{
public:
    virtual ~hknpShape();
    virtual void unknown08();
    virtual void unknown10();
    virtual void unknown18();
    virtual void unknown20();
    virtual void unknown28();
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;
    void* m_unknown08;
    void* m_unknown10;
    void* m_unknown18;
    void* m_unknown20;
    void* m_unknown28;
};

extern unsigned char DAT_143828620[];
extern "C" void hknpQueryAabbNmpUtil_checkOverlapWithNmp(const hkAabb&, const hkAabb&, hkAabb*);

static __forceinline void FUN_1416e26a0_addHit(const hknpAabbQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
                                               const hknpQueryFilterData& targetShapeFilterData,
                                               const hknpShapeQueryInfo& targetShapeInfo,
                                               hknpCollisionQueryCollector* collector)
{
    const hkUint32 targetShapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
    const hknpBody* targetBody = targetShapeInfo.m_body;
    hknpCollisionResult hit;
    hit.m_position.setZero();
    hit.m_normal.setZero();
    hit.m_fraction = 3.40282e+38f;
    hit.m_queryBodyInfo.m_shapeKey = 0xffffffff;
    hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
    hit.m_queryBodyInfo.m_bodyId = queryShapeInfo.m_body ? queryShapeInfo.m_body->m_id : hknpBodyId::invalid();
    hit.m_queryBodyInfo.m_shapeMaterialId = query.m_filterData.m_materialId;
    hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
    hit.m_queryBodyInfo.m_shapeUserData = query.m_filterData.m_userData;
    hit.m_hitBodyInfo.m_bodyId = targetBody ? targetBody->m_id : hknpBodyId::invalid();
    hit.m_hitBodyInfo.m_shapeKey = targetShapeKey;
    hit.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
    hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
    hit.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;

    collector->addHit(hit);
}

void hknpScaledConvexShapeBase_queryAabbImpl(hknpShape* apThis, hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
                   const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
                   const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector, hkAabb* nmpInOut)
{
    hkAabb targetAabb;
    apThis->calcAabb(hkTransformf::getIdentity(), targetAabb);

    if (!targetAabb.overlaps(query.m_aabb))
    {
        if (nmpInOut)
        {
            hknpQueryAabbNmpUtil_checkOverlapWithNmp(query.m_aabb, targetAabb, nmpInOut);
        }
        return;
    }

    if (query.m_filter)
    {
        hknpCollisionFilter::FilterInput shapeFilterInputA;
        shapeFilterInputA.m_filterData.m_materialId = query.m_filterData.m_materialId;
        shapeFilterInputA.m_filterData.m_collisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
        shapeFilterInputA.m_filterData.m_userData = query.m_filterData.m_userData;
        shapeFilterInputA.m_body = queryShapeInfo.m_body;
        shapeFilterInputA.m_rootShape = queryShapeInfo.m_rootShape;
        shapeFilterInputA.m_parentShape = queryShapeInfo.m_parentShape;
        shapeFilterInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        shapeFilterInputA.m_shape = 0;

        hknpCollisionFilter::FilterInput shapeFilterInputB;
        shapeFilterInputB.m_filterData.m_materialId = targetShapeFilterData.m_materialId;
        shapeFilterInputB.m_filterData.m_collisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
        shapeFilterInputB.m_filterData.m_userData = targetShapeFilterData.m_userData;
        shapeFilterInputB.m_body = targetShapeInfo.m_body;
        shapeFilterInputB.m_rootShape = targetShapeInfo.m_rootShape;
        shapeFilterInputB.m_parentShape = targetShapeInfo.m_parentShape;
        shapeFilterInputB.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        shapeFilterInputB.m_shape = apThis;

        if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true, shapeFilterInputA, shapeFilterInputB))
        {
            return;
        }
    }

    FUN_1416e26a0_addHit(query, queryShapeInfo, targetShapeFilterData, targetShapeInfo, collector);
}
}   // namespace f4m_1416e26a0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416e2890
// hknpScaledConvexShapeBase::buildMassProperties   hknpscaledconvexshape.cpp:593
#pragma push_macro("g_vectorfConstants")
namespace f4m_1416e28a0 {
#define g_vectorfConstants g_vectorfConstants_f

struct hkDiagonalizedMassProperties;
class hkRefCountedProperties;
class hknpShapeSignals;
struct hknpShapeType { enum Enum : int; };
class hkcdVertex : public hkVector4f {};

class hknpShape : public hkReferencedObject {
public:
    struct MassConfig {
        enum Quality { QUALITY_LOW, QUALITY_MEDIUM, QUALITY_HIGH };
        Quality m_quality;
        hkReal m_massOrNegativeDensity;
        hkReal m_inertiaFactor;
    };

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabb) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const hkcdVertex* getSupportVertices(hkcdVertex* vertices, int capacity) const;
    virtual void buildMassProperties(const MassConfig& config, hkDiagonalizedMassProperties& massProperties) const;

protected:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUlong m_userData;
    hkRefCountedProperties* m_properties;
    hkUint8 m_shapeState[8];
};

class hknpConvexShape : public hknpShape {};
class hknpDecoratorShape : public hknpShape {
protected:
    const hknpShape* m_childShape;
};

class hknpScaledConvexShapeBase : public hknpDecoratorShape {
public:
    virtual void buildMassProperties(const MassConfig& config, hkDiagonalizedMassProperties& massProperties) const;
};

struct hknpConvexShapeUtil {
    static int getNumberOfUniqueVertices(const hknpConvexShape* shape);
};

struct hknpShapeUtil {
    static hkResult buildHullMassProperties(const hknpShape::MassConfig& config, const hkVector4f* vertices,
                                            int numVertices, hkReal radius, hkDiagonalizedMassProperties& massProperties);
    static hkResult buildAabbMassProperties(const hknpShape::MassConfig& config, const hkAabb& aabb,
                                            hkDiagonalizedMassProperties& massProperties);
};

// src: PC_PDB_2019 0x1416e28a0
void hknpScaledConvexShapeBase::buildMassProperties(const MassConfig& config,
                                                    hkDiagonalizedMassProperties& massProperties) const
{
    const hknpConvexShape* child = static_cast<const hknpConvexShape*>(m_childShape);
    const int capacity = getNumberOfSupportVertices();
    hkcdVertex* buffer = hkAllocateStack<hkcdVertex>(capacity);
    const hkcdVertex* vertices = getSupportVertices(buffer, getNumberOfSupportVertices());
    const int numVertices = hknpConvexShapeUtil::getNumberOfUniqueVertices(child);
    hkAabb aabb;
    if (config.m_quality == MassConfig::QUALITY_HIGH) {
        hknpShapeUtil::buildHullMassProperties(config, vertices, numVertices, m_convexRadius, massProperties);
    } else {
        aabb.setEmpty();
        for (int i = 0; i < numVertices; ++i) {
            aabb.includePoint(buffer[i]);
        }
        hkSimdFloat32 radius;
        radius.setFromFloat(m_convexRadius);
        aabb.expandBy(radius);
        hknpShapeUtil::buildAabbMassProperties(config, aabb, massProperties);
    }
    hkDeallocateStack(buffer, capacity);
}
}   // namespace f4m_1416e28a0
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1416e2a30
// hknpScaledConvexShapeBase::buildSurfaceGeometry   hknpscaledconvexshape.cpp:625
namespace f4m_1416e2a40 {
struct BuildConfig {
    unsigned int flags;
};

struct Geometry {
    unsigned int version;
};

struct SurfaceShape {
    unsigned int unused;
};

extern int hknpShapeUtil_createConvexHullGeometry(const BuildConfig* config, const SurfaceShape* shape,
                         unsigned int version, unsigned int extra, int sentinel);

// src: PC_PDB_2019 0x1416e2a40
BuildConfig* hknpScaledConvexShapeBase_buildSurfaceGeometry(SurfaceShape* self, const BuildConfig* config,
                           const Geometry* geometryOut, unsigned int extra)
{
    hknpShapeUtil_createConvexHullGeometry(config, self, geometryOut->version, extra, 0xffff);
    return (BuildConfig*)config;
}
}   // namespace f4m_1416e2a40

// @f4 0x1416e2a60
// hknpScaledConvexShape::hknpScaledConvexShape   hknpscaledconvexshape.cpp:633
namespace f4m_1416e2a70 {
class hkVector4f
{
public:
    __m128 m_quad;
};

class hknpShape
{
public:
    enum ScaleMode
    {
        SCALE_MODE_UNKNOWN = 0
    };
};

class hknpConvexShape
{
public:
    virtual ~hknpConvexShape();
    union
    {
        volatile long m_memSizeAndRefCount;
        struct
        {
            uint16_t m_refCount;
            uint16_t m_memSize;
        };
    };

    void addReference()
    {
        if (m_memSize != 0)
        {
            long oldValue;
            long newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }
};

class hknpShapeSignals
{
public:
    void* m_first;
    void* m_second;

    hknpShapeSignals() : m_first(0), m_second(0) {}
};

class hknpScaledConvexShapeBase
{
public:
    virtual ~hknpScaledConvexShapeBase();
    hknpScaledConvexShapeBase(const hknpConvexShape* childShape, const hkVector4f& scale, hknpShape::ScaleMode mode);

    int64_t unk08;
    int64_t unk10;
    int64_t unk18;
    int64_t unk20;
    int64_t unk28;
    hknpConvexShape* m_childShape;
    int64_t unk38;
    int64_t unk40;
    int64_t unk48;
    int64_t unk50;
    int64_t unk58;
};

class hknpScaledConvexShape : public hknpScaledConvexShapeBase
{
public:
    hknpScaledConvexShape(const hknpConvexShape* childShape, const hkVector4f& scale, hknpShape::ScaleMode mode);

    hknpShapeSignals m_mutationSignals;
};

// src: PC_PDB_2019 0x1416e2a70
hknpScaledConvexShape::hknpScaledConvexShape(const hknpConvexShape* childShape, const hkVector4f& scale, hknpShape::ScaleMode mode)
    : hknpScaledConvexShapeBase(childShape, scale, mode)
    , m_mutationSignals()
{
    m_childShape->addReference();
}
}   // namespace f4m_1416e2a70

// @f4 0x1416e2ac0
// hknpScaledConvexShape::hknpScaledConvexShape   hknpscaledconvexshape.cpp:639
namespace f4m_1416e2ad0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x58];
    void* m60; // +0x60
    void* m68; // +0x68
};

extern unsigned char DAT_142dc1208[];
void hknpScaledConvexShapeBase_ctor(void*);

void* hknpScaledConvexShape_ctor(Object* apArg1)
{
    hknpScaledConvexShapeBase_ctor(apArg1);
    apArg1->m0 = DAT_142dc1208;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    return apArg1;
}
}   // namespace f4m_1416e2ad0

// @f4 0x1416e2b00
// hknpScaledConvexShape::getMutationSignals   hknpscaledconvexshape.cpp:643
namespace f4m_1416e2b10 {
// src: PC_PDB_2019 0x1416e2b10
class hknpShapeSignals;
class hknpScaledConvexShape {
public:
    virtual class hknpShapeSignals * getMutationSignals();
};

class hknpShapeSignals * hknpScaledConvexShape::getMutationSignals()
{
    return reinterpret_cast<class hknpShapeSignals *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x60);
}
}   // namespace f4m_1416e2b10

// @f4 0x1416e2b90
// hkcdPointSegmentDistanceSquared   hkcddistancepointline.inl:37
namespace f4m_1416e2ba0 {
// Same point-segment projection as the verified Havok twin.
hkSimdFloat32 hkcdPointSegmentDistanceSquared_f(hkVector4fParameter point, hkVector4fParameter lineStart,
    hkVector4fParameter lineEnd, hkVector4f* projectionOut)
{
    hkVector4f projectionOnLine;
    projectionOnLine.setSub(lineStart, lineEnd);
    hkVector4f delta;
    delta.setSub(lineStart, point);

    hkSimdFloat32 fraction = delta.dot<3>(projectionOnLine) / projectionOnLine.lengthSquared<3>();
    fraction.setClampedZeroOne(fraction);

    hkVector4f projection;
    projection.setSubMul(delta, projectionOnLine, fraction);

    hkSimdFloat32 distSq = projection.lengthSquared<3>();
    if (projectionOut)
    {
        hkVector4f closest;
        closest.setAdd(point, projection);
        projectionOut->setXYZ_W(closest, fraction);
    }
    return distSq;
}
}   // namespace f4m_1416e2ba0

// @f4 0x1416e2c80
// `anonymous namespace'::_boundMinAngle   hknpscaledconvexshape.cpp:103
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1416e2c90 {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

namespace {
// src: PC_PDB_2019 0x1416e2c90
float _boundMinAngle(const hkVector4f& scale, float minAngle)
{
	hkVector4f dir = scale;
	dir.normalize<3>();
	dir.setAbs(dir);
	return dir.horizontalMin<3>().getReal() * minAngle;
}
}
}   // namespace f4m_1416e2c90
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1416e2d80
// hkLocalBuffer<hkcdVertex>::hkLocalBuffer<hkcdVertex>   hklocalbuffer.h:69
namespace f4m_1416e2d90 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

// The per-thread stack allocator: blocks are carved off the current slab in order.
class hkLifoAllocator {
public:
    void* fastBlockAlloc(int numBytesIn)
    {
        int numBytes = (numBytesIn + 127) & ~127;
        void* ret = m_cur;
        void* nextPtr = static_cast<char*>(ret) + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }

protected:
    void* allocateFromNewSlab(int numBytes);

    void* m_vtable;
    void* m_slabAllocator;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
};

class hkMemoryRouter {
public:
    hkLifoAllocator& stack() { return m_stack; }

    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }

    hkLifoAllocator m_stack;

    // s_memoryRouter: the thread-local slot that holds each thread's router
    static unsigned long hkMemoryRouter_s_memoryRouter;
};

template <typename TYPE>
inline TYPE* hkAllocateStack(int n, const char* what)
{
    return static_cast<TYPE*>(hkMemoryRouter::getInstance().stack().fastBlockAlloc(n * int(sizeof(TYPE))));
}

struct hkcdVertex {
    float m_quad[4];
};

template <typename T>
class hkFixedArray {
public:
    hkFixedArray(T* data, int size) : m_data(data), m_size(size) {}

    T* m_data;
    int m_size;
};

// A scratch array on the thread's stack allocator.
template <typename T>
class hkLocalBuffer : public hkFixedArray<T> {
public:
    hkLocalBuffer(int capacity, const char* what = 0);
};

// src: PC_PDB_2019 0x1416e2d90
template <typename T>
hkLocalBuffer<T>::hkLocalBuffer(int capacity, const char* what)
    : hkFixedArray<T>(hkAllocateStack<T>(capacity, what), capacity)
{
}

template hkLocalBuffer<hkcdVertex>::hkLocalBuffer(int capacity, const char* what);
}   // namespace f4m_1416e2d90

// @f4 0x1416e2e60
// hkInplaceArray<hkVector4f,64,hkContainerHeapAllocator>::~hkInplaceArray<hkVector4f,64,hkContainerHeapAllocator>   hkarray.h:389
namespace f4m_1416e2e70 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkVector4f { public: __m128 m_quad; };
template <typename T, int N, typename Allocator>
class hkInplaceArray : public hkArray<T, Allocator> {
public:
    ~hkInplaceArray();
    T m_storage[N];
};

// src: PC_PDB_2019 0x1416e2e70
template <>
hkInplaceArray<hkVector4f, 64, hkContainerHeapAllocator>::~hkInplaceArray() {
}
}   // namespace f4m_1416e2e70

// @f4 0x1416e2ec0
// hkLocalBuffer<hkcdVertex>::~hkLocalBuffer<hkcdVertex>   hklocalbuffer.h:76
namespace f4m_1416e2ed0 {
extern DWORD hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator
{
public:
    class Implementation;
    Implementation* m_impl;
    void* m_slabAllocator;
    int m_slabSize;
    char* m_cur;
    char* m_end;
    char* m_firstNonLifoEnd;

protected:
    void slowBlockFree(void* p, int numBytes);

public:
    void blockFree(void* p, int numBytes)
    {
        int alignedSize = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize &&
            static_cast<char*>(p) + alignedSize == m_cur &&
            m_firstNonLifoEnd != p)
            m_cur = static_cast<char*>(p);
        else
            slowBlockFree(p, alignedSize);
    }
};

template <typename T>
class hkFixedArray
{
protected:
    T* m_data;
    int m_size;
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    ~hkLocalBuffer();
};
class hkcdVertex { float m_position[4]; };

// src: PC_PDB_2019 0x1416e2ed0
template <>
hkLocalBuffer<hkcdVertex>::~hkLocalBuffer()
{
    int numBytes = (m_size * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkcdVertex* p = m_data;
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator->blockFree(p, numBytes);
}
}   // namespace f4m_1416e2ed0

// @f4 0x1416e2f40
// hknpScaledConvexShape::operator delete   hknpscaledconvexshape.h:147
namespace f4m_1416e2f50 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hknpScaledConvexShape_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1416e2f50

// @f4 0x1416e2f90
// hknpScaledConvexShapeBase::operator delete   hknpscaledconvexshape.h:35
namespace f4m_1416e2fa0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hknpScaledConvexShapeBase_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1416e2fa0

// @f4 0x1416e2fe0
// `anonymous namespace'::hknpScaledConvexShapeScaleAndTransformCollector::operator delete   hknpscaledconvexshape.cpp:32
namespace f4m_1416e2ff0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hknpScaledConvexShapeScaleAndTransformCollector_op_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x60));
  }
  return;
}
}   // namespace f4m_1416e2ff0

// @f4 0x1416e3050
// hknpScaledConvexShape::`scalar deleting destructor'
namespace f4m_1416e3060 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpScaledConvexShape_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1416e3060(hkObj* self, uint32_t flags) {
    hknpScaledConvexShape_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x70 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1416e3060

// @f4 0x1416e30b0
// hknpScaledConvexShapeBase::`scalar deleting destructor'
namespace f4m_1416e30c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpShape_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1416e30c0(hkObj* self, uint32_t flags) {
    hknpShape_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x60 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1416e30c0

// @f4 0x1416e3110
// `anonymous namespace'::hknpScaledConvexShapeScaleAndTransformCollector::`scalar deleting destructor'
namespace f4m_1416e3120 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142c4a7c0[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpScaledConvexShapeScaleAndTransformCollector_scalar_deleting_destructor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142c4a7c0);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x60));
  }
  return argument1;
}
}   // namespace f4m_1416e3120

// @f4 0x1416e3280
// hkAabbUtil::calcAabb   hkaabbutil.inl:67
namespace f4m_1416e3290 {
class hkVector4f
{
public:
    // (Havok declares these HK_FORCE_INLINE.)
    template<int I>
    __forceinline void setBroadcast(const hkVector4f& v) { m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I)); }
    __forceinline void mul(const hkVector4f& a) { m_quad = _mm_mul_ps(m_quad, a.m_quad); }
    __forceinline void setAbs(const hkVector4f& v) { m_quad = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(v.m_quad), 1), 1)); }
    __forceinline void setAdd(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_add_ps(a.m_quad, b.m_quad); }
    __forceinline void add(const hkVector4f& a) { m_quad = _mm_add_ps(m_quad, a.m_quad); }
    __forceinline void setNeg4(const hkVector4f& v)
    {
        __m128i mask = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1);
        mask = _mm_shuffle_epi32(mask, 0);
        m_quad = _mm_xor_ps(_mm_castsi128_ps(mask), v.m_quad);
    }

    __m128 m_quad;
};

class hkMatrix3f
{
public:
    template<int I>
    const hkVector4f& getColumn() const { return (&m_col0)[I]; }

    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkRotationf : public hkMatrix3f
{
};

class hkTransformf
{
public:
    template<int I>
    const hkVector4f& getColumn() const { return I < 3 ? m_rotation.getColumn<I>() : m_translation; }
    const hkVector4f& getTranslation() const { return m_translation; }

    hkRotationf m_rotation;
    hkVector4f m_translation;
};

class hkAabb
{
public:
    hkVector4f m_min;
    hkVector4f m_max;
};

namespace hkAabbUtil
{
    void calcAabb(const hkTransformf& localToWorld, const hkVector4f& halfExtents, const hkVector4f& center, hkAabb& aabbOut);
}

// World AABB of a box with the given local center and half extents.
// src: PC_PDB_2019 0x1416e3290
void hkAabbUtil::calcAabb(const hkTransformf& localToWorld, const hkVector4f& halfExtents, const hkVector4f& center, hkAabb& aabbOut)
{
    hkVector4f he0; he0.setBroadcast<0>(halfExtents);
    hkVector4f he1; he1.setBroadcast<1>(halfExtents);
    hkVector4f he2; he2.setBroadcast<2>(halfExtents);
    he0.mul(localToWorld.m_rotation.getColumn<0>());
    he1.mul(localToWorld.m_rotation.getColumn<1>());
    he2.mul(localToWorld.m_rotation.getColumn<2>());
    he0.setAbs(he0);
    he1.setAbs(he1);
    he2.setAbs(he2);
    hkVector4f max; max.setAdd(he0, he1);
    max.add(he2);

    hkVector4f c0; c0.setBroadcast<0>(center);
    hkVector4f c1; c1.setBroadcast<1>(center);
    hkVector4f c2; c2.setBroadcast<2>(center);
    c0.mul(localToWorld.m_rotation.getColumn<0>());
    c1.mul(localToWorld.m_rotation.getColumn<1>());
    c2.mul(localToWorld.m_rotation.getColumn<2>());
    hkVector4f transformedCenter; transformedCenter.setAdd(c0, c1);
    transformedCenter.add(c2);
    transformedCenter.add(localToWorld.getTranslation());

    hkVector4f min; min.setNeg4(max);
    aabbOut.m_max.setAdd(transformedCenter, max);
    aabbOut.m_min.setAdd(min, transformedCenter);
}
}   // namespace f4m_1416e3290

// @f4 0x1416e33a0
// hknpScaledConvexShapeBase::createShapeKeyMask   hknpscaledconvexshape.h:87
namespace f4m_1416e33b0 {
struct hknpShapeKeyMask;

class hknpScaledConvexShapeBase
{
public:
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
};

// src: PC_PDB_2019 0x1416e33b0
hknpShapeKeyMask* hknpScaledConvexShapeBase::createShapeKeyMask() const
{
    return 0;
}
}   // namespace f4m_1416e33b0

// @f4 0x1416e33b0
// `anonymous namespace'::hknpScaledConvexShapeScaleAndTransformCollector::getHits   hknpscaledconvexshape.cpp:68
namespace f4m_1416e33c0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x58];
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
};


void hknpScaledConvexShapeScaleAndTransformCollector_getHits(Object* apArg1)
{
    apArg1->m58->vf6();
}
}   // namespace f4m_1416e33c0

// @f4 0x1416e33c0
// `anonymous namespace'::hknpScaledConvexShapeScaleAndTransformCollector::getNumHits   hknpscaledconvexshape.cpp:63
namespace f4m_1416e33d0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x58];
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
};


void hknpScaledConvexShapeScaleAndTransformCollector_getNumHits(Object* apArg1)
{
    apArg1->m58->vf5();
}
}   // namespace f4m_1416e33d0

// @f4 0x1416e33d0
// hknpScaledConvexShapeBase::getType   hknpscaledconvexshape.h:69
namespace f4m_1416e33e0 {
struct Obj_1416e33e0
{
    int hknpScaledConvexShapeBase_getType();
};

int Obj_1416e33e0::hknpScaledConvexShapeBase_getType()
{
    return 0xb;
}
}   // namespace f4m_1416e33e0

// @f4 0x1416e33e0
// `anonymous namespace'::hknpScaledConvexShapeScaleAndTransformCollector::hasHit   hknpscaledconvexshape.cpp:58
namespace f4m_1416e33f0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x58];
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
};


void hknpScaledConvexShapeScaleAndTransformCollector_hasHit(Object* apArg1)
{
    apArg1->m58->vf4();
}
}   // namespace f4m_1416e33f0

// @f4 0x1416e33f0
// hknpScaledConvexShapeBase::init   hknpscaledconvexshape.inl:14
namespace f4m_1416e3400 {
struct hknpShapeType
{
    enum Enum : int
    {
        ENUM_PLACEHOLDER
    };
};

class hkcdVertex;

struct hknpShape
{
    enum ScaleMode : int
    {
        SCALE_MODE_PLACEHOLDER
    };

    virtual void reserved0() = 0;
    virtual void reserved1() = 0;
    virtual void reserved2() = 0;
    virtual void reserved3() = 0;
    virtual hknpShapeType::Enum getType() const = 0;
    virtual void reserved5() = 0;
    virtual void reserved6() = 0;
    virtual void* getMutationSignals() = 0;

    unsigned __int64 field08;
    unsigned short m_flags;
    unsigned short field12;
    float m_convexRadius;
    unsigned __int64 field18;
    unsigned __int64 field20;
    unsigned __int64 field28;
};

struct hknpRelArrayVertex
{
    unsigned short m_size;
    unsigned short m_offset;

    hkcdVertex const* begin() const
    {
        return reinterpret_cast<hkcdVertex const*>(reinterpret_cast<unsigned char const*>(this) + m_offset);
    }
};

struct hknpConvexShape : hknpShape
{
    hknpRelArrayVertex m_vertices;
};

struct hknpDecoratorShape : hknpShape
{
    hknpConvexShape* m_coreShape;
    unsigned int m_coreShapeSize;
};

struct hknpScaledConvexShapeBase : hknpDecoratorShape
{
    hkVector4f m_scale;
    hkVector4f m_translation;

protected:
    void init(hknpConvexShape const* childShape, hkVector4f const& scale, hknpShape::ScaleMode mode);
};

template <typename T>
struct hkSignal1
{
    void fire(T value);
};

struct hknpShapeUtil
{
    static void calcScalingParameters(hknpShapeType::Enum shapeType, hkcdVertex const* __restrict vertices,
        int vertexCount, hknpShape::ScaleMode mode, hkVector4f* __restrict scaleInOut,
        float* __restrict radiusInOut, hkVector4f* __restrict translationOut);
};

// src: PC_PDB_2019 0x1416e3400
void hknpScaledConvexShapeBase::init(hknpConvexShape const* childShape, hkVector4f const& scale, hknpShape::ScaleMode mode)
{
    this->m_coreShape = const_cast<hknpConvexShape*>(childShape);
    this->m_coreShapeSize = 0;

    this->m_flags = static_cast<unsigned short>(this->m_flags | (childShape->m_flags & 0x110));

    float* radiusInOut = &this->m_convexRadius;
    hkVector4f* scaleInOut = &this->m_scale;

    *scaleInOut = scale;
    *radiusInOut = childShape->m_convexRadius;

    hkcdVertex const* vertices = childShape->m_vertices.begin();
    int vertexCount = childShape->m_vertices.m_size;

    hknpShapeUtil::calcScalingParameters(childShape->getType(), vertices, vertexCount, mode, scaleInOut,
        radiusInOut, &this->m_translation);

    __m128 quad = scaleInOut->m_quad;
    __m128 broadcast = _mm_shuffle_ps(quad, quad, 0);
    __m128 equal = _mm_cmpeq_ps(broadcast, quad);
    int mask = _mm_movemask_ps(equal) & 7;
    unsigned int uniform = (mask == 7) ? 1u : 0u;
    this->m_scale.m_quad.m128_i32[3] = uniform | 0x3F000000u;

    if (this->getMutationSignals() != nullptr)
    {
        hkSignal1<unsigned char>* signals = static_cast<hkSignal1<unsigned char>*>(this->getMutationSignals());
        signals->fire(3);
    }
}
}   // namespace f4m_1416e3400

// @f4 0x1416e3500
// `anonymous namespace'::hknpScaledConvexShapeScaleAndTransformCollector::reset   hknpscaledconvexshape.cpp:53
namespace f4m_1416e3510 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x58];
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};


void hknpScaledConvexShapeScaleAndTransformCollector_reset(Object* apArg1)
{
    apArg1->m58->vf2();
}
}   // namespace f4m_1416e3510

// @f4 0x1416e3510
// hkVector4UtilImpl<float>::scalePlane   hkvector4util.inl:768
namespace f4m_1416e3520 {
// src: PC_PDB_2019 0x1416e3520
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_3[16 * 4]; }
#define g_vectorfConstants g_vectorfConstants_f
#define g_vectordConstants g_vectordConstants_f
#define g_intVectorConstants two23_f
#define hkSse_sinCoeff0 hkMath_hkSse_sinCoeff0
#define hkSse_sinCoeff1 hkMath_hkSse_sinCoeff1
#define hkSse_sinCoeff2 hkMath_hkSse_sinCoeff2
#define hkSse_cosCoeff0 hkMath_hkSse_cosCoeff0
#define hkSse_cosCoeff1 hkMath_hkSse_cosCoeff1
#define hkSse_cosCoeff2 hkMath_hkSse_cosCoeff2
#define hkSse_signMask hkMath_hkSse_signMask
#define hkSse_pi hkMath_hkSse_pi
#define hkSse_twoPi hkMath_hkSse_twoPi
#define hkSse_piOver2 hkMath_hkSse_piOver2
#define hkSse_fourOverPi hkMath_hkSse_fourOverPi
#define hkSse_DP1 hkMath_hkSse_DP1
#define hkSse_DP2 hkMath_hkSse_DP2
#define hkSse_DP3 hkMath_hkSse_DP3
#define hkSse_floatOne hkMath_hkSse_floatOne
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_intOne hkMath_hkSse_intOne
#define hkSse_D_sinCoeff0 hkMath_hkSse_D_sinCoeff0
#define hkSse_D_sinCoeff1 hkMath_hkSse_D_sinCoeff1
#define hkSse_D_sinCoeff2 hkMath_hkSse_D_sinCoeff2
#define hkSse_D_sinCoeff3 hkMath_hkSse_D_sinCoeff3
#define hkSse_D_sinCoeff4 hkMath_hkSse_D_sinCoeff4
#define hkSse_D_sinCoeff5 hkMath_hkSse_D_sinCoeff5
#define hkSse_D_cosCoeff0 hkMath_hkSse_D_cosCoeff0
#define hkSse_D_cosCoeff1 hkMath_hkSse_D_cosCoeff1
#define hkSse_D_cosCoeff2 hkMath_hkSse_D_cosCoeff2
#define hkSse_D_cosCoeff3 hkMath_hkSse_D_cosCoeff3
#define hkSse_D_cosCoeff4 hkMath_hkSse_D_cosCoeff4
#define hkSse_D_cosCoeff5 hkMath_hkSse_D_cosCoeff5
#define hkSse_D_atanP0 DAT_142db9f90
#define hkSse_D_atanP1 DAT_142db9fa0
#define hkSse_D_atanP2 DAT_142db9fb0
#define hkSse_D_atanP3 DAT_142db9fc0
#define hkSse_D_atanP4 DAT_142db9fd0
#define hkSse_D_atanQ1 DAT_142db9fe0
#define hkSse_D_atanQ2 DAT_142db9ff0
#define hkSse_D_atanQ3 DAT_142dba000
#define hkSse_D_atanQ4 DAT_142dba010
#define hkSse_D_atanQ5 DAT_142dba020
#define hkSse_D_twoPi hkMath_hkSse_D_twoPi
#define hkSse_D_pi hkMath_hkSse_D_pi
#define hkSse_D_piOver2 hkMath_hkSse_D_piOver2
#define hkSse_D_piOver4 hkMath_hkSse_D_piOver4
#define hkSse_D_fourOverPi hkMath_hkSse_D_fourOverPi
#define hkSse_D_DP1 hkMath_hkSse_D_DP1
#define hkSse_D_DP2 hkMath_hkSse_D_DP2
#define hkSse_D_DP3 hkMath_hkSse_D_DP3
#define hkSse_doubleHalf hkMath_hkSse_doubleHalf
#define hkSse_doubleOne hkMath_hkSse_doubleOne
#define hkSse_D_signMask hkMath_hkSse_D_signMask

static auto s_fn = &hkVector4UtilImpl<float>::scalePlane;
extern "C" void* g_ref = &s_fn;
}   // namespace f4m_1416e3520

// @f4 0x1416e3590
// hknpScaledConvexShapeBase::setScale   hknpscaledconvexshape.inl:29
namespace f4m_1416e35a0 {
struct ItemHeader
{
    uint16_t count;
    uint16_t offset;

    const void* GetItems() const { return reinterpret_cast<const uint8_t*>(this) + offset; }
};

class ShapeData
{
public:
    virtual ~ShapeData();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual int GetType();

    void* unk08;
    uint32_t unk10;
    float radius;
    void* unk18;
    void* unk20;
    void* unk28;
    ItemHeader header;
};

struct Body;

void hknpShapeUtil_calcScalingParameters(int type, const void* data, uint32_t count, uint32_t mode, __m128* scale, float* radius, void* aabb);
void hkSignal1_fire(Body* body, uint8_t flags);

class ScaledShape
{
public:
    virtual ~ScaledShape();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual Body* GetBody();

    void* unk08;
    uint32_t unk10;
    float radius;
    void* unk18;
    void* unk20;
    void* unk28;
    ShapeData* data;
    void* unk38;
    __m128 scale;
    void* unk50;
    void* unk58;

    void hknpScaledConvexShapeBase_setScale(const __m128& newScale, uint32_t mode);
};

static inline bool AllEqualXYZ(const __m128& v)
{
    __m128 x = _mm_shuffle_ps(v, v, 0);
    return (_mm_movemask_ps(_mm_cmpeq_ps(x, v)) & 7) == 7;
}

// Sets the shape's scale, recomputes its radius and bounds, and marks a uniform scale in the scale's w.
void ScaledShape::hknpScaledConvexShapeBase_setScale(const __m128& newScale, uint32_t mode)
{
    ShapeData* source = data;
    scale = newScale;
    radius = source->radius;
    __m128* scaleOut = &scale;
    float* radiusOut = &radius;
    uint32_t count = source->header.count;
    const void* items = source->header.GetItems();
    hknpShapeUtil_calcScalingParameters(source->GetType(), items, count, mode, scaleOut, radiusOut, &unk50);
    uint32_t uniform = AllEqualXYZ(scale) ? 1 : 0;
    reinterpret_cast<uint32_t*>(&scale)[3] = uniform | 0x3f000000;
    if (GetBody())
        hkSignal1_fire(GetBody(), 3);
}
}   // namespace f4m_1416e35a0
