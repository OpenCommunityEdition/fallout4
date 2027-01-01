#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x14024fff0
// std::_Func_impl<std::_Callable_obj<<lambda_c29ad068b1cc55bbae20d4bf0f356e1f>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridAdjacencyMapNode &,std::_Nil,std::_Nil,s   functional:239
namespace f4m_140250000 {
// src: reasoned name

extern unsigned char DAT_1436dc630[];

void* std_Func_impl_Target_type()
{
    return DAT_1436dc630;
}
}   // namespace f4m_140250000

// @f4 0x140250000
// std::_Func_impl<std::_Callable_obj<<lambda_e0e0472162cfbe6e8d034c0e6eba28aa>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridAdjacencyMapNode &,std::_Nil,std::_Nil,s   functional:239
namespace f4m_140250010 {
// src: reasoned name

extern unsigned char DAT_1436dc4b0[];

void* std_Func_impl_Target_type_2()
{
    return DAT_1436dc4b0;
}
}   // namespace f4m_140250010

// @f4 0x140250010
// std::_Func_impl<std::_Callable_obj<<lambda_f84b8c60e39bd2e01c8ba533b9b1d54f>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridAdjacencyMapNode &,std::_Nil,std::_Nil,s   functional:239
namespace f4m_140250020 {
// src: reasoned name

extern unsigned char DAT_1436dc3b0[];

void* std_Func_impl_Target_type_3()
{
    return DAT_1436dc3b0;
}
}   // namespace f4m_140250020

// @f4 0x140250020
// std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridAdjacencyMapNode &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Tidy   functional:515
namespace f4m_140250030 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140250030

// @f4 0x140250050
// std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridConnection const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Tidy   functional:515
namespace f4m_140250060 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_2(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140250060

// @f4 0x140250080
// hkArrayBase<hknpShapeInstance>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_140250090 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    // src: PC_PDB_2019 0x140250090
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

class hkMatrix3f
{
public:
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
    hkRotationf m_rotation;
    hkVector4f  m_translation;
};

class hknpShape : public hkReferencedObject
{
};

struct hknpShapeInstance
{
    hkTransformf              m_transform;
    hkVector4f                m_scale;
    hkRefPtr<const hknpShape> m_shape;
    unsigned short            m_shapeTag;
    unsigned short            m_destructionTag;
    unsigned char             m_padding[30];
};

template void hkArrayBase<hknpShapeInstance>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace f4m_140250090

// @f4 0x140250160
// hkArrayBase<hkAabb>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_140250170 {
// hkArrayBase_clearAndDeallocate: empties an array of 32-byte entries. Unless bit 31 of the capacity word says
// the storage is not owned, the buffer goes back to a_allocator; the array is then left empty
// and marked as not owning any storage.

class ScrapAllocator
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Deallocate(void* a_block, unsigned int a_bytes);
};

struct Entry32
{
    unsigned char pad00[0x20];
};

struct Entry32Array
{
    Entry32* data;
    unsigned int size;
    int capacity;
};

void hkArrayBase_clearAndDeallocate(Entry32Array* a_array, ScrapAllocator* a_allocator)
{
    a_array->size = 0;
    if (a_array->capacity >= 0) {
        a_allocator->Deallocate(a_array->data, (a_array->capacity & 0x3fffffff) * sizeof(Entry32));
    }
    a_array->data = 0;
    a_array->capacity = 0x80000000;
}
}   // namespace f4m_140250170

// @f4 0x1402501c0
// `anonymous namespace'::_dispatchClosestPointsQuery   hknpcollisionquerydispatcher.inl:107
namespace f4m_1402501d0 {
namespace hknpShapeType { enum Enum : int; }
namespace hkcdGsk { struct Cache; }
class hkcdVertex;
class hknpShapeSignals;
class hknpCollisionQueryCollector;
class hkRefCountedProperties;
struct hknpCdBody;
struct hknpShapeKeyMask;
struct hknpShapeCollector;
struct hknpCollisionQueryContext;
struct hknpRayCastQuery;
struct hknpPointQuery;
struct hknpAabbQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
struct hknpSolverInfo;
struct hkDiagonalizedMassProperties;
struct hkGeometry;
template <class T> class hkBlockStream { public: class Writer; };

class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;
    struct MassConfig;
    struct BuildSurfaceGeometryConfig;

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(hkTransformf const&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual hkcdVertex const* getSupportVertices(hkcdVertex*, int) const;
    virtual void getSupportingVertex(hkVector4f const&, hkcdVertex*) const;
    virtual void convertVertexIdsToVertices(unsigned char const*, int, hkcdVertex*) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int, hkVector4f&, int&) const;
    virtual int getFaceVertices(int, hkVector4f&, hkcdVertex* const) const;
    virtual int getSupportingFace(
        hkVector4f const&,
        hkVector4f const&,
        hkcdGsk::Cache const*,
        bool,
        unsigned int,
        hkVector4f&,
        int&) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(SdfQuery const&, SdfContactPoint*) const;
    virtual int getSignedDistanceContacts(
        hknpCdBody const&,
        float,
        int,
        hkBlockStream<SdfContactPoint>::Writer&) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(unsigned int*, int, unsigned int, GetShapeKeysConfig const&) const;
    virtual int getLeafShapes(unsigned int const*, int, hknpShapeCollector*) const;
    virtual void castRayImpl(
        hknpCollisionQueryContext*,
        hknpRayCastQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryPointImpl(
        hknpCollisionQueryContext*,
        hknpPointQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hkArray<unsigned int>*,
        hkAabb*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*,
        hkAabb*) const;
    virtual int selectLevelOfDetail(hknpSolverInfo const&, hknpCdBody const&, int) const;
    virtual void buildMassProperties(MassConfig const&, hkDiagonalizedMassProperties&) const;
    virtual hkResult buildSurfaceGeometry(BuildSurfaceGeometryConfig const&, hkGeometry*) const;
    virtual void checkConsistency() const;

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefPtr<hkRefCountedProperties> m_properties;
};

struct hknpBody;
class hknpCollisionQueryCollector;
typedef hkUint32 hknpShapeKey;

namespace hknpCollisionQueryType { enum Enum { QUERY_GET_CLOSEST_POINTS = 4 }; }

struct hknpMaterialId
{
    hknpMaterialId() {}
    hknpMaterialId(const hknpMaterialId& other) : m_value(other.m_value) {}
    hknpMaterialId& operator=(const hknpMaterialId& other)
    {
        m_value = other.m_value;
        return *this;
    }

    hkUint16 m_value;
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkUint32 m_collisionFilterInfo;
    hkUint64 m_userData;
};

struct hknpShapeKeyPath
{
    hknpShapeKey m_key;
    int m_size;
};

struct hknpShapeQueryInfo
{
    const hknpBody* m_body;
    const hknpShape* m_rootShape;
    const hknpShape* m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    const hkTransformf* m_shapeToWorld;
    const void* m_shapeKeyMask;
    float m_shapeConvexRadius;
    hkUint32 m_shapeIsScaled;
    hkUint32 m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hknpShapeKey m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual int filterBodyPairs(void* context, void* pairs, int numPairs) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
                                    const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

struct hknpCollisionQuery
{
    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery
{
    const hknpShape* m_shape;
    float m_maxDistance;
    const hknpBody* m_body;
};

class hknpCollisionQueryDispatcherBase
{
public:
    template <class FUNC>
    struct DispatchTable
    {
        FUNC m_dispatchFunctions[11][11];
    };

    int m_baseTypeMap[1];
};

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const void* m_shapeTagCodec;
    void* m_queryTriangle;
    void* m_targetTriangle;
    hkUint32 m_externallyAllocatedTriangles;
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
                                  const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                                  const hkTransformf&, bool, hknpCollisionQueryCollector*);

namespace
{
// src: PC_PDB_2019 0x1402501d0
void _dispatchClosestPointsQuery(const hknpCollisionQueryDispatcherBase::DispatchTable<ClosestPointsFunc>& dispatchTable,
                                 hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
                                 const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                 const hknpQueryFilterData& targetShapeFilterData,
                                 const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                 bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    if (query.m_filter)
    {
        hknpCollisionFilter::FilterInput shapeInputA;
        shapeInputA.m_filterData = query.m_filterData;
        shapeInputA.m_body = queryShapeInfo.m_body;
        shapeInputA.m_rootShape = queryShapeInfo.m_rootShape;
        shapeInputA.m_parentShape = queryShapeInfo.m_parentShape;
        shapeInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        shapeInputA.m_shape = query.m_shape;

        hknpCollisionFilter::FilterInput shapeInputB;
        shapeInputB.m_filterData = targetShapeFilterData;
        shapeInputB.m_body = targetShapeInfo.m_body;
        shapeInputB.m_rootShape = targetShapeInfo.m_rootShape;
        shapeInputB.m_parentShape = targetShapeInfo.m_parentShape;
        shapeInputB.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        shapeInputB.m_shape = targetShape;

        if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_GET_CLOSEST_POINTS,
                                                !queryAndTargetSwapped, shapeInputA, shapeInputB))
        {
            return;
        }
    }

    const int queryType = queryContext->m_dispatcher->m_baseTypeMap[query.m_shape->getType()];
    dispatchTable.m_dispatchFunctions[queryType][queryContext->m_dispatcher->m_baseTypeMap[targetShape->getType()]](queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
}
}
}   // namespace f4m_1402501d0

// @f4 0x140250360
// `anonymous namespace'::_dispatchShapeCastQuery   hknpcollisionquerydispatcher.inl:129
namespace f4m_140250370 {
class Shape_140250370
{
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual unsigned int GetType();
};

struct Key_140250370
{
    uint16_t a;
    uint32_t b;
    uint64_t c;
};

struct Transform_140250370
{
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint32_t d;
};

struct Info_140250370
{
    Info_140250370(const Key_140250370& k, const Transform_140250370& t, Shape_140250370* s) throw()
    {
        key.a = k.a;
        key.b = k.b;
        key.c = k.c;
        transform.a = t.a;
        transform.b = t.b;
        transform.c = t.c;
        transform.d = t.d;
        shape = s;
    }

    Key_140250370 key;
    Transform_140250370 transform;
    Shape_140250370* shape;
};

class Filter_140250370
{
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual bool Check(int mode, bool flag, const Info_140250370* a, const Info_140250370* b);
};

struct Body_140250370
{
    Filter_140250370* filter;
    Key_140250370 key;
    uint64_t pad18;
    Shape_140250370* shape;
};

struct Context_140250370
{
    int* typeIndex;
};

typedef bool (*CollideFn_140250370)(Context_140250370* ctx, Body_140250370* a, const Transform_140250370* ta,
    Shape_140250370* shapeB, const Key_140250370* keyB, const Transform_140250370* tb,
    void* p8, bool p9, void* p10, void* p11);

struct Dispatcher_140250370
{
    CollideFn_140250370 fns[1];
};

void dispatchShapeCastQuery(Dispatcher_140250370* dispatchTable, Context_140250370* ctx, Body_140250370* a,
    const Transform_140250370* ta, Shape_140250370* shapeB, const Key_140250370* keyB,
    const Transform_140250370* tb, void* p8, bool p9, void* p10, void* p11)
{
    if (a->filter)
    {
        Info_140250370 infoA(a->key, *ta, a->shape);
        Info_140250370 infoB(*keyB, *tb, shapeB);
        if (!a->filter->Check(2, !p9, &infoA, &infoB))
            return;
    }
    int typeA = ctx->typeIndex[(int)a->shape->GetType()];
    dispatchTable->fns[ctx->typeIndex[(int)shapeB->GetType()] + typeA * 11](ctx, a, ta, shapeB, keyB, tb, p8, p9, p10, p11);
}
}   // namespace f4m_140250370

// @f4 0x140250510
// hkArrayBase<hknpBodyCinfo>::_expandOne   hkarray.inl:361
namespace f4m_140250520 {
// One 0x60-byte record of the array below.  src: reasoned (the record's
// constructor at hknpBodyCinfo_ctor initialises these fields).
struct Element {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

// A growable block of Element records.  src: reasoned (the growth helper
// hkArrayUtil_reserveMore reads the same three fields).
struct ElementArray {
    Element* data;
    int32_t size;
    uint32_t capacityFlags;
};

void hkArrayUtil_reserveMore(void* allocator, ElementArray* array, uint32_t itemSize);
void hknpBodyCinfo_ctor(Element* element);

// Appends one default-constructed record and returns it.
Element* hkArrayBase_expandOne(ElementArray* array, void* allocator)
{
    if (array->size == (int32_t)(array->capacityFlags & 0x3FFFFFFFu))
        hkArrayUtil_reserveMore(allocator, array, sizeof(Element));

    Element* element = &array->data[array->size];
    if (element)
        hknpBodyCinfo_ctor(element);

    return &array->data[array->size++];
}
}   // namespace f4m_140250520

// @f4 0x1402506d0
// `anonymous namespace'::_initializeGetClosestPoints   hknpcollisionquerydispatcher.inl:1009
namespace f4m_1402506e0 {
// Fills a square table of handler pointers: defaults first, then entries enabled by the type mask.
struct HandlerTable {
    void* entry[11][11];
};

extern char notImplementedClosestPoints;
extern char hknpClosestPointFuncs_convexVsCompressedMesh;
extern char hknpClosestPointFuncs_convexVsExternMesh;
extern char hknpClosestPointFuncs_convexVsStaticCompound;
extern char hknpClosestPointFuncs_convexVsDynamicCompound;
extern char hknpClosestPointFuncs_convexVsHeightField;
extern char hknpClosestPointFuncs_compressedMeshVsCompressedMesh;
extern char hknpClosestPointFuncs_heightFieldVsCompressedMesh;
extern char hknpClosestPointFuncs_heightFieldVsHeightfield;
extern char nopClosestPoints;
extern char hknpClosestPointFuncs_convexVsConvex;
extern char hknpClosestPointFuncs_getClosestPointsFlipped;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_2;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_3;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_4;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_5;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_6;
extern char hknpClosestPointFuncs_externMeshVsShape;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_7;
extern char hknpClosestPointFuncs_compoundVsShape;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_8;
extern char hknpClosestPointFuncs_compoundVsCompound;
extern char unwrapMaskedShapeClosestPointsFunc;
extern char unwrapMaskedShapeClosestPointsFunc_2;
extern char unwrapLodShapeClosestPointsFunc;
extern char unwrapLodShapeClosestPointsFunc_2;
extern char unwrapScaledConvexShapeClosestPointsFunc;
extern char unwrapScaledConvexShapeClosestPointsFunc_2;
extern char unwrapMaskedShapeClosestPointsFunc_3;
extern char unwrapLodShapeClosestPointsFunc_3;
extern char unwrapScaledConvexShapeClosestPointsFunc_3;

inline void RegisterEntry(unsigned int mask, HandlerTable* table, int a, int b, void* fn)
{
    int bits = (1 << a) | (1 << b);
    if ((mask & bits) == bits) {
        table->entry[a][b] = fn;
    }
}

void initializeGetClosestPoints(unsigned int mask, HandlerTable* table)
{
    for (int row = 0; row < 11; ++row) {
        for (int column = 0; column < 11; ++column) {
            RegisterEntry(0xFFFFFFFFu, table, row, column, &notImplementedClosestPoints);
        }
        table->entry[row][0] = &nopClosestPoints;
        table->entry[0][row] = &nopClosestPoints;
    }
    RegisterEntry(mask, table, 1, 1, &hknpClosestPointFuncs_convexVsConvex);
    RegisterEntry(mask, table, 1, 2, &hknpClosestPointFuncs_convexVsCompressedMesh);
    RegisterEntry(mask, table, 2, 1, &hknpClosestPointFuncs_getClosestPointsFlipped);
    RegisterEntry(mask, table, 1, 3, &hknpClosestPointFuncs_convexVsExternMesh);
    RegisterEntry(mask, table, 3, 1, &hknpClosestPointFuncs_getClosestPointsFlipped_2);
    RegisterEntry(mask, table, 1, 4, &hknpClosestPointFuncs_convexVsStaticCompound);
    RegisterEntry(mask, table, 4, 1, &hknpClosestPointFuncs_getClosestPointsFlipped_3);
    RegisterEntry(mask, table, 1, 5, &hknpClosestPointFuncs_convexVsDynamicCompound);
    RegisterEntry(mask, table, 5, 1, &hknpClosestPointFuncs_getClosestPointsFlipped_4);
    RegisterEntry(mask, table, 1, 6, &hknpClosestPointFuncs_convexVsHeightField);
    RegisterEntry(mask, table, 6, 1, &hknpClosestPointFuncs_getClosestPointsFlipped_5);
    RegisterEntry(mask, table, 2, 2, &hknpClosestPointFuncs_compressedMeshVsCompressedMesh);
    RegisterEntry(mask, table, 6, 2, &hknpClosestPointFuncs_heightFieldVsCompressedMesh);
    RegisterEntry(mask, table, 2, 6, &hknpClosestPointFuncs_getClosestPointsFlipped_6);
    RegisterEntry(mask, table, 6, 6, &hknpClosestPointFuncs_heightFieldVsHeightfield);
    RegisterEntry(mask, table, 3, 3, &hknpClosestPointFuncs_externMeshVsShape);
    RegisterEntry(mask, table, 3, 2, &hknpClosestPointFuncs_externMeshVsShape);
    RegisterEntry(mask, table, 2, 3, &hknpClosestPointFuncs_getClosestPointsFlipped_7);
    RegisterEntry(mask, table, 3, 6, &hknpClosestPointFuncs_externMeshVsShape);
    RegisterEntry(mask, table, 6, 3, &hknpClosestPointFuncs_getClosestPointsFlipped_7);
    RegisterEntry(mask, table, 4, 2, &hknpClosestPointFuncs_compoundVsShape);
    RegisterEntry(mask, table, 2, 4, &hknpClosestPointFuncs_getClosestPointsFlipped_8);
    RegisterEntry(mask, table, 4, 3, &hknpClosestPointFuncs_compoundVsShape);
    RegisterEntry(mask, table, 3, 4, &hknpClosestPointFuncs_getClosestPointsFlipped_8);
    RegisterEntry(mask, table, 4, 6, &hknpClosestPointFuncs_compoundVsShape);
    RegisterEntry(mask, table, 6, 4, &hknpClosestPointFuncs_getClosestPointsFlipped_8);
    RegisterEntry(mask, table, 4, 4, &hknpClosestPointFuncs_compoundVsCompound);
    RegisterEntry(mask, table, 4, 5, &hknpClosestPointFuncs_compoundVsCompound);
    RegisterEntry(mask, table, 5, 2, &hknpClosestPointFuncs_compoundVsShape);
    RegisterEntry(mask, table, 2, 5, &hknpClosestPointFuncs_getClosestPointsFlipped_8);
    RegisterEntry(mask, table, 5, 3, &hknpClosestPointFuncs_compoundVsShape);
    RegisterEntry(mask, table, 3, 5, &hknpClosestPointFuncs_getClosestPointsFlipped_8);
    RegisterEntry(mask, table, 5, 4, &hknpClosestPointFuncs_compoundVsCompound);
    RegisterEntry(mask, table, 5, 5, &hknpClosestPointFuncs_compoundVsCompound);
    RegisterEntry(mask, table, 5, 6, &hknpClosestPointFuncs_compoundVsShape);
    RegisterEntry(mask, table, 6, 5, &hknpClosestPointFuncs_getClosestPointsFlipped_8);
    for (int index = 0; index < 11; ++index) {
        RegisterEntry(mask, table, 8, index, &unwrapMaskedShapeClosestPointsFunc);
        RegisterEntry(mask, table, index, 8, &unwrapMaskedShapeClosestPointsFunc_2);
        RegisterEntry(mask, table, 7, index, &unwrapLodShapeClosestPointsFunc);
        RegisterEntry(mask, table, index, 7, &unwrapLodShapeClosestPointsFunc_2);
        RegisterEntry(mask, table, 9, index, &unwrapScaledConvexShapeClosestPointsFunc);
        RegisterEntry(mask, table, index, 9, &unwrapScaledConvexShapeClosestPointsFunc_2);
    }
    RegisterEntry(mask, table, 8, 8, &unwrapMaskedShapeClosestPointsFunc_3);
    RegisterEntry(mask, table, 7, 7, &unwrapLodShapeClosestPointsFunc_3);
    RegisterEntry(mask, table, 9, 9, &unwrapScaledConvexShapeClosestPointsFunc_3);
}
}   // namespace f4m_1402506e0

// @f4 0x140250aa0
// `anonymous namespace'::_initializeShapeCast   hknpcollisionquerydispatcher.inl:1090
namespace f4m_140250ab0 {
extern "C" {
void notImplementedShapeCast();
void nopShapeCast();
void hknpCastShapeFuncs_castShapeConvex();
void hknpCastShapeFuncs_shapeCastFlipped();
void hknpCastShapeFuncs_castShapeFunc();
void hknpCastShapeFuncs_shapeCastFlipped_2();
void hknpCastShapeFuncs_castShapeFunc_2();
void hknpCastShapeFuncs_shapeCastFlipped_3();
void hknpCastShapeFuncs_castShapeFunc_3();
void hknpCastShapeFuncs_shapeCastFlipped_4();
void hknpCastShapeFuncs_castShapeFunc_4();
void hknpCastShapeFuncs_shapeCastFlipped_5();
void hknpCastShapeFuncs_castShapeFunc_5();
void unwrapMaskedShapeShapeCastFunc();
void unwrapMaskedShapeShapeCastFunc_2();
void unwrapLodShapeShapeCastFunc();
void unwrapLodShapeShapeCastFunc_2();
void unwrapScaledConvexShapeShapeCastFunc();
void unwrapScaledConvexShapeShapeCastFunc_2();
void unwrapMaskedShapeShapeCastFunc_3();
void unwrapLodShapeShapeCastFunc_3();
void unwrapScaledConvexShapeShapeCastFunc_3();
}

typedef void (*DispatchFn_140250ab0)();

struct DispatchTable_140250ab0 {
    DispatchFn_140250ab0 entries[11][11];

    inline void set(int mask, int a, int b, DispatchFn_140250ab0 fn) {
        int req = (1 << a) | (1 << b);
        if ((mask & req) == req) {
            entries[a][b] = fn;
        }
    }

    inline void setSymmetric(int mask, int a, int b, DispatchFn_140250ab0 fnAB, DispatchFn_140250ab0 fnBA) {
        set(mask, a, b, fnAB);
        set(mask, b, a, fnBA);
    }
};

static __forceinline void SetCastBlock_140250ab0(int shapeMask, DispatchTable_140250ab0& table, int col, DispatchFn_140250ab0 fnPair1, DispatchFn_140250ab0 fnCol) {
    int bit = 1 << col;
    if (shapeMask & bit) {
        for (int i = 0; i < 10; ++i) {
            if (i == 1) {
                table.set(shapeMask, col, 1, fnPair1);
            }
            table.set(shapeMask, i, col, fnCol);
        }
    }
}

// Initializes the 11x11 Havok shape-cast dispatch table from the enabled shape type bitmask.
// src: reasoned name
void InitializeCastShapeFunctions_140250ab0(int shapeMask, DispatchTable_140250ab0& table) {
    for (int i = 0; i < 11; ++i) {
        for (int j = 0; j < 11; ++j) {
            table.set(-1, i, j, notImplementedShapeCast);
        }
        table.set(-1, i, 0, nopShapeCast);
        table.set(-1, 0, i, nopShapeCast);
    }
    table.set(shapeMask, 1, 1, hknpCastShapeFuncs_castShapeConvex);

    SetCastBlock_140250ab0(shapeMask, table, 6, hknpCastShapeFuncs_shapeCastFlipped, hknpCastShapeFuncs_castShapeFunc);
    SetCastBlock_140250ab0(shapeMask, table, 2, hknpCastShapeFuncs_shapeCastFlipped_2, hknpCastShapeFuncs_castShapeFunc_2);
    SetCastBlock_140250ab0(shapeMask, table, 3, hknpCastShapeFuncs_shapeCastFlipped_3, hknpCastShapeFuncs_castShapeFunc_3);
    SetCastBlock_140250ab0(shapeMask, table, 4, hknpCastShapeFuncs_shapeCastFlipped_4, hknpCastShapeFuncs_castShapeFunc_4);
    SetCastBlock_140250ab0(shapeMask, table, 5, hknpCastShapeFuncs_shapeCastFlipped_5, hknpCastShapeFuncs_castShapeFunc_5);

    for (int i = 0; i < 11; ++i) {
        table.setSymmetric(shapeMask, 8, i, unwrapMaskedShapeShapeCastFunc, unwrapMaskedShapeShapeCastFunc_2);
        table.setSymmetric(shapeMask, 7, i, unwrapLodShapeShapeCastFunc, unwrapLodShapeShapeCastFunc_2);
        table.setSymmetric(shapeMask, 9, i, unwrapScaledConvexShapeShapeCastFunc, unwrapScaledConvexShapeShapeCastFunc_2);
    }
    table.set(shapeMask, 8, 8, unwrapMaskedShapeShapeCastFunc_3);
    table.set(shapeMask, 7, 7, unwrapLodShapeShapeCastFunc_3);
    table.set(shapeMask, 9, 9, unwrapScaledConvexShapeShapeCastFunc_3);
}
}   // namespace f4m_140250ab0

// @f4 0x140250dc0
// `anonymous namespace'::_initializeUnwrapClosestPointsFunctions   hknpcollisionquerydispatcher.inl:955
namespace f4m_140250dd0 {
class hknpCollisionQueryContext;
struct hknpClosestPointsQuery;
struct hknpShapeQueryInfo;
class hknpShape;
struct hknpQueryFilterData;
class hkTransformf;
class hknpCollisionQueryCollector;

class hknpCollisionQueryDispatcherBase
{
public:
    enum
    {
        kShapeTypeCount = 11  // reasoned name: row length of the table
    };

    template <class FUNC>
    struct DispatchTable
    {
        FUNC aFunctions[kShapeTypeCount][kShapeTypeCount];  // reasoned name; [shape type A][shape type B]
    };
};

typedef void (*ClosestPointsHandler)(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
                              const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                              const hkTransformf&, bool, hknpCollisionQueryCollector*);

void unwrapMaskedShapeClosestPointsFunc(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void unwrapMaskedShapeClosestPointsFunc_2(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void unwrapLodShapeClosestPointsFunc(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void unwrapLodShapeClosestPointsFunc_2(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeClosestPointsFunc(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeClosestPointsFunc_2(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void unwrapMaskedShapeClosestPointsFunc_3(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void unwrapLodShapeClosestPointsFunc_3(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeClosestPointsFunc_3(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);

namespace
{
// Sets one table entry when both shape types are in shapeMask (reasoned helper name).
inline void SetPairFunction(hknpCollisionQueryDispatcherBase::DispatchTable<ClosestPointsHandler>& dispatchTable,
                         unsigned int shapeMask, int typeA, int typeB, ClosestPointsHandler func)
{
    unsigned int pairMask = (1 << typeA) | (1 << typeB);
    if ((shapeMask & pairMask) == pairMask)
        dispatchTable.aFunctions[typeA][typeB] = func;
}

// Fills the shape cast dispatch table for the shape types 7, 8 and 9 (paired with every type) when both
// types of a pair are in shapeMask.
// src: PC_PDB_2019 0x140250dd0
void _initializeUnwrapClosestPointsHandlertions(
    unsigned int shapeMask, hknpCollisionQueryDispatcherBase::DispatchTable<ClosestPointsHandler>& dispatchTable)
{
    for (int i = 0; i < hknpCollisionQueryDispatcherBase::kShapeTypeCount; ++i)
    {
        SetPairFunction(dispatchTable, shapeMask, 8, i, unwrapMaskedShapeClosestPointsFunc);
        SetPairFunction(dispatchTable, shapeMask, i, 8, unwrapMaskedShapeClosestPointsFunc_2);
        SetPairFunction(dispatchTable, shapeMask, 7, i, unwrapLodShapeClosestPointsFunc);
        SetPairFunction(dispatchTable, shapeMask, i, 7, unwrapLodShapeClosestPointsFunc_2);
        SetPairFunction(dispatchTable, shapeMask, 9, i, unwrapScaledConvexShapeClosestPointsFunc);
        SetPairFunction(dispatchTable, shapeMask, i, 9, unwrapScaledConvexShapeClosestPointsFunc_2);
    }

    SetPairFunction(dispatchTable, shapeMask, 8, 8, unwrapMaskedShapeClosestPointsFunc_3);
    SetPairFunction(dispatchTable, shapeMask, 7, 7, unwrapLodShapeClosestPointsFunc_3);
    SetPairFunction(dispatchTable, shapeMask, 9, 9, unwrapScaledConvexShapeClosestPointsFunc_3);
}
}
}   // namespace f4m_140250dd0

// @f4 0x140250ef0
// `anonymous namespace'::_initializeUnwrapShapeCastFunctions   hknpcollisionquerydispatcher.inl:983
namespace f4m_140250f00 {
class hknpCollisionQueryContext;
struct hknpShapeCastQuery;
struct hknpShapeQueryInfo;
class hknpShape;
struct hknpQueryFilterData;
class hkTransformf;
class hknpCollisionQueryCollector;

class hknpCollisionQueryDispatcherBase
{
public:
    enum
    {
        kShapeTypeCount = 11  // reasoned name: row length of the table
    };

    template <class FUNC>
    struct DispatchTable
    {
        FUNC aFunctions[kShapeTypeCount][kShapeTypeCount];  // reasoned name; [shape type A][shape type B]
    };
};

typedef void (*ShapeCastFunc)(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&,
                              const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                              const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

void unwrapMaskedShapeShapeCastFunc(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapMaskedShapeShapeCastFunc_2(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapLodShapeShapeCastFunc(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapLodShapeShapeCastFunc_2(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeShapeCastFunc(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeShapeCastFunc_2(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapMaskedShapeShapeCastFunc_3(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapLodShapeShapeCastFunc_3(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeShapeCastFunc_3(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

namespace
{
// Sets one table entry when both shape types are in shapeMask (reasoned helper name).
inline void SetPairFunction(hknpCollisionQueryDispatcherBase::DispatchTable<ShapeCastFunc>& dispatchTable,
                         unsigned int shapeMask, int typeA, int typeB, ShapeCastFunc func)
{
    unsigned int pairMask = (1 << typeA) | (1 << typeB);
    if ((shapeMask & pairMask) == pairMask)
        dispatchTable.aFunctions[typeA][typeB] = func;
}

// Fills the shape cast dispatch table for the shape types 7, 8 and 9 (paired with every type) when both
// types of a pair are in shapeMask.
// src: PC_PDB_2019 0x140250f00
void _initializeUnwrapShapeCastFunctions(
    unsigned int shapeMask, hknpCollisionQueryDispatcherBase::DispatchTable<ShapeCastFunc>& dispatchTable)
{
    for (int i = 0; i < hknpCollisionQueryDispatcherBase::kShapeTypeCount; ++i)
    {
        SetPairFunction(dispatchTable, shapeMask, 8, i, unwrapMaskedShapeShapeCastFunc);
        SetPairFunction(dispatchTable, shapeMask, i, 8, unwrapMaskedShapeShapeCastFunc_2);
        SetPairFunction(dispatchTable, shapeMask, 7, i, unwrapLodShapeShapeCastFunc);
        SetPairFunction(dispatchTable, shapeMask, i, 7, unwrapLodShapeShapeCastFunc_2);
        SetPairFunction(dispatchTable, shapeMask, 9, i, unwrapScaledConvexShapeShapeCastFunc);
        SetPairFunction(dispatchTable, shapeMask, i, 9, unwrapScaledConvexShapeShapeCastFunc_2);
    }

    SetPairFunction(dispatchTable, shapeMask, 8, 8, unwrapMaskedShapeShapeCastFunc_3);
    SetPairFunction(dispatchTable, shapeMask, 7, 7, unwrapLodShapeShapeCastFunc_3);
    SetPairFunction(dispatchTable, shapeMask, 9, 9, unwrapScaledConvexShapeShapeCastFunc_3);
}
}
}   // namespace f4m_140250f00
