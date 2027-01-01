#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkfixedinplacearray.h"
#include "havok/common/base/container/bitfield/hkbitfield.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/geometryutilities/misc/hkgeometryutils.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h"
#include "havok/geometry/internal/datastructures/statictree/hkcdstatictree.h"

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
template <class CONFIG, class DATA_RUN> struct hkcdStaticMeshTree;
template <class LOCAL_TYPE, class SHARED_TYPE, int LOCAL_BITS, int SHARED_BITS> struct hkcdStaticMeshTreeCommonConfig;
namespace hkTrait { template <bool B> struct TraitBool; }
namespace hkcdDynamicTree { struct DynamicStoragePtr; }
namespace hkcdStaticTree { class DynamicStorage4; class DynamicStorage5; }

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5> {
    struct CodecParameters {
        CodecParameters() {
            m_origin.setZero();
            m_scale.setZero();
        }
        void load(const float *data) {
            m_origin.load<4, HK_IO_NATIVE_ALIGNED>(data);
            m_scale.load<3, HK_IO_NATIVE_ALIGNED>(data + 3);
            m_scale.zeroComponent<3>();
        }
        void store(float *data) const {
            m_origin.store<4, HK_IO_NATIVE_ALIGNED>(data);
            m_scale.store<3, HK_IO_NATIVE_ALIGNED>(data + 3);
        }
        hkVector4f m_origin;
        hkVector4f m_scale;
    };
    template <class T, class U>
    static int fetchIndex(int);
    template <class T, class U>
    static void swapBlocks(U *data, int numElements) {
        const int numBlocks = sizeof(U) / sizeof(T);
        for (int i = 0; i < numElements; ++i) {
            const U value = data[i];
            U swapped = 0;
            for (int j = 0; j < numBlocks; ++j) {
                reinterpret_cast<T *>(&swapped)[numBlocks - 1 - j] = reinterpret_cast<const T *>(&value)[j];
            }
            data[i] = swapped;
        }
    }
    template <class T>
    static int arraySizeInBytes(const hkArrayBase<T> &array) {
        return array.getSize() * sizeof(T);
    }
    template <class T, int N, int M>
    struct VertexCODEC {
        typedef T Type;
        static void setupParameters(const hkAabb &aabb, CodecParameters &config);
        static void encode(const hkAabb &aabb, const hkVector4f &vertex, T &output);
        static void decode(const CodecParameters &config, const T &vertex, hkVector4f &output);
        static void decode(const hkAabb &aabb, const T &vertex, hkVector4f &output);
        static void roundTrip(const hkAabb &aabb, const hkVector4f &vertexIn, hkVector4f &vertexOut);
    };
    enum CompressionMode {
        CM_GLOBAL,
        CM_LOCAL_4,
        CM_LOCAL_2,
        CM_AUTO,
    };
    template <class T>
    struct PrimitiveDataRunBase {
        typedef T TriangleData;
        char operator==(const hkTrait::TraitBool<1> &) const;
        static const hkClass &staticClass();
        const T &getValue() const { return m_value; }
        void setValue(const T &value) { m_value = value; }
        int getIndex() const { return m_index; }
        void setIndex(int index) { m_index = static_cast<unsigned char>(index); }
        int getCount() const { return m_count; }
        void setCount(int count) { m_count = static_cast<unsigned char>(count); }
        static const hkInternalClassMember Members[];
    private:
        T m_value;
        unsigned char m_index;
        unsigned char m_count;
    };
    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4> {
        struct SharedVertices {
            char operator==(const hkTrait::TraitBool<1> &) const;
            static const hkClass &staticClass();
            unsigned int getFirstShared() const { return m_data >> 8; }
            void setFirstShared(unsigned int value) {
                m_data &= ~0xFFFFFF00;
                m_data |= value << 8;
            }
            unsigned int getFirstLocal() const { return m_data & 0xFF; }
            void setFirstLocal(unsigned int value) {
                m_data = (m_data & ~0xFF) | value;
            }
            static const hkInternalClassMember Members[];
        private:
            unsigned int m_data;
        };
        struct Primitives {
            char operator==(const hkTrait::TraitBool<1> &) const;
            static const hkClass &staticClass();
            unsigned int getFirst() const { return m_data >> 8; }
            void setFirst(unsigned int value) {
                m_data &= ~0xFFFFFF00;
                m_data |= value << 8;
            }
            unsigned int getCount() const { return m_data & 0xFF; }
            void setCount(unsigned int value) {
                m_data = (m_data & ~0xFF) | value;
            }
            static const hkInternalClassMember Members[];
        private:
            unsigned int m_data;
        };
        struct DataRuns {
            char operator==(const hkTrait::TraitBool<1> &) const;
            static const hkClass &staticClass();
            unsigned int getFirst() const { return m_data >> 8; }
            void setFirst(unsigned int value) {
                m_data &= ~0xFFFFFF00;
                m_data |= value << 8;
            }
            unsigned int getCount() const { return m_data & 0xFF; }
            void setCount(unsigned int value) {
                m_data = (m_data & ~0xFF) | value;
            }
            static const hkInternalClassMember Members[];
        private:
            unsigned int m_data;
        };
        enum Flags {
            SF_REQUIRE_TREE = 1,
        };
        static const hkClass &staticClass();
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Section);
        Section(hkFinishLoadedObjectFlag flag) : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>(flag) {}
        Section();
        static const hkInternalClassMember Members[];
        float m_codecParms[6];
        unsigned int m_firstPackedVertex;
        Section::SharedVertices m_sharedVertices;
        Section::Primitives m_primitives;
        Section::DataRuns m_dataRuns;
        unsigned char m_numPackedVertices;
        unsigned char m_numSharedIndices;
        unsigned short m_leafIndex;
        unsigned char m_page;
        unsigned char m_flags;
        unsigned char m_layerData;
        unsigned char m_unusedData;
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
        static const hkClass &staticClass();
        // A triangle repeats its last index. What has the marker for indices is no primitive.
        static __forceinline Primitive::Type getType(int a, int b, int c, int d) {
            if (d == c) {
                return c == b ? CUSTOM : TRIANGLE;
            }
            return a == 0xDE && b == 0xAD && c == 0xDE && d == b ? INVALID : QUAD;
        }
        __forceinline Primitive::Type getType() const { return getType(m_indices[0], m_indices[1], m_indices[2], m_indices[3]); }
        __forceinline int getNumTriangles() const { return g_typeToNumTriangles[getType()]; }
        static const hkInternalClassMember Members[];
        static const int g_typeToNumTriangles[4];
        unsigned char m_indices[4];
    };
    struct Edge {
        Edge(unsigned int key, unsigned int idx) {
            m_key = key;
            m_idx = idx;
        }
        Edge();
        bool isValid() const;
        unsigned int Uid() const;
        bool operator==(const Edge &) const;
        bool operator!=(const Edge &) const;
        unsigned int m_key : 30;
        unsigned int m_idx : 2;
    };
    struct Links {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Links);
        Edge m_links[3];
    };
    struct Connectivity {
        struct SectionHeader {
            unsigned int m_baseLocal;
            unsigned int m_baseGlobal;
        };
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Connectivity);
        template <class T>
        void build(const T &);
        void reset();
        int getMemoryFootPrint() const;
        Edge next(const Edge &) const;
        Edge prev(const Edge &) const;
        Edge link(const Edge &e) const;
        Edge master(const Edge &) const;
        bool isMaster(const Edge &) const;
        bool isBound(const Edge &) const;
        Primitive::Type getPrimitiveType(unsigned int key) const;
        hkArray<Connectivity::SectionHeader, hkContainerHeapAllocator> m_headers;
        hkArray<unsigned char, hkContainerHeapAllocator> m_localLinks;
        hkArray<unsigned int, hkContainerHeapAllocator> m_globalLinks;
    };
    struct ExpandedPrimitiveKey {
        ExpandedPrimitiveKey(unsigned int primitiveKey) { setPrimitiveKey(primitiveKey); }
        ExpandedPrimitiveKey();
        void setPrimitiveKey(unsigned int primitiveKey) {
            m_section = primitiveKey >> 8;
            m_primitive = (primitiveKey >> 1) & 0x7F;
            m_triangle = primitiveKey & 1;
        }
        unsigned int getPrimitiveKey() const {
            return m_section >= 0 ? (m_section << 7 | m_primitive) << 1 | m_triangle : 0xFFFFFFFF;
        }
        bool isValid() const;
        int m_section;
        int m_primitive;
        int m_triangle;
    };
    struct MemoryStatistics {
        int m_collisionSize;
        int m_geometrySize;
        int m_dataSize;
        int m_totalSize;
    };
    struct BuildMapping {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(BuildMapping);
        hkArray<unsigned int, hkContainerHeapAllocator> m_triangleIndexToKey;
        hkArray<unsigned int, hkContainerHeapAllocator> m_customIndexToKey;
        hkArray<unsigned char, hkContainerHeapAllocator> m_triangleVertexRotations;
    };
    struct BuildCustomInfos {
        BuildCustomInfos() : m_numVertices(0), m_customType(0), m_layerData(0), m_maxError(3.40282e+38f), m_compression(CM_LOCAL_4) {
            m_aabb.setEmpty();
        }
        hkAabb m_aabb;
        int m_numVertices;
        int m_customType;
        unsigned char m_layerData;
        hkFixedInplaceArray<unsigned short, 3> m_tags;
        float m_maxError;
        CompressionMode m_compression;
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
        BuildConfig() :
            m_globalOptimizations(false), m_compactData(true), m_forceConvexQuads(false), m_preserveVertexOrder(false), m_vertexHasFlags(false), m_balanceThreshold(0),
            m_vrp(VRP_EMBED_ADAPTIVE), m_pbd(PBD_IGNORE), m_verbosity(VRB_NONE), m_weldVertices(true), m_weldTolerance(0.0f), m_convexRadius(0.0f), m_degenerateTolerance(0.0f),
            m_maxCompressionError(3.40282e+38f) {
        }
        hkBool m_globalOptimizations;
        hkBool m_compactData;
        hkBool m_forceConvexQuads;
        hkBool m_preserveVertexOrder;
        hkBool m_vertexHasFlags;
        int m_balanceThreshold;
        BuildConfig::Vrp m_vrp;
        BuildConfig::Pbd m_pbd;
        int m_verbosity;
        hkBool m_weldVertices;
        float m_weldTolerance;
        float m_convexRadius;
        float m_degenerateTolerance;
        float m_maxCompressionError;
    };
    typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5> ParentTree;
    typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4> SectionTree;
    typedef hkArray<unsigned int, hkContainerHeapAllocator> Filter;
    typedef hkFixedInplaceArray<unsigned short, 3> BuildTagList;
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkcdStaticMeshTreeBase);
protected:
    hkcdStaticMeshTreeBase() : m_numPrimitiveKeys(0), m_bitsPerKey(0) {}
public:
    hkcdStaticMeshTreeBase(hkFinishLoadedObjectFlag f);
    const Section &getLeafTree(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext &context) const {
        return m_sections[context->getData()];
    }
    void initializeFilter(hkArray<unsigned int, hkContainerHeapAllocator> &filter) const;
    void setKeyFilter(hkArray<unsigned int, hkContainerHeapAllocator> &filter, unsigned int key, bool enable) const;
    bool getKeyFilter(const hkArray<unsigned int, hkContainerHeapAllocator> &filter, unsigned int key) const;
    void setSectionFilter(hkArray<unsigned int, hkContainerHeapAllocator> &filter, int section, bool enable) const;
    bool getSectionFilter(const hkArray<unsigned int, hkContainerHeapAllocator> &filter, int section) const;
    bool commitFilterChanges(hkArray<unsigned int, hkContainerHeapAllocator> &filter) const;
    unsigned int getNodeFilter(const hkArray<unsigned int, hkContainerHeapAllocator> &filter, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext &node) const;
    unsigned int getPrimitiveFilter(const hkArray<unsigned int, hkContainerHeapAllocator> &, int, int) const;
    static void planeEquation(const hkVector4f &, const hkVector4f &, const hkVector4f &, hkVector4f &);
    static const hkInternalClassMember Members[];
    static unsigned char s_aabbShaftsTable[32][17];
    static const hkSimdFloat32 s_zeroDistance;
    int m_numPrimitiveKeys;
    int m_bitsPerKey;
    unsigned int m_maxKeyValue;
    hkArray<Section, hkContainerHeapAllocator> m_sections;
    hkArray<Primitive, hkContainerHeapAllocator> m_primitives;
    hkArray<unsigned short, hkContainerHeapAllocator> m_sharedVerticesIndex;
};

template <class CONFIG, class DATA_RUN>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase {
    template <class T>
    bool build(const hkcdStaticMeshTreeBase::BuildConfig &, const T &, hkcdStaticMeshTreeBase::BuildMapping &);
    template <class P2>
    struct BuildGeometryProvider : public hkGeometryUtils::IVertices {
        template <class T>
        void getCustomPrimitiveData(int, T &) const;
        template <class T>
        void getTriangleData(int, T &) const;
        BuildGeometryProvider(const P2 &provider);
        void overrideDomain(hkAabb &domain) const;
        virtual int getNumVertices() const;
        int getNumTriangles() const;
        virtual void getVertex(int vi, hkVector4f &vertexOut) const;
        void getIndices(int ti, int *indices) const;
        unsigned char getTriangleLayerData(int ti) const;
        int getNumCustomPrimitives() const;
        void getCustomPrimitiveInfos(int cpi, hkcdStaticMeshTreeBase::BuildCustomInfos &infos) const;
        void getCustomPrimitiveVertex(int cpi, int vi, hkVector4f &vertexOut) const;
        void getVertices(int ti, hkVector4f *verticesOut) const;
        int getIndex(int ti, int vi) const;
        int isValid(int ti) const;
        void setValid(int);
        void clrValid(int ti);
        const P2 &m_provider;
        hkArray<int, hkContainerHeapAllocator> m_vMap;
        hkBitField m_validTriangles;
    };
    struct DynamicTree : public hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> {
    };
    struct EdgeBase {
        EdgeBase(int _t, int _s);
        EdgeBase();
        int t() const;
        int s(int i) const;
        int s() const;
        unsigned int m_t : 30;
        unsigned int m_s : 2;
    };
    struct HalfEdge {
        HalfEdge(int a, int b, int t, int s);
        HalfEdge();
        bool operator<(const HalfEdge &other) const;
        bool operator==(const HalfEdge &other) const;
        int compare(const HalfEdge &other) const;
        int m_va;
        int m_vb;
        EdgeBase m_e;
    };
    struct Quad {
        template <class T>
        int index(const T &, int) const;
        Quad();
        unsigned int operator<(const Quad &other) const;
        EdgeBase m_edges[2];
        float m_value;
    };
    struct PrimitiveMap {
        int m_sources[2];
    };
    struct DataSorter {
        DataSorter(const hknpCompressedMeshShapeTreeDataRunData *data);
        DataSorter();
        bool operator()(int x, int y) const;
        const hknpCompressedMeshShapeTreeDataRunData *m_data;
    };
    struct SubTree {
        template <class T>
        int countVertices(const hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::DynamicTree &, const T &, const hkArray<hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::Quad, hkContainerHeapAllocator> &) const;
        template <class P2>
        struct VertexCounter {
            template <class T, class U>
            void append(const T *, U);
            VertexCounter(const P2 &provider, const hkArray<Quad, hkContainerHeapAllocator> &quads);
            const P2 &m_provider;
            const hkArray<Quad, hkContainerHeapAllocator> &m_quads;
            hkFixedInplaceArray<int, 256> m_vertices;
        };
        SubTree(const DynamicTree &tree, unsigned __int64 node, int layer);
        SubTree();
        unsigned __int64 m_node;
        int m_layer;
        int m_numLeaves;
        int m_numVertices;
    };
    struct BranchLeavesRemapCollector {
        template <class T, class U>
        void append(const T *, U);
        BranchLeavesRemapCollector();
        int m_index;
    };
    struct BuildEdge {
        bool operator==(const BuildEdge &other);
        unsigned int m_vertices[2];
        unsigned int m_key : 30;
        unsigned int m_idx : 2;
    };
    struct RootToSectionData {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(RootToSectionData);
        RootToSectionData();
        int numPrimitives() const;
        hkAabb m_aabb;
        hkFixedInplaceArray<unsigned __int64, 128> m_data;
        hkFixedInplaceArray<unsigned __int64, 128> m_leaves;
    };
    struct LeavesDataCollector {
        template <class T, class U>
        void append(const T *, U);
        LeavesDataCollector(RootToSectionData &rts);
        RootToSectionData &m_rts;
    };
    struct VertexMap {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(VertexMap);
        VertexMap();
        int m_section;
        int m_index;
    };
    struct Utilities {
        struct QuantizersInfos {
            QuantizersInfos();
            int m_size[3];
            int m_count[3];
            int m_numTags;
        };
        template <class T>
        static bool buildStep3(const hkcdStaticMeshTreeBase::BuildConfig &, QuantizersInfos &, T &, hkcdStaticMeshTreeBase::BuildMapping &, hkArray<hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::Quad, hkContainerHeapAllocator> &, hkArray<hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::SubTree, hkContainerHeapAllocator> &, hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::DynamicTree &, hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun> &);
        template <class T>
        static bool buildStep12(const hkcdStaticMeshTreeBase::BuildConfig &, T &, hkcdStaticMeshTreeBase::BuildMapping &, hkArray<hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::Quad, hkContainerHeapAllocator> &, hkArray<hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::SubTree, hkContainerHeapAllocator> &, hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::DynamicTree &);
        static hkSimdFloat32 volume(const hkAabb &);
        static hkSimdFloat32 surface(const hkAabb &);
        static hkSimdFloat32 intersectionSurface(const hkAabb &, const hkAabb &);
    };
    struct Decoder {
        template <class T, class U>
        void decompressCustomPrimitiveVertices(const hkcdStaticMeshTreeBase::CodecParameters &, int, const U *, hkVector4f *__restrict) const;
        template <class T>
        const T &getCustomPrimitiveTag(int, int) const;
        void initialize(const hkcdStaticMeshTree<CONFIG, DATA_RUN> *mesh);
        void setSection(const hkcdStaticMeshTreeBase::Section *&section);
        void setSection(int section, bool requireSectionTree);
        int getSection() const;
        void decodeVertex(unsigned int, int, unsigned int &) const;
        void decodeVertex(int localIndex, unsigned int &vertexOut) const;
        void decodeVertex(unsigned int, int, hkVector4f &) const;
        void decodeVertex(int localIndex, hkVector4f &vertexOut) const;
        int decodePrimitive(int localIndex, unsigned int *verticesOut) const;
        int decodePrimitive(int localIndex, hkVector4f *verticesOut) const;
        int decodePrimitiveFromKey(unsigned int key, unsigned int *verticesOut);
        int decodePrimitiveFromKey(unsigned int key, hkVector4f *verticesOut);
        unsigned int isPrimitiveTriangleOrQuad(int localIndex) const;
        const hkcdStaticMeshTreeBase::Primitive *getPrimitive(int localIndex) const;
        hkcdStaticMeshTreeBase::Primitive::Type getPrimitiveType(int localIndex) const;
        unsigned int getPrimitiveKey(int localIndex, int triangle) const;
        int getPrimitiveTriangleCount(int localIndex) const;
        void getPrimitiveVerticesIds(int localIndex, unsigned int *ids) const;
        unsigned int getCustomPrimitiveKey(int localIndex) const;
        int getCustomPrimitiveType(int localIndex) const;
        int getCustomPrimitiveNumTags(int localIndex) const;
        hkcdStaticMeshTreeBase::CompressionMode getCustomPrimitiveCompressionMode(int localIndex) const;
        int getCustomPrimitiveNumVertices(int localIndex) const;
        int getCustomPrimitiveVertices(int localIndex, const hkAabb &aabb, hkVector4f *verticesOut, int maxVertices) const;
        hknpCompressedMeshShapeTreeDataRunData getPrimitiveData(int localIndex) const;
        void getPrimitiveAabb(int localIndex, hkAabb &aabbOut) const;
        unsigned int isPrimitiveValid(int) const;
        void waitForCompletion() const {}
        hkcdStaticMeshTreeBase::CodecParameters m_sharedParms;
        hkcdStaticMeshTreeBase::CodecParameters m_packedParms;
        const hkcdStaticMeshTree<CONFIG, DATA_RUN> *m_mesh;
        const hkcdStaticMeshTreeBase::Section *m_section;
        const hkcdStaticMeshTreeBase::Primitive *m_primitives;
        const unsigned int *m_packedVertices;
        const unsigned __int64 *m_sharedVertices;
        const unsigned short *m_sharedVerticesIndex;
        const DATA_RUN *m_primitiveDataRuns;
        int m_firstSharedIndex;
        int m_sectionIndex;
        int m_nodeSectionIndex;
    };
    struct Iterator : public Decoder {
        enum Action {
            ACTION_INVALID,
            ACTION_NEXT_TRIANGLE,
            ACTION_NEXT_PRIMITIVE,
            ACTION_NEXT_SECTION,
        };
        Iterator(const hkcdStaticMeshTree<CONFIG, DATA_RUN> *mesh);
        hkBool isValid() const;
        unsigned int getKey() const;
        Action nextTriangle();
        hkBool nextPrimitive();
        int m_currentSection;
        int m_currentPrimitive;
        int m_currentTriangle;
        hkBool m_valid;
    };
    struct CustomGeometryConverter {
        virtual ~CustomGeometryConverter() {}
        virtual bool isKeyConvertionAllowed(unsigned int key) const;
        virtual void appendCustomPrimitiveToGeometry(const Decoder &decoder, int primitiveIndex, hkGeometry &geometry) const;
        static void appendVerticesAsConvexHull(const hkVector4f *vertices, int numVertices, int material, hkGeometry &geometry);
    };
    enum TriangleMaterial {
        TM_SET_FROM_TRIANGLE_DATA_TYPE,
        TM_SET_FROM_PRIMITIVE_KEY,
    };
    struct BaseUnaryQuery {
        BaseUnaryQuery(const hkcdStaticMeshTree<CONFIG, DATA_RUN> *mesh) {
            if (mesh) {
                m_decoder.initialize(mesh);
            }
        }
        unsigned int enterSubTree(const hkcdStaticMeshTree<CONFIG, DATA_RUN> &mesh, const hkcdStaticMeshTreeBase::Section *&section, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext &context) {
            m_decoder.setSection(section);
            return 1;
        }
        void leaveSubTree(const hkcdStaticMeshTreeBase::Section &section, const hkcdStaticMeshTree<CONFIG, DATA_RUN> &mesh) const {}
        Decoder m_decoder;
    };
    struct BaseBinaryQuery {
        BaseBinaryQuery(const hkcdStaticMeshTree<CONFIG, DATA_RUN> *meshA, const hkcdStaticMeshTree<CONFIG, DATA_RUN> *meshB) {
            if (meshA) {
                m_decoders[0].initialize(meshA);
            }
            if (meshB) {
                m_decoders[1].initialize(meshB);
            }
        }
        unsigned int enterSubTrees(const hkcdStaticMeshTree<CONFIG, DATA_RUN> &meshA, const hkcdStaticMeshTreeBase::Section *&sectionA, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext &contextA, const hkcdStaticMeshTree<CONFIG, DATA_RUN> &meshB, const hkcdStaticMeshTreeBase::Section *&sectionB, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext &contextB) {
            m_decoders[0].setSection(sectionA);
            m_decoders[1].setSection(sectionB);
            return 1;
        }
        void leaveSubTrees(const hkcdStaticMeshTreeBase::Section &sectionA, const hkcdStaticMeshTree<CONFIG, DATA_RUN> &meshA, const hkcdStaticMeshTreeBase::Section &sectionB, const hkcdStaticMeshTree<CONFIG, DATA_RUN> &meshB) const {}
        Decoder m_decoders[2];
    };
    typedef CONFIG CtConfig;
    typedef unsigned int PackedType;
    typedef unsigned __int64 SharedType;
    typedef DATA_RUN PrimitiveDataRun;
    typedef typename DATA_RUN::TriangleData TriangleDataType;
    typedef hkcdStaticMeshTreeBase::VertexCODEC<unsigned __int64, 21, 21> SharedCodec;
    typedef hkcdStaticMeshTreeBase::VertexCODEC<unsigned int, 11, 11> PackedCodec;
    typedef hkcdStaticMeshTreeBase::VertexCODEC<unsigned int, 11, 11> Local4Codec;
    typedef hkcdStaticMeshTreeBase::VertexCODEC<unsigned short, 5, 5> Local2Codec;
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkcdStaticMeshTree);
    void clear();
    int getMemoryFootPrint() const;
    int getMemoryFootPrint(hkcdStaticMeshTreeBase::MemoryStatistics &stats) const;
    unsigned int getFirstKey() const;
    unsigned int getNextKey(unsigned int primitiveKey) const;
    void getEdgeVertices(unsigned int, int, hkVector4f *) const;
    void getEdgeVertices(hkcdStaticMeshTreeBase::Edge, hkVector4f *) const;
    void getStart(hkcdStaticMeshTreeBase::Edge, hkVector4f *) const;
    void getEnd(hkcdStaticMeshTreeBase::Edge, hkVector4f *) const;
    void getApex(hkcdStaticMeshTreeBase::Edge, hkVector4f *) const;
    void getTriangleVertices(unsigned int primitiveKey, hkVector4f *verticesOut) const;
    int getQuadVertices(unsigned int primitiveKey, hkVector4f *verticesOut) const;
    typename DATA_RUN::TriangleData getPrimitiveData(unsigned int) const;
    hkcdStaticMeshTreeBase::Primitive::Type getPrimitiveType(unsigned int primitiveKey) const;
    bool build(const hkcdStaticMeshTreeBase::BuildConfig &, const hkGeometry &, const unsigned char *, hkcdStaticMeshTreeBase::BuildMapping &);
    bool build(const hkcdStaticMeshTreeBase::BuildConfig &, const hkGeometry &, hkcdStaticMeshTreeBase::BuildMapping &);
    void computeConnectivity(hkArray<hkcdStaticMeshTreeBase::Links, hkContainerHeapAllocator> &connectivity) const;
    void convertToGeometry(int sectionIndex, hkGeometry &geometry, const CustomGeometryConverter &gc, bool append, bool weld, TriangleMaterial tm) const;
    void convertToGeometry(hkGeometry &geometry, const CustomGeometryConverter &gc, bool append, bool weld, TriangleMaterial tm) const;
    void buildSimdTree(hkcdSimdTree &treeOut) const;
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
    hkcdStaticMeshTree() {}
    static const hkInternalClassMember Members[];
    hkArray<unsigned int, hkContainerHeapAllocator> m_packedVertices;
    hkArray<unsigned __int64, hkContainerHeapAllocator> m_sharedVertices;
    hkArray<DATA_RUN, hkContainerHeapAllocator> m_primitiveDataRuns;
};

template <class LOCAL_TYPE, class SHARED_TYPE, int LOCAL_BITS, int SHARED_BITS>
struct hkcdStaticMeshTreeCommonConfig {
    typedef LOCAL_TYPE PACKED_TYPE;
    typedef SHARED_TYPE SHARED_TYPE;
};

#include "havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtreecodec.inl"
#include "havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.inl"
#include "havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtreebuildtypes.inl"
