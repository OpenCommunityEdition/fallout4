#pragma once
#include "havok/common/base/container/array/hkfixedinplacearray.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/geometryutilities/misc/hkgeometryutils.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h"
#include "havok/geometry/internal/datastructures/statictree/hkcdstatictree.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/bitfield/hkbitfield.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkSimdFloat32;
class hkVector4f;
struct hkContainerHeapAllocator;
struct hkGeometry;
struct hkInternalClassMember;
struct hkcdRay;
struct hkcdSimdTree;
struct hknpCompressedMeshShapeTreeDataRun;
struct hknpCompressedMeshShapeTreeDataRunData;
template <class T, class U, int V, int W> struct hkcdStaticMeshTreeCommonConfig;
template <class T, class U> struct hkcdStaticMeshTree;
namespace hkTrait { template <int T> struct TraitBool; }
namespace hkcdDynamicTree { struct DynamicStoragePtr; }
namespace hkcdStaticTree { class DynamicStorage4; class DynamicStorage5; }

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5> {
    template <class T, int U, int V>
    struct VertexCODEC {
        typedef T Type;
        static void setupParameters(const hkAabb & aabb, hkcdStaticMeshTreeBase::CodecParameters & config);
        static void encode(const hkAabb & aabb, const hkVector4f & vertex, T & output);
        static void decode(const hkcdStaticMeshTreeBase::CodecParameters & config, const T & vertex, hkVector4f & output);
        static void decode(const hkAabb & config, const T & vertex, hkVector4f & output);
        static void roundTrip(const hkAabb & aabb, const hkVector4f & vertexIn, hkVector4f & vertexOut);
    };
    enum CompressionMode {
        CM_GLOBAL,
        CM_LOCAL_4,
        CM_LOCAL_2,
        CM_AUTO,
    };
    struct CodecParameters {
        CodecParameters();
        void load(const float * data);
        void store(float * data) const;
        hkVector4f m_origin;  // 0x0
        hkVector4f m_scale;  // 0x10
    };
    template <class T>
    struct PrimitiveDataRunBase {
        typedef T TriangleData;
        char operator==(const hkTrait::TraitBool<1> &) const;
        static const hkClass & staticClass();
        const T & getValue() const;
        void setValue(const T & value);
        int getIndex() const;
        void setIndex(int index);
        int getCount() const;
        void setCount(int count);
        static const hkInternalClassMember Members[0];
    private:
        T m_value;
        unsigned char m_index;
        unsigned char m_count;
    };
    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4> {
        struct SharedVertices {
            char operator==(const hkTrait::TraitBool<1> &) const;
            static const hkClass & staticClass();
            unsigned int getFirstShared() const;
            void setFirstShared(unsigned int value);
            unsigned int getFirstLocal() const;
            void setFirstLocal(unsigned int value);
            static const hkInternalClassMember Members[0];
        private:
            unsigned int m_data;  // 0x0
        };
        struct Primitives {
            char operator==(const hkTrait::TraitBool<1> &) const;
            static const hkClass & staticClass();
            unsigned int getFirst() const;
            void setFirst(unsigned int value);
            unsigned int getCount() const;
            void setCount(unsigned int value);
            static const hkInternalClassMember Members[0];
        private:
            unsigned int m_data;  // 0x0
        };
        struct DataRuns {
            char operator==(const hkTrait::TraitBool<1> &) const;
            static const hkClass & staticClass();
            unsigned int getFirst() const;
            void setFirst(unsigned int value);
            unsigned int getCount() const;
            void setCount(unsigned int value);
            static const hkInternalClassMember Members[0];
        private:
            unsigned int m_data;  // 0x0
        };
        enum Flags {
            SF_REQUIRE_TREE = 1,
        };
        static const hkClass & staticClass();
        static void * operator new(unsigned __int64 n, void * p);
        static void * operator new(unsigned __int64);
        static void operator delete(void * p, void * nbytes);
        static void operator delete(void * p, unsigned __int64 nbytes);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        Section(hkFinishLoadedObjectFlag f);
        Section();
        static const hkInternalClassMember Members[0];
        float m_codecParms[6];  // 0x30
        unsigned int m_firstPackedVertex;  // 0x48
        hkcdStaticMeshTreeBase::Section::SharedVertices m_sharedVertices;  // 0x4c
        hkcdStaticMeshTreeBase::Section::Primitives m_primitives;  // 0x50
        hkcdStaticMeshTreeBase::Section::DataRuns m_dataRuns;  // 0x54
        unsigned char m_numPackedVertices;  // 0x58
        unsigned char m_numSharedIndices;  // 0x59
        unsigned short m_leafIndex;  // 0x5a
        unsigned char m_page;  // 0x5c
        unsigned char m_flags;  // 0x5d
        unsigned char m_layerData;  // 0x5e
        unsigned char m_unusedData;  // 0x5f
    };
    struct Primitive {
        enum Type {
            INVALID,
            TRIANGLE,
            QUAD,
            CUSTOM,
            NUM_TYPES,
        };
        char operator==(const hkTrait::TraitBool<1> &) const;
        static const hkClass & staticClass();
        static hkcdStaticMeshTreeBase::Primitive::Type getType(int a, int b, int c, int d);
        hkcdStaticMeshTreeBase::Primitive::Type getType() const;
        int getNumTriangles() const;
        static const hkInternalClassMember Members[0];
        static const int g_typeToNumTriangles[4];
        unsigned char m_indices[4];  // 0x0
    };
    struct Edge {
        Edge(unsigned int key, unsigned int idx);
        Edge();
        bool isValid() const;
        unsigned int Uid() const;
        bool operator==(const hkcdStaticMeshTreeBase::Edge &) const;
        bool operator!=(const hkcdStaticMeshTreeBase::Edge &) const;
        unsigned int m_key : 30;  // 0x0
        unsigned int m_idx : 2;  // 0x0
    };
    struct Links {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkcdStaticMeshTreeBase::Edge m_links[3];  // 0x0
    };
    struct Connectivity {
        struct SectionHeader {
            unsigned int m_baseLocal;  // 0x0
            unsigned int m_baseGlobal;  // 0x4
        };
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        void reset();
        int getMemoryFootPrint() const;
        hkcdStaticMeshTreeBase::Edge next(const hkcdStaticMeshTreeBase::Edge &) const;
        hkcdStaticMeshTreeBase::Edge prev(const hkcdStaticMeshTreeBase::Edge &) const;
        hkcdStaticMeshTreeBase::Edge link(const hkcdStaticMeshTreeBase::Edge & e) const;
        hkcdStaticMeshTreeBase::Edge master(const hkcdStaticMeshTreeBase::Edge &) const;
        bool isMaster(const hkcdStaticMeshTreeBase::Edge &) const;
        bool isBound(const hkcdStaticMeshTreeBase::Edge &) const;
        hkcdStaticMeshTreeBase::Primitive::Type getPrimitiveType(unsigned int key) const;
        hkArray<hkcdStaticMeshTreeBase::Connectivity::SectionHeader, hkContainerHeapAllocator> m_headers;  // 0x0
        hkArray<unsigned char, hkContainerHeapAllocator> m_localLinks;  // 0x10
        hkArray<unsigned int, hkContainerHeapAllocator> m_globalLinks;  // 0x20
    };
    struct ExpandedPrimitiveKey {
        ExpandedPrimitiveKey(unsigned int primitiveKey);
        ExpandedPrimitiveKey();
        void setPrimitiveKey(unsigned int primitiveKey);
        unsigned int getPrimitiveKey() const;
        bool isValid() const;
        int m_section;  // 0x0
        int m_primitive;  // 0x4
        int m_triangle;  // 0x8
    };
    struct MemoryStatistics {
        int m_collisionSize;  // 0x0
        int m_geometrySize;  // 0x4
        int m_dataSize;  // 0x8
        int m_totalSize;  // 0xc
    };
    struct BuildMapping {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkArray<unsigned int, hkContainerHeapAllocator> m_triangleIndexToKey;  // 0x0
        hkArray<unsigned int, hkContainerHeapAllocator> m_customIndexToKey;  // 0x10
        hkArray<unsigned char, hkContainerHeapAllocator> m_triangleVertexRotations;  // 0x20
    };
    struct BuildCustomInfos {
        BuildCustomInfos();
        hkAabb m_aabb;  // 0x0
        int m_numVertices;  // 0x20
        int m_customType;  // 0x24
        unsigned char m_layerData;  // 0x28
        hkFixedInplaceArray<unsigned short, 3> m_tags;  // 0x2c
        float m_maxError;  // 0x38
        hkcdStaticMeshTreeBase::CompressionMode m_compression;  // 0x3c
    };
    struct BuildConfig {
        enum VertexFlags {
            VTF_FORCE_SHARED = 1,
        };
        enum Vrp {
            VRP_EMBED_ADAPTIVE,
            VRP_EMBED_GLOBAL,
            VRP_EXTERN,
        };
        enum Pbd {
            PBD_IGNORE,
            PBD_MARK,
            PBD_REMOVE,
        };
        enum Verbosity {
            VRB_NONE,
            VRB_MESSAGES,
            VRB_STATS,
            VRB_ALL,
        };
        BuildConfig();
        hkBool m_globalOptimizations;  // 0x0
        hkBool m_compactData;  // 0x1
        hkBool m_forceConvexQuads;  // 0x2
        hkBool m_preserveVertexOrder;  // 0x3
        hkBool m_vertexHasFlags;  // 0x4
        int m_balanceThreshold;  // 0x8
        hkcdStaticMeshTreeBase::BuildConfig::Vrp m_vrp;  // 0xc
        hkcdStaticMeshTreeBase::BuildConfig::Pbd m_pbd;  // 0x10
        int m_verbosity;  // 0x14
        hkBool m_weldVertices;  // 0x18
        float m_weldTolerance;  // 0x1c
        float m_convexRadius;  // 0x20
        float m_degenerateTolerance;  // 0x24
        float m_maxCompressionError;  // 0x28
    };
    typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5> ParentTree;
    typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4> SectionTree;
    typedef hkArray<unsigned int, hkContainerHeapAllocator> Filter;
    typedef hkFixedInplaceArray<unsigned short, 3> BuildTagList;
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64 n, void * p);
    static void * operator new(unsigned __int64);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
protected:
    hkcdStaticMeshTreeBase();
public:
    hkcdStaticMeshTreeBase(hkFinishLoadedObjectFlag f);
    const hkcdStaticMeshTreeBase::Section & getLeafTree(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext & context) const;
    void initializeFilter(hkArray<unsigned int, hkContainerHeapAllocator> & filter) const;
    void setKeyFilter(hkArray<unsigned int, hkContainerHeapAllocator> & filter, unsigned int key, bool enable) const;
    bool getKeyFilter(const hkArray<unsigned int, hkContainerHeapAllocator> & filter, unsigned int key) const;
    void setSectionFilter(hkArray<unsigned int, hkContainerHeapAllocator> & filter, int section, bool enable) const;
    bool getSectionFilter(const hkArray<unsigned int, hkContainerHeapAllocator> & filter, int section) const;
    bool commitFilterChanges(hkArray<unsigned int, hkContainerHeapAllocator> & filter) const;
    unsigned int getNodeFilter(const hkArray<unsigned int, hkContainerHeapAllocator> & filter, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext & node) const;
    unsigned int getPrimitiveFilter(const hkArray<unsigned int, hkContainerHeapAllocator> &, int, int) const;
    static void planeEquation(const hkVector4f &, const hkVector4f &, const hkVector4f &, hkVector4f &);
    static const hkInternalClassMember Members[0];
    static unsigned char s_aabbShaftsTable[32][17];
    static const hkSimdFloat32 s_zeroDistance;
    int m_numPrimitiveKeys;  // 0x30
    int m_bitsPerKey;  // 0x34
    unsigned int m_maxKeyValue;  // 0x38
    hkArray<hkcdStaticMeshTreeBase::Section, hkContainerHeapAllocator> m_sections;  // 0x40
    hkArray<hkcdStaticMeshTreeBase::Primitive, hkContainerHeapAllocator> m_primitives;  // 0x50
    hkArray<unsigned short, hkContainerHeapAllocator> m_sharedVerticesIndex;  // 0x60
};

template <class T, class U>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase {
    template <class V>
    struct BuildGeometryProvider : public hkGeometryUtils::IVertices {
        // TODO BuildGeometryProvider: DEPENDENT BuildGeometryProvider(const V &)
        // TODO overrideDomain: DEPENDENT overrideDomain(hkAabb &)
        // TODO getNumVertices: DEPENDENT getNumVertices()
        // TODO getNumTriangles: DEPENDENT getNumTriangles()
        // TODO getVertex: DEPENDENT getVertex(DEPENDENT, hkVector4f &)
        // TODO getIndices: DEPENDENT getIndices(DEPENDENT, DEPENDENT *)
        // TODO getTriangleLayerData: DEPENDENT getTriangleLayerData(DEPENDENT)
        // TODO getNumCustomPrimitives: DEPENDENT getNumCustomPrimitives()
        // TODO getCustomPrimitiveInfos: DEPENDENT getCustomPrimitiveInfos(DEPENDENT, hkcdStaticMeshTreeBase::BuildCustomInfos &)
        // TODO getCustomPrimitiveVertex: DEPENDENT getCustomPrimitiveVertex(DEPENDENT, DEPENDENT, hkVector4f &)
        // TODO getVertices: DEPENDENT getVertices(DEPENDENT, hkVector4f *)
        // TODO getIndex: DEPENDENT getIndex(DEPENDENT, DEPENDENT)
        // TODO isValid: DEPENDENT isValid(DEPENDENT)
        // TODO setValid: DEPENDENT setValid(DEPENDENT)
        // TODO clrValid: DEPENDENT clrValid(DEPENDENT)
        // TODO m_vMap: its type differs between instantiations, such as ?
        const V & m_provider;
        hkBitField m_validTriangles;
    };
    struct DynamicTree : public hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> {
    };
    struct EdgeBase {
        // TODO EdgeBase: DEPENDENT EdgeBase(DEPENDENT, DEPENDENT)
        // TODO EdgeBase: DEPENDENT EdgeBase()
        // TODO t: DEPENDENT t()
        // TODO s: DEPENDENT s(DEPENDENT)
        // TODO s: DEPENDENT s()
        // TODO m_t: its type differs between instantiations, such as unsigned int
        // TODO m_s: its type differs between instantiations, such as unsigned int
    };
    struct HalfEdge {
        // TODO HalfEdge: DEPENDENT HalfEdge(DEPENDENT, DEPENDENT, DEPENDENT, DEPENDENT)
        // TODO HalfEdge: DEPENDENT HalfEdge()
        // TODO operator<: DEPENDENT operator<(const hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::HalfEdge &)
        // TODO operator==: DEPENDENT operator==(const hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::HalfEdge &)
        // TODO compare: DEPENDENT compare(const hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::HalfEdge &)
        // TODO m_va: its type differs between instantiations, such as int
        // TODO m_vb: its type differs between instantiations, such as int
        hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::EdgeBase m_e;
    };
    struct Quad {
        // TODO Quad: DEPENDENT Quad()
        // TODO operator<: DEPENDENT operator<(const hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::Quad &)
        // TODO m_value: its type differs between instantiations, such as float
        hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::EdgeBase m_edges[2];
    };
    struct PrimitiveMap {
        // TODO m_sources: its type differs between instantiations, such as ?
    };
    struct DataSorter {
        // TODO DataSorter: DEPENDENT DataSorter(const hknpCompressedMeshShapeTreeDataRunData *)
        // TODO DataSorter: DEPENDENT DataSorter()
        // TODO operator(): DEPENDENT operator()(DEPENDENT, DEPENDENT)
        const hknpCompressedMeshShapeTreeDataRunData * m_data;
    };
    struct SubTree {
        template <class V>
        struct VertexCounter {
            // TODO VertexCounter: DEPENDENT VertexCounter(const V &, const hkArray<hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::Quad, hkContainerHeapAllocator> &)
            // TODO m_vertices: its type differs between instantiations, such as ?
            const V & m_provider;
            const hkArray<hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::Quad, hkContainerHeapAllocator> & m_quads;
        };
        // TODO SubTree: DEPENDENT SubTree(const hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::DynamicTree &, DEPENDENT, DEPENDENT)
        // TODO SubTree: DEPENDENT SubTree()
        // TODO m_node: its type differs between instantiations, such as unsigned __int64
        // TODO m_layer: its type differs between instantiations, such as int
        // TODO m_numLeaves: its type differs between instantiations, such as int
        // TODO m_numVertices: its type differs between instantiations, such as int
    };
    struct BranchLeavesRemapCollector {
        // TODO BranchLeavesRemapCollector: DEPENDENT BranchLeavesRemapCollector()
        // TODO m_index: its type differs between instantiations, such as int
    };
    struct BuildEdge {
        // TODO operator==: DEPENDENT operator==(const hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::BuildEdge &)
        // TODO m_vertices: its type differs between instantiations, such as ?
        // TODO m_key: its type differs between instantiations, such as unsigned int
        // TODO m_idx: its type differs between instantiations, such as unsigned int
    };
    struct RootToSectionData {
        // TODO operator new: DEPENDENT * operator new(DEPENDENT, DEPENDENT *)
        // TODO operator new: DEPENDENT * operator new(DEPENDENT)
        // TODO operator delete: DEPENDENT operator delete(DEPENDENT *, DEPENDENT *)
        // TODO operator delete: DEPENDENT operator delete(DEPENDENT *, DEPENDENT)
        // TODO operator new[]: DEPENDENT * operator new[](DEPENDENT, DEPENDENT *)
        // TODO operator delete[]: DEPENDENT operator delete[](DEPENDENT *, DEPENDENT *)
        // TODO RootToSectionData: DEPENDENT RootToSectionData()
        // TODO numPrimitives: DEPENDENT numPrimitives()
        // TODO m_data: its type differs between instantiations, such as ?
        // TODO m_leaves: its type differs between instantiations, such as ?
        hkAabb m_aabb;
    };
    struct LeavesDataCollector {
        // TODO LeavesDataCollector: DEPENDENT LeavesDataCollector(hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::RootToSectionData &)
        hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::RootToSectionData & m_rts;
    };
    struct VertexMap {
        // TODO operator new: DEPENDENT * operator new(DEPENDENT, DEPENDENT *)
        // TODO operator new: DEPENDENT * operator new(DEPENDENT)
        // TODO operator delete: DEPENDENT operator delete(DEPENDENT *, DEPENDENT *)
        // TODO operator delete: DEPENDENT operator delete(DEPENDENT *, DEPENDENT)
        // TODO operator new[]: DEPENDENT * operator new[](DEPENDENT, DEPENDENT *)
        // TODO operator delete[]: DEPENDENT operator delete[](DEPENDENT *, DEPENDENT *)
        // TODO VertexMap: DEPENDENT VertexMap()
        // TODO m_section: its type differs between instantiations, such as int
        // TODO m_index: its type differs between instantiations, such as int
    };
    struct Utilities {
        struct QuantizersInfos {
            // TODO QuantizersInfos: DEPENDENT QuantizersInfos()
            // TODO m_size: its type differs between instantiations, such as ?
            // TODO m_count: its type differs between instantiations, such as ?
            // TODO m_numTags: its type differs between instantiations, such as int
        };
        static hkSimdFloat32 volume(const hkAabb &);
        static hkSimdFloat32 surface(const hkAabb &);
        static hkSimdFloat32 intersectionSurface(const hkAabb &, const hkAabb &);
    };
    struct Decoder {
        // TODO initialize: DEPENDENT initialize(const hkcdStaticMeshTree<T, U> *)
        // TODO setSection: DEPENDENT setSection(const hkcdStaticMeshTreeBase::Section *&)
        // TODO setSection: DEPENDENT setSection(DEPENDENT, DEPENDENT)
        // TODO getSection: DEPENDENT getSection()
        // TODO decodeVertex: DEPENDENT decodeVertex(DEPENDENT, DEPENDENT, DEPENDENT &)
        // TODO decodeVertex: DEPENDENT decodeVertex(DEPENDENT, DEPENDENT &)
        // TODO decodeVertex: DEPENDENT decodeVertex(DEPENDENT, DEPENDENT, hkVector4f &)
        // TODO decodeVertex: DEPENDENT decodeVertex(DEPENDENT, hkVector4f &)
        // TODO decodePrimitive: DEPENDENT decodePrimitive(DEPENDENT, DEPENDENT *)
        // TODO decodePrimitive: DEPENDENT decodePrimitive(DEPENDENT, hkVector4f *)
        // TODO decodePrimitiveFromKey: DEPENDENT decodePrimitiveFromKey(DEPENDENT, DEPENDENT *)
        // TODO decodePrimitiveFromKey: DEPENDENT decodePrimitiveFromKey(DEPENDENT, hkVector4f *)
        // TODO isPrimitiveTriangleOrQuad: DEPENDENT isPrimitiveTriangleOrQuad(DEPENDENT)
        // TODO getPrimitive: const hkcdStaticMeshTreeBase::Primitive * getPrimitive(DEPENDENT)
        // TODO getPrimitiveType: hkcdStaticMeshTreeBase::Primitive::Type getPrimitiveType(DEPENDENT)
        // TODO getPrimitiveKey: DEPENDENT getPrimitiveKey(DEPENDENT, DEPENDENT)
        // TODO getPrimitiveTriangleCount: DEPENDENT getPrimitiveTriangleCount(DEPENDENT)
        // TODO getPrimitiveVerticesIds: DEPENDENT getPrimitiveVerticesIds(DEPENDENT, DEPENDENT *)
        // TODO getCustomPrimitiveKey: DEPENDENT getCustomPrimitiveKey(DEPENDENT)
        // TODO getCustomPrimitiveType: DEPENDENT getCustomPrimitiveType(DEPENDENT)
        // TODO getCustomPrimitiveNumTags: DEPENDENT getCustomPrimitiveNumTags(DEPENDENT)
        // TODO getCustomPrimitiveCompressionMode: hkcdStaticMeshTreeBase::CompressionMode getCustomPrimitiveCompressionMode(DEPENDENT)
        // TODO getCustomPrimitiveNumVertices: DEPENDENT getCustomPrimitiveNumVertices(DEPENDENT)
        // TODO getCustomPrimitiveVertices: DEPENDENT getCustomPrimitiveVertices(DEPENDENT, const hkAabb &, hkVector4f *, DEPENDENT)
        // TODO getPrimitiveData: hknpCompressedMeshShapeTreeDataRunData getPrimitiveData(DEPENDENT)
        // TODO getPrimitiveAabb: DEPENDENT getPrimitiveAabb(DEPENDENT, hkAabb &)
        // TODO isPrimitiveValid: DEPENDENT isPrimitiveValid(DEPENDENT)
        // TODO waitForCompletion: DEPENDENT waitForCompletion()
        // TODO m_packedVertices: its type differs between instantiations, such as ?
        // TODO m_sharedVertices: its type differs between instantiations, such as ?
        // TODO m_sharedVerticesIndex: its type differs between instantiations, such as ?
        // TODO m_firstSharedIndex: its type differs between instantiations, such as int
        // TODO m_sectionIndex: its type differs between instantiations, such as int
        // TODO m_nodeSectionIndex: its type differs between instantiations, such as int
        hkcdStaticMeshTreeBase::CodecParameters m_sharedParms;
        hkcdStaticMeshTreeBase::CodecParameters m_packedParms;
        const hkcdStaticMeshTree<T, U> * m_mesh;
        const hkcdStaticMeshTreeBase::Section * m_section;
        const hkcdStaticMeshTreeBase::Primitive * m_primitives;
        const U * m_primitiveDataRuns;
    };
    struct Iterator : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::Decoder {
        enum Action {
            ACTION_INVALID,
            ACTION_NEXT_TRIANGLE,
            ACTION_NEXT_PRIMITIVE,
            ACTION_NEXT_SECTION,
        };
        // TODO Iterator: DEPENDENT Iterator(const hkcdStaticMeshTree<T, U> *)
        hkBool isValid() const;
        // TODO getKey: DEPENDENT getKey()
        hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::Iterator::Action nextTriangle();
        hkBool nextPrimitive();
        // TODO m_currentSection: its type differs between instantiations, such as int
        // TODO m_currentPrimitive: its type differs between instantiations, such as int
        // TODO m_currentTriangle: its type differs between instantiations, such as int
        hkBool m_valid;
    };
    struct CustomGeometryConverter {
        // TODO ~CustomGeometryConverter: DEPENDENT ~CustomGeometryConverter()
        // TODO isKeyConvertionAllowed: DEPENDENT isKeyConvertionAllowed(DEPENDENT)
        // TODO appendCustomPrimitiveToGeometry: DEPENDENT appendCustomPrimitiveToGeometry(const hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::Decoder &, DEPENDENT, hkGeometry &)
        // TODO appendVerticesAsConvexHull: DEPENDENT appendVerticesAsConvexHull(const hkVector4f *, DEPENDENT, DEPENDENT, hkGeometry &)
    };
    enum TriangleMaterial {
        TM_SET_FROM_TRIANGLE_DATA_TYPE,
        TM_SET_FROM_PRIMITIVE_KEY,
    };
    struct BaseUnaryQuery {
        // TODO BaseUnaryQuery: DEPENDENT BaseUnaryQuery(const hkcdStaticMeshTree<T, U> *)
        // TODO enterSubTree: DEPENDENT enterSubTree(const hkcdStaticMeshTree<T, U> &, const hkcdStaticMeshTreeBase::Section *&, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext &)
        // TODO leaveSubTree: DEPENDENT leaveSubTree(const hkcdStaticMeshTreeBase::Section &, const hkcdStaticMeshTree<T, U> &)
        hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::Decoder m_decoder;
    };
    struct BaseBinaryQuery {
        // TODO BaseBinaryQuery: DEPENDENT BaseBinaryQuery(const hkcdStaticMeshTree<T, U> *, const hkcdStaticMeshTree<T, U> *)
        // TODO enterSubTrees: DEPENDENT enterSubTrees(const hkcdStaticMeshTree<T, U> &, const hkcdStaticMeshTreeBase::Section *&, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext &, const hkcdStaticMeshTree<T, U> &, const hkcdStaticMeshTreeBase::Section *&, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext &)
        // TODO leaveSubTrees: DEPENDENT leaveSubTrees(const hkcdStaticMeshTreeBase::Section &, const hkcdStaticMeshTree<T, U> &, const hkcdStaticMeshTreeBase::Section &, const hkcdStaticMeshTree<T, U> &)
        hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::Decoder m_decoders[2];
    };
    typedef T CtConfig;
    typedef unsigned int PackedType;
    typedef unsigned __int64 SharedType;
    typedef U PrimitiveDataRun;
    typedef typename U::TriangleData TriangleDataType;
    typedef hkcdStaticMeshTreeBase::VertexCODEC<unsigned __int64, 21, 21> SharedCodec;
    typedef hkcdStaticMeshTreeBase::VertexCODEC<unsigned int, 11, 11> PackedCodec;
    typedef hkcdStaticMeshTreeBase::VertexCODEC<unsigned int, 11, 11> Local4Codec;
    typedef hkcdStaticMeshTreeBase::VertexCODEC<unsigned short, 5, 5> Local2Codec;
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64 n, void * p);
    static void * operator new(unsigned __int64);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void clear();
    int getMemoryFootPrint() const;
    int getMemoryFootPrint(hkcdStaticMeshTreeBase::MemoryStatistics & stats) const;
    unsigned int getFirstKey() const;
    unsigned int getNextKey(unsigned int primitiveKey) const;
    void getEdgeVertices(unsigned int, int, hkVector4f *) const;
    void getEdgeVertices(hkcdStaticMeshTreeBase::Edge, hkVector4f *) const;
    void getStart(hkcdStaticMeshTreeBase::Edge, hkVector4f *) const;
    void getEnd(hkcdStaticMeshTreeBase::Edge, hkVector4f *) const;
    void getApex(hkcdStaticMeshTreeBase::Edge, hkVector4f *) const;
    void getTriangleVertices(unsigned int primitiveKey, hkVector4f * verticesOut) const;
    int getQuadVertices(unsigned int primitiveKey, hkVector4f * verticesOut) const;
    typename U::TriangleData getPrimitiveData(unsigned int) const;
    hkcdStaticMeshTreeBase::Primitive::Type getPrimitiveType(unsigned int primitiveKey) const;
    bool build(const hkcdStaticMeshTreeBase::BuildConfig &, const hkGeometry &, const unsigned char *, hkcdStaticMeshTreeBase::BuildMapping &);
    bool build(const hkcdStaticMeshTreeBase::BuildConfig &, const hkGeometry &, hkcdStaticMeshTreeBase::BuildMapping &);
    void computeConnectivity(hkArray<hkcdStaticMeshTreeBase::Links, hkContainerHeapAllocator> & connectivity) const;
    void convertToGeometry(int sectionIndex, hkGeometry & geometry, const typename hkcdStaticMeshTree<T, U>::CustomGeometryConverter & gc, bool append, bool weld, typename hkcdStaticMeshTree<T, U>::TriangleMaterial tm) const;
    void convertToGeometry(hkGeometry & geometry, const typename hkcdStaticMeshTree<T, U>::CustomGeometryConverter & gc, bool append, bool weld, typename hkcdStaticMeshTree<T, U>::TriangleMaterial tm) const;
    void buildSimdTree(hkcdSimdTree & treeOut) const;
    unsigned int rayCast(hkcdRay &, const hkcdSimdTree &, hkBool, hkBool, hkVector4f *) const;
    unsigned int rayCast(hkcdRay &, hkBool, hkVector4f *) const;
    unsigned int unsignedDistanceWithNmp(const hkVector4f &, hkVector4f &, hkSimdFloat32 &, unsigned int, hkVector4f *, const hkcdSimdTree *) const;
    unsigned int unsignedDistanceFromPrimitiveKey(unsigned int, const hkVector4f &, hkVector4f &, hkVector4f *) const;
    unsigned int unsignedDistance(const hkVector4f &, int, const unsigned int *, hkVector4f &, hkVector4f *) const;
    unsigned int unsignedDistance(const hkVector4f &, hkVector4f &, hkVector4f *, const hkcdSimdTree *) const;
    unsigned int signedDistanceWithNmp(const hkcdStaticMeshTreeBase::Connectivity &, const hkVector4f &, hkVector4f &, hkSimdFloat32 &, unsigned int, hkVector4f *, const hkcdSimdTree *) const;
    unsigned int signedDistanceFromPrimitiveKey(unsigned int, const hkcdStaticMeshTreeBase::Connectivity &, const hkVector4f &, hkVector4f &, hkVector4f *) const;
    unsigned int signedDistance(const hkcdStaticMeshTreeBase::Connectivity &, const hkVector4f &, int, const unsigned int *, hkVector4f &, hkVector4f *) const;
    unsigned int signedDistance(const hkcdStaticMeshTreeBase::Connectivity &, const hkVector4f &, hkVector4f &, hkVector4f *, const hkcdSimdTree *) const;
    int computeSign(const hkVector4f &, unsigned int, const hkcdStaticMeshTreeBase::Connectivity &) const;
    int collectInRange(const hkVector4f &, unsigned int *, int) const;
    void computeNormal(unsigned int, const hkVector4f &, const hkVector4f &, hkVector4f *) const;
    unsigned int computeUnsignedProjectionDistanceToPrimitiveKey(unsigned int, const hkVector4f &, hkVector4f &) const;
    hkcdStaticMeshTree(hkFinishLoadedObjectFlag f);
    hkcdStaticMeshTree();
    static const hkInternalClassMember Members[0];
    hkArray<unsigned int, hkContainerHeapAllocator> m_packedVertices;
    hkArray<unsigned __int64, hkContainerHeapAllocator> m_sharedVertices;
    hkArray<U, hkContainerHeapAllocator> m_primitiveDataRuns;
};

template <class T, class U, int V, int W>
struct hkcdStaticMeshTreeCommonConfig {
    typedef T PACKED_TYPE;
    typedef U SHARED_TYPE;
};
