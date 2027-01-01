#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x141e14300
// hknpMaskedShape::hknpMaskedShape   hknpmaskedshape.cpp:18
namespace f4m_141e14310 {
typedef uint64_t code_t(...);


extern uint64_t PTR_FUN_142e99ee8;
uint32_t * hknpDecoratorShape_ctor(void);
uint64_t * hknpMaskedShape_MaskWrapper_ctor(uint64_t *a1);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf3();
    virtual void vf2();
    uint32_t m8; // +0x8
};
static inline void HkAddReference(void* p)
{
    HkReferencedObject* __restrict o;
    o = (HkReferencedObject*)p;
    if ((((&o->m8)[0] >> 16) & 0xffff) != 0)
    {
        long* word;
        word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

uint64_t * hknpMaskedShape_ctor(uint64_t * __restrict a1)
{

  int64_t l2;
  uint64_t u3;

  
  hknpDecoratorShape_ctor();
  *a1 = (uint64_t)(&PTR_FUN_142e99ee8);
  hknpMaskedShape_MaskWrapper_ctor(a1 + 9);
  a1[0xb] = 0;
  *(0xc + a1) = 0;
  l2 = a1[6];
  HkAddReference((void *)l2);
  *(uint8_t *)(0x12 + (int64_t)a1) = 0;
  auto t1 = *(a1 + 6);
  u3 = (**(code_t **)(*(int64_t *)a1[6] + 0x98))(t1);
  *(a1 + 10) = (uint64_t)(a1);
  *(uint32_t *)(a1 + 7) = 0;
  *(a1 + 8) = u3;
  *(uint32_t *)(0xd + a1) = 0;
  return a1;
}
}   // namespace f4m_141e14310

// @f4 0x141e144a0
// hknpMaskedShape::resetMask   hknpmaskedshape.cpp:91
namespace f4m_141e144b0 {
struct Object_141e144b0
{
    virtual void unk00(int flag);
};

struct ProviderObject_141e144b0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual Object_141e144b0* unk98();
};

struct MainObject_141e144b0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();

    uint16_t data08;                       
    uint16_t condition;                    
    uint32_t data0c;                       
    uint64_t data10;                       
    uint64_t data18;                       
    uint64_t data20;                       
    uint64_t data28;                       
    ProviderObject_141e144b0* provider;    
    uint64_t data38;                       
    Object_141e144b0* ptr;       
};

void hknpMaskedShape_resetMask(MainObject_141e144b0* object)
{
    Object_141e144b0* current = object->ptr;
    if (current != 0 && object->condition != 0)
    {
        current->unk00(1);
        object->ptr = 0;
    }

    ProviderObject_141e144b0* provider = object->provider;
    object->ptr = provider->unk98();
    object->unkf8();
}
}   // namespace f4m_141e144b0

// @f4 0x141e145e0
// hknpMaskedShape::queryAabbImpl   hknpmaskedshape.cpp:130
namespace f4m_141e145f0 {
extern "C" const uint32_t hknpShapeKeyPath_usedBitsMaskTable[];

class hkVector4f {
public:
    __m128 m_quad;

    __forceinline hkVector4f() {}
    __forceinline hkVector4f(const hkVector4f& o) : m_quad(o.m_quad) {}
    __forceinline void operator=(const hkVector4f& o) { m_quad = o.m_quad; }
};

class hkAabb {
public:
    hkVector4f m_min;
    hkVector4f m_max;
};

struct hkContainerHeapAllocator {};
template <typename T, typename Alloc = hkContainerHeapAllocator>
class hkArray;

template <typename T>
class hkPadSpu {
public:
    T m_storage;
    __forceinline operator T() const { return m_storage; }
    __forceinline T operator->() const { return m_storage; }
    __forceinline void operator=(T v) { m_storage = v; }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject();
};

class hkReferencedObject : public hkBaseObject {
public:
    uint16_t m_memSizeAndFlags;
    uint16_t m_referenceCount;
};

class hknpBody;
struct hknpShapeKeyMask;
struct hknpQueryFilterData;
class hkTransformf;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
struct hknpAabbQuery;
struct hknpShapeQueryInfo;

class hknpShape : public hkReferencedObject {
public:
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    virtual void vfn7();
    virtual void vfn8();
    virtual void vfn9();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void vfn17();
    virtual void vfn18();
    virtual void vfn19();
    virtual void vfn20();
    virtual void vfn21();
    virtual void vfn22();
    virtual void vfn23();
    virtual void queryAabbImpl(
        hknpCollisionQueryContext* queryContext,
        const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo,
        const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        hkArray<unsigned int, hkContainerHeapAllocator>* hits,
        hkAabb* nmpInOut) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext* queryContext,
        const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo,
        const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        hknpCollisionQueryCollector* collector,
        hkAabb* nmpInOut) const;

    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    void* m_properties;
    uint64_t m_shapeTail;
};

struct hknpShapeKeyPath {
    uint32_t m_key;
    int32_t m_size;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;

    __forceinline hknpShapeQueryInfo() {}
    __forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo& o)
    {
        m_body = o.m_body;
        m_rootShape = o.m_rootShape;
        m_parentShape = o.m_parentShape;
        m_shapeKeyPath = o.m_shapeKeyPath;
        m_shapeToWorld = o.m_shapeToWorld;
        m_shapeKeyMask = o.m_shapeKeyMask;
        m_shapeIsScaled = o.m_shapeIsScaled;
        m_shapeScaleMode = o.m_shapeScaleMode;
        m_shapeScale = o.m_shapeScale;
        m_shapeScaleOffset = o.m_shapeScaleOffset;
        m_shapeConvexRadius = o.m_shapeConvexRadius;
    }
};

struct hknpCollisionQuery {
    uint64_t m_word0;
    uint64_t m_word1;
    uint64_t m_word2;
    uint8_t m_levelOfDetail;
    uint8_t m_flagsAndPad[7];
};

struct hknpAabbQuery : public hknpCollisionQuery {
    hkAabb m_aabb;
};

class hknpDecoratorShape : public hknpShape {
public:
    const hknpShape* m_childShape;
    int m_childShapeSize;
};

class hknpMaskedShape : public hknpDecoratorShape {
public:
    virtual void queryAabbImpl(
        hknpCollisionQueryContext* queryContext,
        const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo,
        const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        hkArray<unsigned int, hkContainerHeapAllocator>* out,
        hkAabb* nmpInOut) const;

    hknpShapeKeyMask* m_mask;
};

// src: PC_PDB_2019 0x141e145f0
void hknpMaskedShape::queryAabbImpl(
    hknpCollisionQueryContext* queryContext,
    const hknpAabbQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    hkArray<unsigned int, hkContainerHeapAllocator>* out,
    hkAabb* nmpInOut) const
{
    hknpShapeQueryInfo maskedTargetShapeInfo = targetShapeInfo;
    maskedTargetShapeInfo.m_shapeKeyMask = m_mask;
    m_childShape->queryAabbImpl(
        queryContext, query, queryShapeInfo, targetShapeFilterData, maskedTargetShapeInfo, out, nmpInOut);
}
}   // namespace f4m_141e145f0

// @f4 0x141e146a0
// hknpMaskedShape::queryAabbImpl   hknpmaskedshape.cpp:161
namespace f4m_141e146b0 {
extern "C" const uint32_t hknpShapeKeyPath_usedBitsMaskTable[];

class hkVector4f {
public:
    __m128 m_quad;

    __forceinline hkVector4f() {}
    __forceinline hkVector4f(const hkVector4f& o) : m_quad(o.m_quad) {}
    __forceinline void operator=(const hkVector4f& o) { m_quad = o.m_quad; }
};

class hkAabb {
public:
    hkVector4f m_min;
    hkVector4f m_max;
};

struct hkContainerHeapAllocator {};
template <typename T, typename Alloc = hkContainerHeapAllocator>
class hkArray;

template <typename T>
class hkPadSpu {
public:
    T m_storage;
    __forceinline operator T() const { return m_storage; }
    __forceinline T operator->() const { return m_storage; }
    __forceinline void operator=(T v) { m_storage = v; }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject();
};

class hkReferencedObject : public hkBaseObject {
public:
    uint16_t m_memSizeAndFlags;
    uint16_t m_referenceCount;
};

class hknpBody;
struct hknpShapeKeyMask;
struct hknpQueryFilterData;
class hkTransformf;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
struct hknpAabbQuery;
struct hknpShapeQueryInfo;

class hknpShape : public hkReferencedObject {
public:
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    virtual void vfn7();
    virtual void vfn8();
    virtual void vfn9();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void vfn17();
    virtual void vfn18();
    virtual void vfn19();
    virtual void vfn20();
    virtual void vfn21();
    virtual void vfn22();
    virtual void vfn23();
    virtual void queryAabbImpl(
        hknpCollisionQueryContext* queryContext,
        const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo,
        const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        hkArray<unsigned int, hkContainerHeapAllocator>* hits,
        hkAabb* nmpInOut) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext* queryContext,
        const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo,
        const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        hknpCollisionQueryCollector* collector,
        hkAabb* nmpInOut) const;

    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    void* m_properties;
    uint64_t m_shapeTail;
};

struct hknpShapeKeyPath {
    uint32_t m_key;
    int32_t m_size;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;

    __forceinline hknpShapeQueryInfo() {}
    __forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo& o)
    {
        m_body = o.m_body;
        m_rootShape = o.m_rootShape;
        m_parentShape = o.m_parentShape;
        m_shapeKeyPath = o.m_shapeKeyPath;
        m_shapeToWorld = o.m_shapeToWorld;
        m_shapeKeyMask = o.m_shapeKeyMask;
        m_shapeIsScaled = o.m_shapeIsScaled;
        m_shapeScaleMode = o.m_shapeScaleMode;
        m_shapeScale = o.m_shapeScale;
        m_shapeScaleOffset = o.m_shapeScaleOffset;
        m_shapeConvexRadius = o.m_shapeConvexRadius;
    }
};

struct hknpCollisionQuery {
    uint64_t m_word0;
    uint64_t m_word1;
    uint64_t m_word2;
    uint8_t m_levelOfDetail;
    uint8_t m_flagsAndPad[7];
};

struct hknpAabbQuery : public hknpCollisionQuery {
    hkAabb m_aabb;
};

class hknpDecoratorShape : public hknpShape {
public:
    const hknpShape* m_childShape;
    int m_childShapeSize;
};

class hknpMaskedShape : public hknpDecoratorShape {
public:
    virtual void queryAabbImpl(
        hknpCollisionQueryContext* queryContext,
        const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo,
        const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        hknpCollisionQueryCollector* out,
        hkAabb* nmpInOut) const;

    hknpShapeKeyMask* m_mask;
};

// src: PC_PDB_2019 0x141e146b0
void hknpMaskedShape::queryAabbImpl(
    hknpCollisionQueryContext* queryContext,
    const hknpAabbQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    hknpCollisionQueryCollector* out,
    hkAabb* nmpInOut) const
{
    hknpShapeQueryInfo maskedTargetShapeInfo = targetShapeInfo;
    maskedTargetShapeInfo.m_shapeKeyMask = m_mask;
    m_childShape->queryAabbImpl(
        queryContext, query, queryShapeInfo, targetShapeFilterData, maskedTargetShapeInfo, out, nmpInOut);
}
}   // namespace f4m_141e146b0

// @f4 0x141e14760
// hknpMaskedShape::castRayImpl   hknpmaskedshape.cpp:175
namespace f4m_141e14770 {
// src: PC_PDB_2019 0x141e14770
class hkVector4f { public: __m128 m_quad; hkVector4f(const hkVector4f& v) : m_quad(v.m_quad) {} };

struct hknpCollisionQueryContext;
struct hknpRayCastQuery;
struct hknpQueryFilterData;
class hknpCollisionQueryCollector;

struct hknpShapeQueryInfo
{
    const void* m_body;
    const void* m_rootShape;
    const void* m_parentShape;
    unsigned __int64 m_shapeKeyPath;
    const void* m_shapeToWorld;
    const void* m_shapeKeyMask;
    unsigned int m_shapeConvexRadius;
    unsigned int m_shapeFraction;
    unsigned int m_shapeIsScaled;
    unsigned int m_pad3c;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;

    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
        : m_body(other.m_body), m_rootShape(other.m_rootShape), m_parentShape(other.m_parentShape),
          m_shapeKeyPath(other.m_shapeKeyPath), m_shapeToWorld(other.m_shapeToWorld), m_shapeKeyMask(other.m_shapeKeyMask),
          m_shapeFraction(other.m_shapeFraction), m_shapeIsScaled(other.m_shapeIsScaled),
          m_shapeScale(other.m_shapeScale), m_shapeScaleOffset(other.m_shapeScaleOffset)
    {
        m_shapeConvexRadius = other.m_shapeConvexRadius;
    }
};

class hknpShape
{
public:
    virtual ~hknpShape();
    virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4(); virtual void V5();
    virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9(); virtual void V10();
    virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19(); virtual void V20();
    virtual void V21();
    virtual void castRayImpl(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector) const; // slot 22 (+0xb0)
};

class hknpDecoratorShape : public hknpShape
{
public:
    char pad08[0x28];
    const hknpShape* m_coreShape; // +0x30
};

class hknpMaskedShape : public hknpDecoratorShape
{
public:
    virtual void castRayImpl(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector) const;
    char pad38[8];
    const void* m_maskWrapper; // +0x40
};

void hknpMaskedShape::castRayImpl(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector) const
{
    hknpShapeQueryInfo maskedTargetShapeInfo(targetShapeInfo);
    maskedTargetShapeInfo.m_shapeKeyMask = m_maskWrapper;
    m_coreShape->castRayImpl(queryContext, query, targetShapeFilterData, maskedTargetShapeInfo, collector);
}
}   // namespace f4m_141e14770

// @f4 0x141e14810
// hknpMaskedShape::buildSurfaceGeometry   hknpmaskedshape.cpp:233
namespace f4m_141e14820 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct BuildSurfaceGeometryConfig {
    uint8_t unknown000[0x18];
};

struct hkGeometry {
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
};

struct hkResult {
    const void* value;
};

struct hknpShape {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0(const BuildSurfaceGeometryConfig& config, hkGeometry* geometry);
};

struct hknpMaskedShape {
    uint8_t unknown000[0x30];
    hknpShape* unknown030;
    uint8_t unknown038[0x8];
    uint64_t unknown040;
};

hkResult hknpMaskedShape_buildSurfaceGeometry(const hknpMaskedShape* object, const BuildSurfaceGeometryConfig& config, hkGeometry* geometry)
{
    hkGeometry localGeometry = *geometry;
    hkResult result = { &config };
    localGeometry.unknown008 = object->unknown040;
    object->unknown030->unknown0e0(config, &localGeometry);
    return result;
}
}   // namespace f4m_141e14820

// @f4 0x141e14860
// hknpMaskedShape::MaskWrapper::MaskWrapper   hknpmaskedshape.cpp:265
namespace f4m_141e14870 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e99eb0[];

Object* hknpMaskedShape_MaskWrapper_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e99eb0;
    return apArg1;
}
}   // namespace f4m_141e14870
