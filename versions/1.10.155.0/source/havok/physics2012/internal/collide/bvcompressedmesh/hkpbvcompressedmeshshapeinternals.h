#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h"
#include "havok/geometry/internal/datastructures/statictree/hkcdstatictree.h"
#include "havok/physics2012/internal/collide/bvcompressedmesh/hkpbvcompressedmeshshape.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkpBvCompressedMeshShapeCinfo;
class hkpCdBody;
class hkpRayHitCollector;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkcdRay;
struct hkpAabbCastCollector;
struct hkpShapeRayCastInput;
template <class T, class U, int V, int W> struct hkcdStaticMeshTreeCommonConfig;
namespace hkcdStaticTree { class DynamicStorage4; class DynamicStorage5; }

struct hkpBvCompressedMeshShapeTreeDataRun : public hkcdStaticMeshTreeBase::PrimitiveDataRunBase<unsigned int> {
    HK_DECLARE_POD_TYPE();
    static const hkClass &staticClass();
    static const hkInternalClassMember Members[];
};

struct hkpBvCompressedMeshShapeTree : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hkpBvCompressedMeshShapeTreeDataRun> {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpBvCompressedMeshShapeTree);
    static const hkClass &staticClass();
    hkpBvCompressedMeshShapeTree(hkFinishLoadedObjectFlag);
    hkpBvCompressedMeshShapeTree();
    static const hkInternalClassMember Members[];
};

struct __declspec(align(16)) hkpBvCompressedMeshShape_Internals : public hkpBvCompressedMeshShape {
    struct PrimitiveData {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(PrimitiveData);
        PrimitiveData(unsigned int);
        PrimitiveData();
        unsigned short getWeldingInfo() const;
        void setWeldingInfo(unsigned short);
        unsigned char getCollisionFilterInfoIndex() const;
        void setCollisionFilterInfoIndex(unsigned char);
        unsigned char getUserDataIndex() const;
        void setUserDataIndex(unsigned char);
        unsigned int m_data;
    };
    struct GeometryProvider {
        struct Cache {
            HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Cache);
            Cache();
            hkAabb m_aabb;
            hkArray<hkVector4f, hkContainerHeapAllocator> m_vertices;
        };
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(GeometryProvider);
        GeometryProvider(const hkpBvCompressedMeshShapeCinfo *, const hkArray<PrimitiveData, hkContainerHeapAllocator> &);
        ~GeometryProvider();
        void overrideDomain(hkAabb &) const;
        int getNumVertices() const;
        int getNumTriangles() const;
        void getVertex(int, hkVector4f &) const;
        void getIndices(int, int *) const;
        unsigned char getTriangleLayerData(int) const;
        int getNumCustomPrimitives() const;
        void getCustomPrimitiveInfos(int, hkcdStaticMeshTreeBase::BuildCustomInfos &) const;
        void getCustomPrimitiveVertex(int, int, hkVector4f &) const;
        const hkArray<PrimitiveData, hkContainerHeapAllocator> &m_primitiveData;
        const hkpBvCompressedMeshShapeCinfo *m_meshCInfo;
        hkArray<GeometryProvider::Cache *, hkContainerHeapAllocator> m_caches;
    };
    struct BaseQuery : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hkpBvCompressedMeshShapeTreeDataRun>::BaseUnaryQuery {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(BaseQuery);
        void initialize(const hkpBvCompressedMeshShapeTree *);
    };
    struct AabbCastQuery : public BaseQuery {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(AabbCastQuery);
        void initialize(const hkpBvCompressedMeshShapeTree *, hkpAabbCastCollector *);
        void processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext &, hkcdRay &);
        hkPadSpu<hkpAabbCastCollector *> m_collector;
    };
    struct AabbOverlaps : public BaseQuery {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(AabbOverlaps);
        void initialize(const hkpBvCompressedMeshShapeTree *, hkArray<unsigned int, hkContainerHeapAllocator> *);
        void processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext &);
        hkPadSpu<hkArray<unsigned int, hkContainerHeapAllocator> *> m_keysOut;
    };
    struct AabbOverlapsWithMaxHits : public BaseQuery {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(AabbOverlapsWithMaxHits);
        void initialize(const hkpBvCompressedMeshShapeTree *, unsigned int *, int);
        void processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext &);
        hkPadSpu<unsigned int *> m_keysOut;
        int m_maxHits;
        int m_numHits;
    };
    struct RayCastQuery : public BaseQuery {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(RayCastQuery);
        void initialize(const hkpBvCompressedMeshShape *, const hkpShapeRayCastInput *, const hkpCdBody *, hkpRayHitCollector *);
        unsigned int enterSubTree(const hkpBvCompressedMeshShapeTree &, const hkcdStaticMeshTreeBase::Section *&, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext &, hkcdRay &);
        void leaveSubTree(const hkcdStaticMeshTreeBase::Section &, const hkpBvCompressedMeshShapeTree &, const hkcdRay &) const;
        void processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext &, hkcdRay &);
        const hkpBvCompressedMeshShape *m_meshShape;
        const hkpShapeRayCastInput *m_input;
        unsigned int m_hitKey;
        hkVector4f m_normal;
        const hkpCdBody *m_body;
        hkpRayHitCollector *m_collector;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkpBvCompressedMeshShape_Internals);
    static const hkpBvCompressedMeshShapeTree &getMesh(const hkpBvCompressedMeshShape &);
    static hkpBvCompressedMeshShapeTree &getMesh(hkpBvCompressedMeshShape &);
    static short encode16(const float &);
    static float decode16(const short &);
    static void expandBoxVertices(hkVector4f *);
    static hkVector4f *getVertexBuffer();
private:
    hkpBvCompressedMeshShape_Internals(const hkpBvCompressedMeshShapeCinfo &);
};
