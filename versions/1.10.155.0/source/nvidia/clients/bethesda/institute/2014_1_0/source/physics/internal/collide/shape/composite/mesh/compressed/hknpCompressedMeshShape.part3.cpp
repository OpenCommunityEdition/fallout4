#include "f4_common.h"
#include <new.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "hkcdRay.h"

// @f4 0x14157b440
// hknpCompressedMeshShape::getLeafShapes   hknpcompressedmeshshape.cpp:493
namespace f4m_14157b450 {
// hknpCompressedMeshShape::getLeafShapes
// Havok 2014.1 unit (hknpCompressedMeshShape.obj).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HKVOLATILE_SPECIAL_MEMBERS

extern "C" const __m128i DAT_14382ab70;
extern "C" const __m128i DAT_14382ab80;
extern "C" const __m128i DAT_14382ab90;
extern "C" const char DAT_142dbe0b0[];
extern "C" const char DAT_142dbe020[];

// src: PDB 1.10.155 (hkcdVertex, assign and the vector base)
class hkcdVertex : public hkVector4f
{
public:
    void assign(const hkVector4f& p) { m_quad = p.m_quad; }
    int getId() const { return getInt24W(); }
};

// src: PDB 1.10.155 (hkRelArray)
template <typename T>
struct hkRelArray
{
    T* begin() { return (T*)(hkUlong(this) + m_offset); }
    const T* begin() const { return (const T*)(hkUlong(this) + m_offset); }

    void _setSize(int size) { m_size = static_cast<hkUint16>(size); }
    void _setOffset(int offset) { m_offset = static_cast<hkUint16>(offset); }

    hkUint16 m_size;
    hkUint16 m_offset;
};

// src: PDB 1.10.155 (hkBitField: word array, its size and capacity, then the bit count)
class hkBitField
{
public:
    inline int getSize() const { return m_numBits; }
    inline int get(int index) const { return (m_words[index >> 5] >> (index & 0x1f)) & 1; }

    hkUint32* m_words;
    int m_wordsSize;
    int m_wordsCapacityAndFlags;
    int m_numBits;
};

struct hknpCollisionDispatchType
{
    enum Enum
    {
        NONE = 0,
        CONVEX = 1,
        COMPOSITE = 2,
        DISTANCE_FIELD = 3,
        USER = 4,
        NUM_TYPES = 5
    };
};

class hkRefCountedProperties;

// src: PDB 1.10.155 (hknpShape, its flags enumeration, init and the convex flag)
class hknpShape : public hkReferencedObject
{
public:
    enum FlagsEnum
    {
        IS_CONVEX_SHAPE = 1,
        IS_CONVEX_POLYTOPE_SHAPE = 2,
        IS_COMPOSITE_SHAPE = 4,
        IS_HEIGHT_FIELD_SHAPE = 8,
        USE_SINGLE_POINT_MANIFOLD = 0x10,
        IS_INTERIOR_TRIANGLE = 0x20,
        SUPPORTS_COLLISIONS_WITH_INTERIOR_TRIANGLES = 0x40,
        USE_NORMAL_TO_FIND_SUPPORT_PLANE = 0x80,
        USE_SMALL_FACE_INDICES = 0x100,
        NO_GET_SHAPE_KEYS_ON_SPU = 0x200,
        SHAPE_NOT_SUPPORTED_ON_SPU = 0x400,
        IS_TRIANGLE_OR_QUAD_SHAPE = 0x800,
        IS_QUAD_SHAPE = 0x1000
    };

    enum ScaleMode
    {
        SCALE_SURFACE = 0,
        SCALE_VERTICES = 1
    };

    hknpShape(hknpCollisionDispatchType::Enum dispatchType);
    virtual ~hknpShape();

    void init(hknpCollisionDispatchType::Enum dispatchType);

    hkFlags<FlagsEnum, hkUint16> m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    hkUint64 unk28;
};

// src: PDB 1.10.155 0x1401a0340
inline hknpShape::hknpShape(hknpCollisionDispatchType::Enum dispatchType)
{
    init(dispatchType);
}

// src: PC_PDB_2019 0x1401a3130
inline void hknpShape::init(hknpCollisionDispatchType::Enum dispatchType)
{
    m_properties = 0;
    m_dispatchType = static_cast<hkUint8>(dispatchType);
    m_numShapeKeyBits = 0;
    m_userData = 0;
    m_convexRadius = 0.0f;
    m_flags.clear();
}

// src: PDB 1.10.155 (hknpConvexShape and its init)
class hknpConvexShape : public hknpShape
{
public:
    hknpConvexShape(int numVertices, float radius, int sizeOfBaseClass);
    virtual ~hknpConvexShape();

    void init(int numVertices, float radius, int sizeOfBaseClass);

    inline const hkRelArray<hkcdVertex>& getVertices() const { return m_vertices; }
    inline hkRelArray<hkcdVertex>& accessVertices() { return m_vertices; }

    static inline hknpConvexShape* createInPlace(int numVertices, float convexRadius, unsigned char* buffer, int bufferSize, int sizeOfBaseClass)
    {
        (void)bufferSize;
        hknpConvexShape* shape = ::new (buffer) hknpConvexShape(numVertices, convexRadius, sizeOfBaseClass);
        shape->setMemorySizeAndFlags(0);
        return shape;
    }

    hkRelArray<hkcdVertex> m_vertices;
    hkUint32 unk34;
    hkUint64 unk38;
};

// src: PDB 1.10.155 0x1401a02f0
inline hknpConvexShape::hknpConvexShape(int numVertices, float radius, int sizeOfBaseClass)
    : hknpShape(hknpCollisionDispatchType::CONVEX)
{
    init(numVertices, radius, sizeOfBaseClass);
}

// src: PDB 1.10.155 0x1401a3100
inline void hknpConvexShape::init(int numVertices, float radius, int sizeOfBaseClass)
{
    m_flags.orWith(IS_CONVEX_SHAPE);
    m_convexRadius = radius;
    m_vertices._setOffset(((sizeOfBaseClass + 15) & ~15) - sizeof(hknpShape));
    m_vertices._setSize(numVertices);
}

// src: PDB 1.10.155 (hknpConvexPolytopeShape, its Face and init)
class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    struct Face
    {
        hkUint16 m_firstIndex;
        hkUint8 m_numIndices;
        hkUint8 m_minHalfAngle;
    };

    virtual ~hknpConvexPolytopeShape();

    hknpConvexPolytopeShape(int numVertices, int numFaces, int numIndices, float radius, int sizeOfBaseClass);

    void init(int numVertices, int numFaces, int numIndices, int sizeOfBaseClass);

    hkRelArray<hkVector4f> m_planes;
    hkRelArray<Face> m_faces;
    hkRelArray<hkUint8> m_indices;
};

inline hknpConvexPolytopeShape::hknpConvexPolytopeShape(int numVertices, int numFaces, int numIndices, float radius, int sizeOfBaseClass)
    : hknpConvexShape(numVertices, radius, sizeOfBaseClass)
{
    init(numVertices, numFaces, numIndices, sizeOfBaseClass);
}

inline void hknpConvexPolytopeShape::init(int numVertices, int numFaces, int numIndices, int sizeOfBaseClass)
{
    m_flags.orWith(IS_CONVEX_POLYTOPE_SHAPE | USE_SMALL_FACE_INDICES);
    int offset = (sizeOfBaseClass + 15) & ~15;
    offset += numVertices * (int)sizeof(hkcdVertex);
    m_planes._setSize(numFaces);
    m_planes._setOffset(offset - (int)hkGetByteOffset(this, &m_planes));
    offset += numFaces * (int)sizeof(hkVector4f);
    m_faces._setSize(numIndices / 4);
    m_faces._setOffset(offset - (int)hkGetByteOffset(this, &m_faces));
    offset += (numIndices / 4) * (int)sizeof(Face);
    offset = (offset + 15) & ~15;
    m_indices._setSize(numIndices);
    m_indices._setOffset(offset - (int)hkGetByteOffset(this, &m_indices));
}

// src: PDB 1.10.155 (hknpTriangleShape)
class hknpTriangleShape : public hknpConvexPolytopeShape
{
};

// src: PDB 1.10.155 (hknpSphereShape and its init)
class hknpSphereShape : public hknpConvexShape
{
public:
    hknpSphereShape(const hkVector4f& center, float radius);
    virtual ~hknpSphereShape();

protected:
    void init(const hkVector4f& center);

public:

    static inline hknpSphereShape* createInPlace(const hkVector4f& center, float radius, unsigned char* buffer, int bufferSize)
    {
        (void)bufferSize;
        hknpSphereShape* shape = ::new (buffer) hknpSphereShape(center, radius);
        shape->setMemorySizeAndFlags(0);
        return shape;
    }
};

// src: PDB 1.10.155 0x1401a0370
inline hknpSphereShape::hknpSphereShape(const hkVector4f& center, float radius)
    : hknpConvexShape(4, radius, sizeof(hknpSphereShape))
{
    init(center);
}

// src: PC_PDB_2019 0x1401a3150
inline void hknpSphereShape::init(const hkVector4f& center)
{
    m_flags.setAll(static_cast<hkUint16>(IS_CONVEX_SHAPE | USE_SINGLE_POINT_MANIFOLD | USE_SMALL_FACE_INDICES));
    hkcdVertex* vertices = m_vertices.begin();
    vertices[0].assign(center);
    vertices[1].assign(center);
    vertices[2].assign(center);
    vertices[3].assign(center);
    vertices[0].setInt24W(0);
    vertices[1].setInt24W(0);
    vertices[2].setInt24W(0);
    vertices[3].setInt24W(0);
}

// src: PDB 1.10.155 (hknpCapsuleShape: endpoints at the given offsets; init is out of line)
class hknpCapsuleShape : public hknpConvexPolytopeShape
{
public:
    hknpCapsuleShape(const hkVector4f& posA, const hkVector4f& posB, float radius);

    virtual ~hknpCapsuleShape();

protected:
    void init(const hkVector4f& posA, const hkVector4f& posB);

public:

    static inline hknpCapsuleShape* createInPlace(const hkVector4f& posA, const hkVector4f& posB, float radius, unsigned char* buffer, int bufferSize)
    {
        (void)bufferSize;
        hknpCapsuleShape* shape = ::new (buffer) hknpCapsuleShape(posA, posB, radius);
        shape->setMemorySizeAndFlags(0);
        return shape;
    }

    hkVector4f m_a;
    hkVector4f m_b;
};

inline hknpCapsuleShape::hknpCapsuleShape(const hkVector4f& posA, const hkVector4f& posB, float radius)
    : hknpConvexPolytopeShape(8, 8, 24, radius, (int)sizeof(hknpCapsuleShape))
{
    init(posA, posB);
}

// src: PDB 1.10.155 (hknpCompositeShape)
class hknpCompositeShape : public hknpShape
{
public:
    hkUint64 unk30;
    hkUint64 unk38;
    hkUint64 unk40;
    hkUint64 unk48;
    hkUint64 unk50;
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 unk5c;
};

// src: PDB 1.10.155 (hknpCompressedMeshShape: data, quad and interior bit fields, counts)
class hknpCompressedMeshShapeData;
class hknpShapeCollector;
class hknpCompressedMeshShape : public hknpCompositeShape
{
public:
    inline unsigned int getPrimitiveKey(unsigned int key) const { return key >> (sizeof(unsigned int) * 8 - m_numShapeKeyBits); }

    inline unsigned int isTrianglePartOfQuad(unsigned int primitiveKey) const { return m_quadIsFlat.getSize() && m_quadIsFlat.get((int)(primitiveKey >> 1)); }

    inline unsigned int isTriangleInterior(unsigned int primitiveKey) const { return m_triangleIsInterior.getSize() && m_triangleIsInterior.get((int)primitiveKey); }

    int getLeafShapes(const unsigned int* keys, int numKeys, hknpShapeCollector* collector) const;

    hknpCompressedMeshShapeData* m_data;
    hkBitField m_quadIsFlat;
    hkBitField m_triangleIsInterior;
    int m_numTriangles;
    int m_numConvexShapes;
};

// src: PDB 1.10.155 (hknpShapeKeyPath)
struct hknpShapeKeyPath
{
    hkUint32 m_key;
    int m_size;
};

namespace hkcdStaticTree
{
    // src: PDB 1.10.155 (Codec3Axis: the three AABB bytes)
    struct Codec3Axis
    {
        hkUint8 m_xyz[3];
    };

    // src: PDB 1.10.155 (Codec3Axis4: leaf data in the high bit pattern, getData shifts the flag out)
    class Codec3Axis4 : public Codec3Axis
    {
    public:
        inline hkBool32 isInternal() const { return m_data & 1; }
        inline int getData() const { return m_data >> 1; }

        hkUint8 m_data;
    };

    // src: PDB 1.10.155 (Codec3Axis5)
    class Codec3Axis5 : public Codec3Axis
    {
    public:
        inline int getData() const { return (m_hiData << 8) | m_loData; }

        hkUint8 m_hiData;
        hkUint8 m_loData;
    };

    template <typename NODE>
    struct DynamicStorage
    {
        typedef NODE Node;

        hkArray<NODE, hkContainerHeapAllocator> m_nodes;
    };

    // src: PDB 1.10.155 (DynamicStorage4 and DynamicStorage5)
    class DynamicStorage4 : public DynamicStorage<Codec3Axis4>
    {
    };
    class DynamicStorage5 : public DynamicStorage<Codec3Axis5>
    {
    };

    // src: PDB 1.10.155 (Tree: domain, leaf lookup and node box)
    template <typename STORAGE>
    class Tree : public STORAGE
    {
    public:
        int findLeafByValue(int value) const;
        void getNodeAabb(int index, hkAabb& aabbOut) const;

        hkAabb m_domain;
    };
}

struct hknpCompressedMeshShapeTreeDataRunData
{
    inline operator hkUint16() const { return m_data; }

    hkUint16 m_data;
};

// src: PDB 1.10.155 (PrimitiveDataRunBase: value, then index and count bytes)
template <typename DATATYPE>
struct hkcdStaticMeshTreeBasePrimitiveDataRunBase
{
    typedef DATATYPE DataType;

    inline const DATATYPE& getValue() const { return m_value; }
    inline int getIndex() const { return m_index; }
    inline int getCount() const { return m_count; }

    DATATYPE m_value;
    hkUint8 m_index;
    hkUint8 m_count;
};

struct hknpCompressedMeshShapeTreeDataRun : public hkcdStaticMeshTreeBasePrimitiveDataRunBase<hknpCompressedMeshShapeTreeDataRunData>
{
};

// src: PDB 1.10.155 (hkcdStaticMeshTreeBase: primitive type test, section and tree arrays)
struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    struct Primitive
    {
        enum Type
        {
            INVALID = 0,
            TRIANGLE = 1,
            QUAD = 2,
            CUSTOM = 3,
            NUM_TYPES = 4
        };

        inline Type getType() const
        {
            const int d = m_indices[3];
            const int c = m_indices[2];
            const int b = m_indices[1];
            const int a = m_indices[0];
            if (d == c)
            {
                if (c == b)
                {
                    return CUSTOM;
                }
                return TRIANGLE;
            }
            if (a == 0xde && b == 0xad && c == 0xde && d == 0xad)
            {
                return INVALID;
            }
            return QUAD;
        }

        hkUint8 m_indices[4];
    };

    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
        struct SharedVertices
        {
            inline unsigned int getFirstShared() const { return m_data >> 8; }
            inline unsigned int getFirstLocal() const { return m_data & 0xff; }

            unsigned int m_data;
        };

        struct Primitives
        {
            inline unsigned int getFirst() const { return m_data >> 8; }
            inline unsigned int getCount() const { return m_data & 0xff; }

            unsigned int m_data;
        };

        struct DataRuns
        {
            inline unsigned int getFirst() const { return m_data >> 8; }
            inline unsigned int getCount() const { return m_data & 0xff; }

            unsigned int m_data;
        };

        typedef hkcdStaticMeshTreeBasePrimitiveDataRunBase<hknpCompressedMeshShapeTreeDataRunData> DataRun;

        float m_codecParms[6];
        unsigned int m_firstPackedVertex;
        SharedVertices m_sharedVertices;
        Primitives m_primitives;
        DataRuns m_dataRuns;
        hkUint8 m_numPackedVertices;
        hkUint8 m_numSharedIndices;
        hkUint16 m_leafIndex;
        hkUint8 m_page;
        hkUint8 m_flags;
        hkUint8 m_layerData;
        hkUint8 m_unusedData;
    };

    struct CodecParameters
    {
        inline void load(const float* parms)
        {
            m_origin.load<4, HK_IO_NATIVE_ALIGNED>(parms);
            m_scale.load<3, HK_IO_NATIVE_ALIGNED>(parms + 3);
            m_scale.zeroComponent<3>();
        }

        hkVector4f m_origin;
        hkVector4f m_scale;
    };

    struct ExpandedPrimitiveKey
    {
        ExpandedPrimitiveKey() { }
        ExpandedPrimitiveKey(unsigned int primitiveKey) { setPrimitiveKey(primitiveKey); }

        void setPrimitiveKey(unsigned int primitiveKey)
        {
            m_sectionIndex = (int)(primitiveKey >> 8);
            m_primitiveIndex = (int)((primitiveKey >> 1) & 0x7f);
            m_triangleIndex = (int)(primitiveKey & 1);
        }

        int m_sectionIndex;
        int m_primitiveIndex;
        int m_triangleIndex;
    };

    enum CompressionMode
    {
        CM_GLOBAL = 0,
        CM_LOCAL_4 = 1,
        CM_LOCAL_2 = 2,
        CM_AUTO = 3
    };

    template <typename T, int BX, int BY>
    struct VertexCODEC
    {
    };

    template <typename T>
    static inline const T& getPackedData(const T* data, int index)
    {
        const int numPerQword = (int)sizeof(hkUint64) / (int)sizeof(T);
        const hkUint32 u = hkUint32(index);
        index = int((u & ~hkUint32(numPerQword - 1)) + hkUint32(numPerQword - 1) - (u & hkUint32(numPerQword - 1)));
        return data[index];
    }
    static inline const hkUint64& getPackedData(const hkUint64* data, int index) { return data[index]; }

    int m_numPrimitiveKeys;
    int m_bitsPerKey;
    unsigned int m_maxKeyValue;
    hkUint32 unknown03c;
    hkArray<Section, hkContainerHeapAllocator> m_sections;
    hkArray<Primitive, hkContainerHeapAllocator> m_primitives;
    hkArray<hkUint16, hkContainerHeapAllocator> m_sharedVerticesIndex;
};

template <>
struct hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11>
{
    static inline void decode(const hkVector4f& origin, const hkVector4f& scale, const hkUint32& vertex, hkVector4f& output)
    {
        hkIntVector iv;
        iv.load<1>(&vertex);
        static const hkIntVectorConstantU32 maskZ = { { { 0, 0, 0x3ff, 0 } } };
        static const hkIntVectorConstantU32 maskY = { { { 0, 0x7ff, 0, 0 } } };
        static const hkIntVectorConstantU32 maskX = { { { 0x7ff, 0, 0, 0 } } };
        hkIntVector z;
        z.setShiftRight32<22>(iv);
        z.setBroadcast<0>(z);
        z.setAnd(z, maskZ.v);
        hkIntVector y;
        y.setShiftRight32<11>(iv);
        y.setBroadcast<0>(y);
        y.setAnd(y, maskY.v);
        hkIntVector x;
        x.setAnd(iv, maskX.v);
        hkIntVector xyz;
        xyz.setOr(z, x);
        xyz.setOr(xyz, y);
        hkVector4f rv;
        xyz.convertS32ToF32(rv);
        rv.setAddMul(origin, rv, scale);
        output = rv;
    }

    static inline void setupParameters(const hkAabb& aabb, CodecParameters& config)
    {
        config.m_origin = aabb.m_min;
        config.m_scale.setSub(aabb.m_max, aabb.m_min);
        config.m_scale.mul((const hkVector4f&)DAT_14382ab80);
    }
};

template <>
struct hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21>
{
    static inline void decode(const hkVector4f& origin, const hkVector4f& scale, const hkUint64& vertex, hkVector4f& output)
    {
        hkIntVector iv;
        iv.load<2>((const hkUint32*)&vertex);
        static const hkIntVectorConstantU32 maskZ = { { { 0, 0, 0x3fffff, 0 } } };
        static const hkIntVectorConstantU32 maskY = { { { 0, 0x1fffff, 0, 0 } } };
        static const hkIntVectorConstantU32 maskX = { { { 0x1fffff, 0, 0, 0 } } };
        hkIntVector z;
        z.setShiftRight32<10>(iv);
        z.setBroadcast<1>(z);
        z.setAnd(z, maskZ.v);
        hkIntVector y;
        y.setShiftRight128<2>(iv);
        y.setShiftRight32<5>(y);
        y.setAnd(y, maskY.v);
        hkIntVector x;
        x.setAnd(iv, maskX.v);
        hkIntVector xyz;
        xyz.setOr(z, x);
        xyz.setOr(xyz, y);
        hkVector4f rv;
        xyz.convertS32ToF32(rv);
        rv.setAddMul(origin, rv, scale);
        output = rv;
    }

    static inline void setupParameters(const hkAabb& aabb, CodecParameters& config)
    {
        config.m_origin = aabb.m_min;
        config.m_scale.setSub(aabb.m_max, aabb.m_min);
        config.m_scale.mul((const hkVector4f&)DAT_14382ab70);
    }
};

template <>
struct hkcdStaticMeshTreeBase::VertexCODEC<hkUint16, 5, 5>
{
    static inline void decode(const hkVector4f& origin, const hkVector4f& scale, const hkUint16& vertex, hkVector4f& output)
    {
        const hkUint32 value = vertex;
        hkIntVector xyz;
        xyz.set((int)(value & 0x1f), (int)((value >> 5) & 0x1f), (int)(value >> 10), 0);
        hkVector4f rv;
        xyz.convertS32ToF32(rv);
        rv.setAddMul(origin, rv, scale);
        output = rv;
    }

    static inline void setupParameters(const hkAabb& aabb, CodecParameters& config)
    {
        config.m_origin = aabb.m_min;
        config.m_scale.setSub(aabb.m_max, aabb.m_min);
        config.m_scale.mul((const hkVector4f&)DAT_14382ab90);
    }
};

template <typename INDEX, typename KEY, int NUM_BITS_SECTION, int NUM_BITS_PRIMITIVE>
struct hkcdStaticMeshTreeCommonConfig
{
};

// src: PDB 1.10.155 (hkcdStaticMeshTree: packed and shared vertex arrays, data runs)
template <typename CONFIG, typename DATARUN>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
    struct Decoder
    {
        typedef hkcdStaticMeshTreeBase::CodecParameters CodecParameters;
        typedef hkcdStaticMeshTreeBase::Primitive Primitive;

        inline void initialize(const hkcdStaticMeshTree<CONFIG, DATARUN>* mesh)
        {
            m_packedParms.m_origin.setZero();
            m_packedParms.m_scale.setZero();
            m_mesh = mesh;
            m_primitives = 0;
            m_packedVertices = 0;
            m_sharedVertices = 0;
            m_sharedVerticesIndex = 0;
            m_primitiveDataRuns = 0;
            m_firstSharedIndex = 0;
            VertexCODEC<hkUint64, 21, 21>::setupParameters(m_mesh->m_domain, m_sharedParms);
            m_section = 0;
            m_sectionIndex = -1;
        }

        inline void setSection(int sectionIndex)
        {
            if (sectionIndex != m_sectionIndex)
            {
                m_section = &m_mesh->m_sections[sectionIndex];
                m_sectionIndex = sectionIndex;
                m_packedParms.load(m_section->m_codecParms);
                m_packedVertices = m_mesh->m_packedVertices.begin() + m_section->m_firstPackedVertex;
                m_sharedVertices = m_mesh->m_sharedVertices.begin() + ((int)m_section->m_page << 16);
                m_sharedVerticesIndex = m_mesh->m_sharedVerticesIndex.begin() + m_section->m_sharedVertices.getFirstShared();
                m_primitiveDataRuns = m_mesh->m_primitiveDataRuns.begin() + m_section->m_dataRuns.getFirst();
                m_firstSharedIndex = (int)m_section->m_sharedVertices.getFirstLocal();
                m_primitives = m_mesh->m_primitives.begin() + m_section->m_primitives.getFirst();
                m_sharedVerticesIndex = m_sharedVerticesIndex - m_section->m_sharedVertices.getFirstLocal();
            }
        }

        inline void decodeVertex(int index, hkVector4f& vertex) const
        {
            if (index >= m_firstSharedIndex)
            {
                const hkUint16 sharedIndex = m_sharedVerticesIndex[index];
                VertexCODEC<hkUint64, 21, 21>::decode(m_sharedParms.m_origin, m_sharedParms.m_scale, m_sharedVertices[sharedIndex], vertex);
            }
            else
            {
                VertexCODEC<hkUint32, 11, 11>::decode(m_packedParms.m_origin, m_packedParms.m_scale, m_packedVertices[index], vertex);
            }
        }

        // __restrict as the decorated name of the game's standalone copy carries it (PEIAVhkVector4f)
        inline int decodePrimitive(int primitiveIndex, hkVector4f* __restrict vertices) const
        {
            const Primitive& primitive = m_primitives[primitiveIndex];
            decodeVertex(primitive.m_indices[0], vertices[0]);
            decodeVertex(primitive.m_indices[1], vertices[1]);
            decodeVertex(primitive.m_indices[2], vertices[2]);
            decodeVertex(primitive.m_indices[3], vertices[3]);
            return primitive.m_indices[2] != primitive.m_indices[3] ? 2 : 1;
        }

        inline const Primitive* getPrimitive(int primitiveIndex) const { return &m_primitives[primitiveIndex]; }
        inline Primitive::Type getPrimitiveType(int primitiveIndex) const { return m_primitives[primitiveIndex].getType(); }

        inline unsigned int getPrimitiveKey(int localIndex, int triangle) const
        {
            return (unsigned int)((m_sectionIndex << 8) | (localIndex << 1) | triangle);
        }

        inline const DATARUN* findPrimitiveDataRun(int localIndex) const
        {
            const DATARUN* runs = m_primitiveDataRuns;
            const DATARUN* found = 0;
            int searchBounds[2] = { 0, (int)m_section->m_dataRuns.getCount() - 1 };
            int count = searchBounds[1] - searchBounds[0] + 1;
            while (count > 4)
            {
                const int midPoint = (searchBounds[1] + searchBounds[0]) >> 1;
                const int delta = localIndex - runs[midPoint].getIndex();
                if (delta >= 0)
                {
                    if (delta < runs[midPoint].getCount())
                    {
                        return &runs[midPoint];
                    }
                    searchBounds[0] = midPoint + 1;
                }
                else
                {
                    searchBounds[1] = midPoint;
                }
                count = searchBounds[1] - searchBounds[0] + 1;
            }
            {
                const DATARUN* run = &runs[searchBounds[0]];
                for (int i = 0; i < count; i++, run++)
                {
                    const int delta = localIndex - run->getIndex();
                    if (delta >= 0 && delta < run->getCount())
                    {
                        found = run;
                        break;
                    }
                }
            }
            return found;
        }

        inline typename DATARUN::DataType getPrimitiveData(int localIndex) const
        {
            return findPrimitiveDataRun(localIndex)->getValue();
        }

        inline void getPrimitiveAabb(int primitiveIndex, hkAabb& aabbOut) const
        {
            if (getPrimitiveType(primitiveIndex) == Primitive::CUSTOM)
            {
                m_section->getNodeAabb(m_primitives[primitiveIndex].m_indices[1], aabbOut);
            }
            else
            {
                m_section->getNodeAabb(m_section->findLeafByValue(primitiveIndex), aabbOut);
            }
        }

        inline int getCustomPrimitiveNumTags(int primitiveIndex) const { return m_sharedVerticesIndex[m_primitives[primitiveIndex].m_indices[0]] >> 8; }
        inline int getCustomPrimitiveNumVertices(int primitiveIndex) const { return m_sharedVerticesIndex[m_primitives[primitiveIndex].m_indices[0]] >> 8; }
        inline int getCustomPrimitiveType(int primitiveIndex) const { return m_sharedVerticesIndex[m_primitives[primitiveIndex].m_indices[0]] & 0xf; }
        inline CompressionMode getCustomPrimitiveCompressionMode(int primitiveIndex) const { return (CompressionMode)((m_sharedVerticesIndex[m_primitives[primitiveIndex].m_indices[0]] >> 4) & 3); }

        // Q14: origin and scale passed separately (the standalone copy takes the parameter pair); __restrict as its
        // decorated name carries it (PEIAVhkVector4f)
        template <typename CODEC, typename T>
        inline void decompressCustomPrimitiveVertices(const hkVector4f& origin, const hkVector4f& scale, int numVertices, const T* data, hkVector4f* __restrict verticesOut) const
        {
            int i = 0;
            for (; i < numVertices - 1; i += 2)
            {
                CODEC::decode(origin, scale, getPackedData(data, i), verticesOut[i]);
                CODEC::decode(origin, scale, getPackedData(data, i + 1), verticesOut[i + 1]);
            }
            for (; i < numVertices; i++)
            {
                CODEC::decode(origin, scale, getPackedData(data, i), verticesOut[i]);
            }
        }

        // __restrict as the decorated name of the game's standalone copy carries it (PEIAVhkVector4f)
        inline int getCustomPrimitiveVertices(int primitiveIndex, const hkAabb& aabb, hkVector4f* __restrict verticesOut, int maxVertices) const
        {
            const int numVertices = hkMath::min2(getCustomPrimitiveNumVertices(primitiveIndex), maxVertices);
            const hkUint16 firstShared = m_sharedVerticesIndex[m_primitives[primitiveIndex].m_indices[0] + 1];
            switch (getCustomPrimitiveCompressionMode(primitiveIndex))
            {
            case CM_GLOBAL:
                decompressCustomPrimitiveVertices<VertexCODEC<hkUint64, 21, 21>, hkUint64>(m_sharedParms.m_origin, m_sharedParms.m_scale, numVertices, m_sharedVertices + firstShared, verticesOut);
                break;
            case CM_LOCAL_4:
            {
                const hkVector4f offset = aabb.m_min; // Q14: box minimum kept in its own local
                CodecParameters codecParameters;
                VertexCODEC<hkUint32, 11, 11>::setupParameters(aabb, codecParameters);
                decompressCustomPrimitiveVertices<VertexCODEC<hkUint32, 11, 11>, hkUint32>(offset, codecParameters.m_scale, numVertices, (const hkUint32*)(m_sharedVertices + firstShared), verticesOut);
                break;
            }
            case CM_LOCAL_2:
            {
                const hkVector4f offset = aabb.m_min; // Q14: box minimum kept in its own local
                CodecParameters codecParameters;
                VertexCODEC<hkUint16, 5, 5>::setupParameters(aabb, codecParameters);
                decompressCustomPrimitiveVertices<VertexCODEC<hkUint16, 5, 5>, hkUint16>(offset, codecParameters.m_scale, numVertices, (const hkUint16*)(m_sharedVertices + firstShared), verticesOut);
                break;
            }
            default:
            {
                char assertBuf[512];
                hkErrStream ostr(assertBuf, sizeof(assertBuf));
                ostr << "Compression method #" << getCustomPrimitiveCompressionMode(primitiveIndex) << " not implemented";
                if (hkError::messageError(0x902f09ed, assertBuf, DAT_142dbe0b0, 0x1f3))
                {
                    __debugbreak();
                }
                break;
            }
            }
            return numVertices;
        }

        CodecParameters m_sharedParms;
        CodecParameters m_packedParms;
        const hkcdStaticMeshTree<CONFIG, DATARUN>* m_mesh;
        const hkcdStaticMeshTreeBase::Section* m_section;
        const Primitive* m_primitives;
        const hkUint32* m_packedVertices;
        const hkUint64* m_sharedVertices;
        const hkUint16* m_sharedVerticesIndex;
        const DATARUN* m_primitiveDataRuns;
        int m_firstSharedIndex;
        int m_sectionIndex;
        int m_nodeSectionIndex;
    };

    hkArray<hkUint32, hkContainerHeapAllocator> m_packedVertices;
    hkArray<hkUint64, hkContainerHeapAllocator> m_sharedVertices;
    hkArray<DATARUN, hkContainerHeapAllocator> m_primitiveDataRuns;
};

typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<hkUint32, hkUint64, 11, 21>, hknpCompressedMeshShapeTreeDataRun> CompressedMeshTree;
typedef CompressedMeshTree::Decoder CompressedMeshDecoder;

// src: PDB 1.10.155 (hknpCompressedMeshShapeData: the mesh tree)
class hknpCompressedMeshShapeData : public hkReferencedObject
{
public:
    CompressedMeshTree m_meshTree;
};

// src: PDB 1.10.155 (hknpShapeTagPathEntry, 32 bytes)
struct hknpShapeTagPathEntry
{
    hkUint64 unk00;
    hkUint64 unk08;
    hkUint64 unk10;
    hkUint64 unk18;
};

// src: PDB 1.10.155 (hkFixedInplaceArray<hknpShapeTagPathEntry,8>: array header, then eight in-place entries)
struct hknpShapeTagPath
{
    hknpShapeTagPathEntry* m_data;
    int m_size;
    int m_capacityAndFlags;
    hknpShapeTagPathEntry m_storage[8];
};

// src: PC_PDB_2019 (hknpShapeCollector: transform and scale out, flags, shape and tag outputs, vertices, tags, buffer)
class hknpShapeCollector
{
public:
    hkTransformf m_transformOut;
    hkVector4f m_scaleOut;
    hkUint32 m_flags;
    const hknpShape* m_shapeOut;
    hkUint16 m_shapeTagOut;
    hknpTriangleShape* m_triangleShapePrototype;
    const hknpShape* m_parentShape;
    hknpShapeKeyPath m_parentShapeKeyPath;
    hknpShapeTagPath m_shapeTagPath;
    hkVector4f m_vertices[40];
    hkUint16 m_shapeTags[10];
    hkUint16 m_trianglesFlags[10];
    float m_convexRadius;
    hkUint32 unk43c;
    unsigned char m_shapeBuffer[2048];
    int m_debugNumShapesStored;
};

class hknpCompressedMeshShapeInternals : public hknpCompressedMeshShape
{
public:
    // src: PDB 1.10.155 (F32I32 and decode16: the high halfword reinterpreted as a float)
    union F32I32
    {
        float m_f32;
        int m_i32;
    };

    static inline float decode16(const short& valueI16)
    {
        F32I32 value;
        value.m_i32 = (int)valueI16 << 16;
        return value.m_f32;
    }

    static inline const CompressedMeshTree* getMesh(const hknpCompressedMeshShape* shape)
    {
        return &shape->m_data->m_meshTree;
    }

    static inline unsigned int isTrianglePartOfQuad(const hknpCompressedMeshShape* cmpShape, unsigned int primitiveKey)
    {
        return cmpShape->isTrianglePartOfQuad(primitiveKey);
    }

    static inline unsigned int isTriangleInterior(const hknpCompressedMeshShape* cmpShape, unsigned int primitiveKey)
    {
        return cmpShape->isTriangleInterior(primitiveKey);
    }

    inline hknpConvexShape* decodeCustomPrimitive(CompressedMeshDecoder& decoder, int primitiveIndex, const hkVector4f& scale, unsigned char* buffer, int bufferSize) const
    {
        const hkUint16* custom = &decoder.m_sharedVerticesIndex[decoder.getPrimitive(primitiveIndex)->m_indices[0]];
        const hkUint16 data = custom[0];
        float convexRadius;
        if (data & 0xc0)
        {
            convexRadius = decode16((const short&)custom[2]);
        }
        else
        {
            convexRadius = _mm_cvtss_f32(_mm_load_ss(&m_convexRadius)); // Q14: scalar load of the shape's radius
        }

        hkAabb aabb;
        if (((data >> 4) & 3) == hkcdStaticMeshTreeBase::CM_GLOBAL)
        {
            aabb.setEmpty();
        }
        else
        {
            decoder.getPrimitiveAabb(primitiveIndex, aabb);
        }

        const int numVertices = decoder.getCustomPrimitiveNumVertices(primitiveIndex);
        const int primitiveType = decoder.getCustomPrimitiveType(primitiveIndex);
        const int numVerticesPadded = (numVertices + 3) & ~3;

        hkcdVertex vertexBuffer[2];
        hkcdVertex* vertices;
        hknpConvexShape* convexShape;
        if (primitiveType == 2)
        {
            convexShape = hknpConvexShape::createInPlace(numVerticesPadded, convexRadius, buffer, bufferSize, (int)sizeof(hknpConvexShape));
            vertices = convexShape->accessVertices().begin();
        }
        else
        {
            convexRadius *= scale.getComponent<0>();
            convexShape = 0;
            vertices = vertexBuffer;
        }

        decoder.getCustomPrimitiveVertices(primitiveIndex, aabb, (hkVector4f*)vertices, numVertices);

        int numVerticesToTag = numVertices;
        int numPadded = numVerticesPadded;
        if (primitiveType == 0)
        {
            convexShape = hknpSphereShape::createInPlace((const hkVector4f&)vertices[0], convexRadius, buffer, bufferSize);
        }
        else if (primitiveType == 1)
        {
            convexShape = hknpCapsuleShape::createInPlace((const hkVector4f&)vertices[0], (const hkVector4f&)vertices[1], convexRadius, buffer, bufferSize);
            numVerticesToTag = 8;
            numPadded = 8;
        }

        hkcdVertex* verts = convexShape->accessVertices().begin();
        for (int i = 0; i < numVerticesToTag; i++)
        {
            verts[i].mul(scale);
            verts[i].setInt24W(i);
        }
        // Q14: a second counter addresses the padding vertices
        for (int i = numVerticesToTag, offset = 0; i < numPadded; i++, offset++)
        {
            verts[numVerticesToTag + offset] = verts[numVerticesToTag - 1];
        }
        return convexShape;
    }
};

// src: PC_PDB_2019 0x14157b450
int hknpCompressedMeshShape::getLeafShapes(const unsigned int* keys, int numKeys, hknpShapeCollector* collectorArg) const
{
    hknpShapeCollector* __restrict collector = collectorArg;
    unsigned int primitiveKey = getPrimitiveKey(keys[0]);
    hkVector4f scale = collector->m_scaleOut; // Q14: scale read before the key is split
    hkcdStaticMeshTreeBase::ExpandedPrimitiveKey expKey(primitiveKey);
    CompressedMeshDecoder decoder;
    bool scaleAndFlip;
    int numKeysProcessed;
    int maxKeys;
    int numTrianglesDecoded;
    hkVector4f rawVertices[4];
    unsigned short sharedShapeTag;
    bool nextKeySameQuad;
    unsigned short flags;
    unsigned int nextKeyShifted;
    unsigned char* shapeBuffer;
    decoder.initialize(hknpCompressedMeshShapeInternals::getMesh(this));
    if (expKey.m_sectionIndex != decoder.m_sectionIndex)
    {
        decoder.m_section = &decoder.m_mesh->m_sections[expKey.m_sectionIndex];
        decoder.m_sectionIndex = expKey.m_sectionIndex;
        decoder.m_packedParms.load(decoder.m_section->m_codecParms);
        decoder.m_packedVertices = decoder.m_mesh->m_packedVertices.begin() + decoder.m_section->m_firstPackedVertex;
        decoder.m_sharedVertices = decoder.m_mesh->m_sharedVertices.begin() + ((int)decoder.m_section->m_page << 16);
        decoder.m_sharedVerticesIndex = decoder.m_mesh->m_sharedVerticesIndex.begin() + decoder.m_section->m_sharedVertices.getFirstShared();
        decoder.m_primitiveDataRuns = decoder.m_mesh->m_primitiveDataRuns.begin() + decoder.m_section->m_dataRuns.getFirst();
        decoder.m_firstSharedIndex = (int)decoder.m_section->m_sharedVertices.getFirstLocal();
        decoder.m_primitives = decoder.m_mesh->m_primitives.begin() + decoder.m_section->m_primitives.getFirst();
        decoder.m_sharedVerticesIndex = decoder.m_sharedVerticesIndex - decoder.m_section->m_sharedVertices.getFirstLocal();
    }

    collector->m_flags &= ~8;
    collector->m_convexRadius = m_convexRadius;
    collector->m_parentShape = this;

    typedef hkcdStaticMeshTreeBase::Primitive Primitive;
    const Primitive::Type primitiveType = decoder.getPrimitiveType(expKey.m_primitiveIndex);
    if (primitiveType == Primitive::CUSTOM)
    {
        shapeBuffer = collector->m_shapeBuffer;
        hknpConvexShape* shape;
        {
            const int primitiveIndex = expKey.m_primitiveIndex;
            unsigned char* const buffer = shapeBuffer;
            const int bufferSize = (int)sizeof(collector->m_shapeBuffer);
            const hkUint16* custom = &decoder.m_sharedVerticesIndex[decoder.getPrimitive(primitiveIndex)->m_indices[0]];
            const hkUint16 data = custom[0];
            float convexRadius;
            if (data & 0xc0)
            {
                convexRadius = hknpCompressedMeshShapeInternals::decode16((const short&)custom[2]);
            }
            else
            {
                convexRadius = _mm_cvtss_f32(_mm_load_ss(&m_convexRadius));
            }

            hkAabb aabb;
            if (((data >> 4) & 3) == hkcdStaticMeshTreeBase::CM_GLOBAL)
            {
                aabb.setEmpty();
            }
            else
            {
                decoder.getPrimitiveAabb(primitiveIndex, aabb);
            }

            const int numVertices = decoder.getCustomPrimitiveNumVertices(primitiveIndex);
            const int customType = decoder.getCustomPrimitiveType(primitiveIndex);
            const int numVerticesPadded = (numVertices + 3) & ~3;

            hkcdVertex vertexBuffer[2];
            hkcdVertex* vertices;
            hknpConvexShape* convexShape;
            if (customType == 2)
            {
                (void)bufferSize;
                convexShape = ::new (buffer) hknpConvexShape(numVerticesPadded, convexRadius, (int)sizeof(hknpConvexShape));
                convexShape->setMemorySizeAndFlags(0);
                vertices = convexShape->accessVertices().begin();
            }
            else
            {
                convexRadius *= collector->m_scaleOut.getComponent<0>();
                convexShape = 0;
                vertices = vertexBuffer;
            }

            {
                const int numCustomVerts = hkMath::min2(decoder.getCustomPrimitiveNumVertices(primitiveIndex), numVertices);
                const hkUint16 firstShared = decoder.m_sharedVerticesIndex[decoder.getPrimitive(primitiveIndex)->m_indices[0] + 1];
                hkVector4f* verticesOutBase = (hkVector4f*)vertices;
                switch (decoder.getCustomPrimitiveCompressionMode(primitiveIndex))
                {
                case hkcdStaticMeshTreeBase::CM_GLOBAL:
                {
                    hkVector4f* verticesOut = verticesOutBase;
                    const hkUint64* vdata = decoder.m_sharedVertices + firstShared;
                    int i = 0;
                    for (; i < numCustomVerts - 1; i += 2)
                    {
                        hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21>::decode(decoder.m_sharedParms.m_origin, decoder.m_sharedParms.m_scale, hkcdStaticMeshTreeBase::getPackedData(vdata, i), verticesOut[i]);
                        hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21>::decode(decoder.m_sharedParms.m_origin, decoder.m_sharedParms.m_scale, hkcdStaticMeshTreeBase::getPackedData(vdata, i + 1), verticesOut[i + 1]);
                    }
                    for (; i < numCustomVerts; i++)
                    {
                        hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21>::decode(decoder.m_sharedParms.m_origin, decoder.m_sharedParms.m_scale, hkcdStaticMeshTreeBase::getPackedData(vdata, i), verticesOut[i]);
                    }
                    break;
                }
                case hkcdStaticMeshTreeBase::CM_LOCAL_4:
                {
                    hkVector4f* __restrict verticesOut = verticesOutBase;
                    hkcdStaticMeshTreeBase::CodecParameters codecParameters;
                    hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11>::setupParameters(aabb, codecParameters);
                    const hkUint32* vdata = (const hkUint32*)(decoder.m_sharedVertices + firstShared);
                    int i = 0;
                    for (; i < numCustomVerts - 1; i += 2)
                    {
                        hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11>::decode(aabb.m_min, codecParameters.m_scale, hkcdStaticMeshTreeBase::getPackedData(vdata, i), verticesOut[i]);
                        hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11>::decode(aabb.m_min, codecParameters.m_scale, hkcdStaticMeshTreeBase::getPackedData(vdata, i + 1), verticesOut[i + 1]);
                    }
                    for (; i < numCustomVerts; i++)
                    {
                        hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11>::decode(aabb.m_min, codecParameters.m_scale, hkcdStaticMeshTreeBase::getPackedData(vdata, i), verticesOut[i]);
                    }
                    break;
                }
                case hkcdStaticMeshTreeBase::CM_LOCAL_2:
                {
                    hkVector4f* verticesOut = verticesOutBase;
                    hkcdStaticMeshTreeBase::CodecParameters codecParameters;
                    hkcdStaticMeshTreeBase::VertexCODEC<hkUint16, 5, 5>::setupParameters(aabb, codecParameters);
                    const __m128 l2Origin = aabb.m_min.m_quad;
                    const __m128 l2Scale = codecParameters.m_scale.m_quad;
                    const hkUint16* vdata = (const hkUint16*)(decoder.m_sharedVertices + firstShared);
                    int i = 0;
                    for (; i < numCustomVerts - 1; i += 2)
                    {
                        {
                            const hkUint32 value = hkcdStaticMeshTreeBase::getPackedData(vdata, i);
                            hkIntVector xyz; xyz.set((int)(value & 0x1f), (int)((value >> 5) & 0x1f), (int)(value >> 10), 0);
                            hkVector4f rv; xyz.convertS32ToF32(rv);
                            rv.m_quad = _mm_add_ps(l2Origin, _mm_mul_ps(rv.m_quad, l2Scale));
                            verticesOut[i] = rv;
                        }
                        {
                            const hkUint32 value = hkcdStaticMeshTreeBase::getPackedData(vdata, i + 1);
                            hkIntVector xyz; xyz.set((int)(value & 0x1f), (int)((value >> 5) & 0x1f), (int)(value >> 10), 0);
                            hkVector4f rv; xyz.convertS32ToF32(rv);
                            rv.m_quad = _mm_add_ps(l2Origin, _mm_mul_ps(rv.m_quad, l2Scale));
                            verticesOut[i + 1] = rv;
                        }
                    }
                    for (; i < numCustomVerts; i++)
                    {
                        const hkUint32 value = hkcdStaticMeshTreeBase::getPackedData(vdata, i);
                        hkIntVector xyz; xyz.set((int)(value & 0x1f), (int)((value >> 5) & 0x1f), (int)(value >> 10), 0);
                        hkVector4f rv; xyz.convertS32ToF32(rv);
                        rv.m_quad = _mm_add_ps(l2Origin, _mm_mul_ps(rv.m_quad, l2Scale));
                        verticesOut[i] = rv;
                    }
                    break;
                }
                default:
                {
                    char assertBuf[512];
                    hkErrStream ostr(assertBuf, sizeof(assertBuf));
                    ostr << "Compression method #" << decoder.getCustomPrimitiveCompressionMode(primitiveIndex) << " not implemented";
                    if (hkError::messageError(0x902f09ed, assertBuf, DAT_142dbe0b0, 0x1f3))
                    {
                        __debugbreak();
                    }
                    break;
                }
                }
            }

            int numVerticesToTag = numVertices;
            int numPadded = numVerticesPadded;
            if (customType == 0)
            {
                (void)bufferSize;
                convexShape = ::new (buffer) hknpSphereShape((const hkVector4f&)vertices[0], convexRadius);
                convexShape->setMemorySizeAndFlags(0);
            }
            else if (customType == 1)
            {
                (void)bufferSize;
                convexShape = ::new (buffer) hknpCapsuleShape((const hkVector4f&)vertices[0], (const hkVector4f&)vertices[1], convexRadius);
                convexShape->setMemorySizeAndFlags(0);
                numVerticesToTag = 8;
                numPadded = 8;
            }

            hkcdVertex* verts = convexShape->accessVertices().begin();
            for (int i = 0; i < numVerticesToTag; i++)
            {
                verts[i].mul(collector->m_scaleOut);
                verts[i].setInt24W(i);
            }
            for (int i = numVerticesToTag, offset = 0; i < numPadded; i++, offset++)
            {
                verts[numVerticesToTag + offset] = verts[numVerticesToTag - 1];
            }
            shape = convexShape;
        }
        collector->m_shapeOut = shape;
        const hknpCompressedMeshShapeTreeDataRun* customRun;
        {
            const hknpCompressedMeshShapeTreeDataRun* runs = decoder.m_primitiveDataRuns;
            const hknpCompressedMeshShapeTreeDataRun* found = 0;
            const int runCount = (int)decoder.m_section->m_dataRuns.getCount();
            int searchBounds[2];
            searchBounds[1] = runCount - 1;
            searchBounds[0] = 0;
            int count = searchBounds[1] - searchBounds[0] + 1;
            while (count > 4)
            {
                const int midPoint = (searchBounds[0] + searchBounds[1]) >> 1;
                const int delta = (expKey.m_primitiveIndex) - runs[midPoint].getIndex();
                if (delta >= 0)
                {
                    if (delta < runs[midPoint].getCount())
                    {
                        found = &runs[midPoint];
                        goto foundRun_1;
                    }
                    searchBounds[0] = midPoint + 1;
                }
                else
                {
                    searchBounds[1] = midPoint;
                }
                count = searchBounds[1] - searchBounds[0] + 1;
            }
            {
                const hknpCompressedMeshShapeTreeDataRun* run = &runs[searchBounds[0]];
                for (int i = 0; i < count; i++, run++)
                {
                    const int delta = (expKey.m_primitiveIndex) - run->getIndex();
                    if (delta >= 0 && delta < run->getCount())
                    {
                        found = run;
                        break;
                    }
                }
            }
        foundRun_1:
            customRun = found;
        }
        collector->m_shapeTags[0] = customRun->getValue();
        collector->m_scaleOut = hkVector4f::getConstant<HK_QUADREAL_1>();
        return 1;
    }
    if (primitiveType == Primitive::INVALID)
    {
        {
            char assertBuf[512];
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << "Unknown primitive type in compressed mesh";
            if (hkError::messageError(0x3e89bfa8, assertBuf, DAT_142dbe020, 0x29e))
            {
                __debugbreak();
            }
        }
        __debugbreak();
        return 0;
    }

    collector->m_flags |= 0x10;
    collector->m_scaleOut = hkVector4f::getConstant<HK_QUADREAL_1>();

    scaleAndFlip = false;
    if (scale.notEqual(hkVector4f::getConstant<HK_QUADREAL_1>()).anyIsSet<hkVector4ComparisonMask::MASK_XYZ>())
    {
        if ((scale.getComponent<0>() * scale.getComponent<1>() * scale.getComponent<2>()).isSignBitSet())
        {
            scaleAndFlip = true;
        }
    }

    numKeysProcessed = 0;
    numTrianglesDecoded = 0;
    maxKeys = hkMath::min2(numKeys, 10);
    nextKeySameQuad = false;

    for (;;)
    {
        const hknpCompressedMeshShapeTreeDataRun* triRun;
        {
            const hknpCompressedMeshShapeTreeDataRun* runs = decoder.m_primitiveDataRuns;
            const hknpCompressedMeshShapeTreeDataRun* found = 0;
            int searchBounds[2] = { 0, (int)decoder.m_section->m_dataRuns.getCount() - 1 };
            int count = searchBounds[1] - searchBounds[0] + 1;
            while (count > 4)
            {
                const int midPoint = (searchBounds[0] + searchBounds[1]) >> 1;
                const int delta = (expKey.m_primitiveIndex) - runs[midPoint].getIndex();
                if (delta >= 0)
                {
                    if (delta < runs[midPoint].getCount())
                    {
                        found = &runs[midPoint];
                        goto foundRun_2;
                    }
                    searchBounds[0] = midPoint + 1;
                }
                else
                {
                    searchBounds[1] = midPoint;
                }
                count = searchBounds[1] - searchBounds[0] + 1;
            }
            {
                const hknpCompressedMeshShapeTreeDataRun* run = &runs[searchBounds[0]];
                for (int i = 0; i < count; i++, run++)
                {
                    const int delta = (expKey.m_primitiveIndex) - run->getIndex();
                    if (delta >= 0 && delta < run->getCount())
                    {
                        found = run;
                        break;
                    }
                }
            }
        foundRun_2:
            triRun = found;
        }
        sharedShapeTag = triRun->getValue();
        {
            const Primitive& primitive = decoder.m_primitives[expKey.m_primitiveIndex];
            {
                const int vIdx = primitive.m_indices[0];
                if (vIdx >= decoder.m_firstSharedIndex)
                {
                    const hkUint16 sharedIndex = decoder.m_sharedVerticesIndex[vIdx];
                    hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21>::decode(decoder.m_sharedParms.m_origin, decoder.m_sharedParms.m_scale, decoder.m_sharedVertices[sharedIndex], rawVertices[0]);
                }
                else
                {
                    hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11>::decode(decoder.m_packedParms.m_origin, decoder.m_packedParms.m_scale, decoder.m_packedVertices[vIdx], rawVertices[0]);
                }
            }
            {
                const int vIdx = primitive.m_indices[1];
                if (vIdx >= decoder.m_firstSharedIndex)
                {
                    const hkUint16 sharedIndex = decoder.m_sharedVerticesIndex[vIdx];
                    hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21>::decode(decoder.m_sharedParms.m_origin, decoder.m_sharedParms.m_scale, decoder.m_sharedVertices[sharedIndex], rawVertices[1]);
                }
                else
                {
                    hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11>::decode(decoder.m_packedParms.m_origin, decoder.m_packedParms.m_scale, decoder.m_packedVertices[vIdx], rawVertices[1]);
                }
            }
            {
                const int vIdx = primitive.m_indices[2];
                if (vIdx >= decoder.m_firstSharedIndex)
                {
                    const hkUint16 sharedIndex = decoder.m_sharedVerticesIndex[vIdx];
                    hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21>::decode(decoder.m_sharedParms.m_origin, decoder.m_sharedParms.m_scale, decoder.m_sharedVertices[sharedIndex], rawVertices[2]);
                }
                else
                {
                    hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11>::decode(decoder.m_packedParms.m_origin, decoder.m_packedParms.m_scale, decoder.m_packedVertices[vIdx], rawVertices[2]);
                }
            }
            {
                const int vIdx = primitive.m_indices[3];
                if (vIdx >= decoder.m_firstSharedIndex)
                {
                    const hkUint16 sharedIndex = decoder.m_sharedVerticesIndex[vIdx];
                    hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21>::decode(decoder.m_sharedParms.m_origin, decoder.m_sharedParms.m_scale, decoder.m_sharedVertices[sharedIndex], rawVertices[3]);
                }
                else
                {
                    hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11>::decode(decoder.m_packedParms.m_origin, decoder.m_packedParms.m_scale, decoder.m_packedVertices[vIdx], rawVertices[3]);
                }
            }
            numTrianglesDecoded = primitive.m_indices[2] != primitive.m_indices[3] ? 2 : 1;
        }
        rawVertices[0].mul(scale);
        rawVertices[1].mul(scale);
        rawVertices[2].mul(scale);
        rawVertices[3].mul(scale);
        for (;;)
        {
            hkVector4f* triangleVertices = &collector->m_vertices[numKeysProcessed * 4];
            flags = 0;

            const bool isQuad = expKey.m_triangleIndex == 0 && hknpCompressedMeshShapeInternals::isTrianglePartOfQuad(this, primitiveKey);
            if (isQuad)
            {
                flags |= 0x1000;
                triangleVertices[0] = rawVertices[0];
                triangleVertices[2] = rawVertices[2];
                if (!scaleAndFlip)
                {
                    triangleVertices[1] = rawVertices[1];
                    triangleVertices[3] = rawVertices[3];
                }
                else
                {
                    triangleVertices[1] = rawVertices[3];
                    triangleVertices[3] = rawVertices[1];
                }
            }
            else
            {
                triangleVertices[0] = rawVertices[0];
                triangleVertices[3] = rawVertices[0];
                if (!scaleAndFlip)
                {
                    triangleVertices[1] = rawVertices[1 + expKey.m_triangleIndex];
                    triangleVertices[2] = rawVertices[2 + expKey.m_triangleIndex];
                }
                else
                {
                    triangleVertices[1] = rawVertices[2 + expKey.m_triangleIndex];
                    triangleVertices[2] = rawVertices[1 + expKey.m_triangleIndex];
                }
            }

            flags |= 0x9c3;
            if (hknpCompressedMeshShapeInternals::isTriangleInterior(this, primitiveKey))
            {
                flags |= 0x20;
            }
            collector->m_trianglesFlags[numKeysProcessed] = flags;
            collector->m_shapeTags[numKeysProcessed] = sharedShapeTag;
            numKeysProcessed++;
            if (numKeysProcessed == maxKeys)
            {
                return numKeysProcessed;
            }

            nextKeyShifted = getPrimitiveKey(keys[numKeysProcessed]);
            nextKeySameQuad = ((nextKeyShifted ^ primitiveKey) & ~1u) == 0;
            primitiveKey = nextKeyShifted;

            if (numTrianglesDecoded == 1 || !nextKeySameQuad)
            {
                break;
            }
            expKey.m_triangleIndex = 1;
        }

        expKey.setPrimitiveKey(primitiveKey);
        if (expKey.m_sectionIndex != decoder.m_sectionIndex)
        {
            decoder.m_section = &decoder.m_mesh->m_sections[expKey.m_sectionIndex];
            decoder.m_sectionIndex = expKey.m_sectionIndex;
            decoder.m_packedParms.load(decoder.m_section->m_codecParms);
            decoder.m_packedVertices = decoder.m_mesh->m_packedVertices.begin() + decoder.m_section->m_firstPackedVertex;
            decoder.m_sharedVertices = decoder.m_mesh->m_sharedVertices.begin() + ((int)decoder.m_section->m_page << 16);
            decoder.m_sharedVerticesIndex = decoder.m_mesh->m_sharedVerticesIndex.begin() + decoder.m_section->m_sharedVertices.getFirstShared();
            decoder.m_primitiveDataRuns = decoder.m_mesh->m_primitiveDataRuns.begin() + decoder.m_section->m_dataRuns.getFirst();
            decoder.m_firstSharedIndex = (int)decoder.m_section->m_sharedVertices.getFirstLocal();
            decoder.m_primitives = decoder.m_mesh->m_primitives.begin() + decoder.m_section->m_primitives.getFirst();
            decoder.m_sharedVerticesIndex = decoder.m_sharedVerticesIndex - decoder.m_section->m_sharedVertices.getFirstLocal();
        }
        const Primitive::Type nextType = decoder.getPrimitiveType(expKey.m_primitiveIndex);
        if (nextType == Primitive::CUSTOM || nextType == Primitive::INVALID)
        {
            break;
        }
    }

    return numKeysProcessed;
}
}   // namespace f4m_14157b450

// @f4 0x14157c7f0
// hknpCompressedMeshShape::queryAabbImpl   hknpcompressedmeshshape.cpp:346
namespace f4m_14157c800 {
struct hknpCompressedMeshShapeTree {
  char m_nodes[16];
  hkAabb m_domain;
  int m_numPrimitiveKeys, m_bitsPerKey;
};
struct hkcdSimdTree {
  struct Node {
    char bounds[112];
    __m128 lx, hx;
  };
  struct LeafCollector {
    virtual ~LeafCollector() {}
    virtual void addLeaves(const unsigned *, int) = 0;
  };
  int m_storage;
  Node *m_nodes;
};
struct hknpCompressedMeshShapeData {
  char m_reference[16];
  hknpCompressedMeshShapeTree m_tree;
  char m_sections[0xb0 - 0x10 - sizeof(hknpCompressedMeshShapeTree)];
  hkcdSimdTree m_simdTree;
};
struct hknpCollisionQueryContext {
  void *m_dispatcher, *m_shapeTagCodec;
};
struct hknpAabbQuery {
  char m_filter[32];
  hkAabb m_aabb;
};
struct hknpQueryFilterData;
struct hknpShapeQueryInfo {
  char m_shapeInfo[40];
  void *m_shapeKeyMask;
};
class hknpCompressedMeshShape {
  char m_shape[0x58];
  hknpCompressedMeshShapeData *m_data;

public:
  virtual void queryAabbImpl(hknpCollisionQueryContext *, const hknpAabbQuery &,
                             const hknpShapeQueryInfo &,
                             const hknpQueryFilterData &,
                             const hknpShapeQueryInfo &, hkArray<unsigned> *,
                             hkAabb *) const;
};
extern const __m128 DAT_14382ab70;
struct MeshDecoder {
  __m128 m_sharedParms[2], m_packedParms[2];
  const hknpCompressedMeshShapeTree *m_mesh;
  const void *m_section, *m_primitives, *m_packedVertices, *m_sharedVertices,
      *m_sharedVerticesIndex, *m_primitiveDataRuns;
  int m_firstSharedIndex, m_sectionIndex, m_nodeSectionIndex;
  MeshDecoder() {
    m_sharedParms[0] = _mm_setzero_ps();
    m_sharedParms[1] = _mm_setzero_ps();
    m_packedParms[0] = _mm_setzero_ps();
    m_packedParms[1] = _mm_setzero_ps();
    m_mesh = 0;
    m_section = 0;
    m_primitives = 0;
    m_packedVertices = 0;
    m_sharedVertices = 0;
    m_sharedVerticesIndex = 0;
    m_primitiveDataRuns = 0;
    m_firstSharedIndex = 0;
    m_sectionIndex = -1;
    m_nodeSectionIndex = -1;
  }
  void initialize(const hknpCompressedMeshShapeTree &tree) {
    m_mesh = &tree;
    m_sharedParms[1] =
        _mm_sub_ps(tree.m_domain.m_max.m_quad, tree.m_domain.m_min.m_quad);
    m_sharedParms[0] = tree.m_domain.m_min.m_quad;
    m_sharedParms[1] = _mm_mul_ps(m_sharedParms[1], DAT_14382ab70);
  }
};
class hknpCompressedMeshShapeInternals {
public:
  template <class T> struct AabbOverlaps : hkcdSimdTree::LeafCollector {
    MeshDecoder m_decoder;
    int m_bitsShift;
    void *m_mask;
    hknpCollisionQueryContext *m_queryContext;
    const hknpAabbQuery *m_query;
    const hknpShapeQueryInfo *m_queryShapeInfo;
    const hknpCompressedMeshShape *m_targetShape;
    const hknpShapeQueryInfo *m_targetShapeInfo;
    void *m_shapeTagCodec;
    const hknpQueryFilterData *m_targetShapeFilterData;
    T *m_collector;
    virtual void addLeaves(const unsigned *, int);
  };
};
typedef hknpCompressedMeshShapeInternals::AabbOverlaps<hkArray<unsigned>>
    MeshQuery;
extern void hkcdTreeQueries_aabbOverlapsNearMiss(const hknpCompressedMeshShapeTree &, const hkAabb &,
                          void *, hkAabb &);
extern void hkcdSimdTree_aabbOverlaps_OutOfLine(const hkcdSimdTree *, const hkAabb &, void *,
                          unsigned);
extern void hkcdTreeQueries_unary(const hknpCompressedMeshShapeTree &, void *, void *);
struct TreeSlot {
  hkAabb m_bounds;
  int m_index;
};
template <class T> class hkLocalArray : public hkArray<T> {
  T *m_localMemory;
  int m_initialCapacity;

public:
  __forceinline hkLocalArray(int n) : m_initialCapacity(n) {
    this->m_data = n ? hkAllocateStack<T>(n) : 0;
    this->m_capacityAndFlags = n | this->DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data)
      this->clear();
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }
};
struct OverlapWrapper {
  MeshQuery &m_query;
  hkAabb m_aabb;
};
// src: PC_PDB_2019 0x14157c800
void hknpCompressedMeshShape::queryAabbImpl(
    hknpCollisionQueryContext *queryContext, const hknpAabbQuery &query,
    const hknpShapeQueryInfo &queryShapeInfo,
    const hknpQueryFilterData &targetShapeFilterData,
    const hknpShapeQueryInfo &targetShapeInfo, hkArray<unsigned> *hits,
    hkAabb *nmpInOut) const {
  MeshQuery cmsQuery;
  const hknpCompressedMeshShapeTree &tree = m_data->m_tree;
  cmsQuery.m_decoder.initialize(tree);
  cmsQuery.m_bitsShift = 32 - tree.m_bitsPerKey;
  cmsQuery.m_mask = targetShapeInfo.m_shapeKeyMask;
  cmsQuery.m_queryContext = queryContext;
  cmsQuery.m_query = &query;
  cmsQuery.m_queryShapeInfo = &queryShapeInfo;
  cmsQuery.m_targetShape = this;
  cmsQuery.m_targetShapeInfo = &targetShapeInfo;
  cmsQuery.m_shapeTagCodec = queryContext->m_shapeTagCodec;
  cmsQuery.m_targetShapeFilterData = &targetShapeFilterData;
  cmsQuery.m_collector = hits;
  if (nmpInOut)
    hkcdTreeQueries_aabbOverlapsNearMiss(tree, query.m_aabb, &cmsQuery, *nmpInOut);
  else if (_mm_movemask_ps(_mm_cmple_ps(m_data->m_simdTree.m_nodes->lx,
                                        m_data->m_simdTree.m_nodes->hx)))
    hkcdSimdTree_aabbOverlaps_OutOfLine(&m_data->m_simdTree, query.m_aabb, &cmsQuery, 1);
  else {
    OverlapWrapper wrapper = {cmsQuery, query.m_aabb};
    hkLocalArray<TreeSlot> stack(64);
    hkcdTreeQueries_unary(tree, &stack, &wrapper);
  }
}
}   // namespace f4m_14157c800

// @f4 0x14157ca80
// hknpCompressedMeshShape::queryAabbImpl   hknpcompressedmeshshape.cpp:383
namespace f4m_14157ca90 {
struct hknpCompressedMeshShapeTree {
  char m_nodes[16];
  hkAabb m_domain;
  int m_numPrimitiveKeys, m_bitsPerKey;
};
struct hkcdSimdTree {
  struct Node {
    char bounds[112];
    __m128 lx, hx;
  };
  struct LeafCollector {
    virtual ~LeafCollector() {}
    virtual void addLeaves(const unsigned *, int) = 0;
  };
  int m_storage;
  Node *m_nodes;
};
struct hknpCompressedMeshShapeData {
  char m_reference[16];
  hknpCompressedMeshShapeTree m_tree;
  char m_sections[0xb0 - 0x10 - sizeof(hknpCompressedMeshShapeTree)];
  hkcdSimdTree m_simdTree;
};
struct hknpCollisionQueryContext {
  void *m_dispatcher, *m_shapeTagCodec;
};
struct hknpAabbQuery {
  char m_filter[32];
  hkAabb m_aabb;
};
struct hknpQueryFilterData;
class hknpCollisionQueryCollector;
struct hknpShapeQueryInfo {
  char m_shapeInfo[40];
  void *m_shapeKeyMask;
};
class hknpCompressedMeshShape {
  char m_shape[0x58];
  hknpCompressedMeshShapeData *m_data;

public:
  virtual void queryAabbImpl(hknpCollisionQueryContext *, const hknpAabbQuery &,
                             const hknpShapeQueryInfo &,
                             const hknpQueryFilterData &,
                             const hknpShapeQueryInfo &, hknpCollisionQueryCollector *,
                             hkAabb *) const;
};
extern const __m128 DAT_14382ab70;
struct MeshDecoder {
  __m128 m_sharedParms[2], m_packedParms[2];
  const hknpCompressedMeshShapeTree *m_mesh;
  const void *m_section, *m_primitives, *m_packedVertices, *m_sharedVertices,
      *m_sharedVerticesIndex, *m_primitiveDataRuns;
  int m_firstSharedIndex, m_sectionIndex, m_nodeSectionIndex;
  MeshDecoder() {
    m_sharedParms[0] = _mm_setzero_ps();
    m_sharedParms[1] = _mm_setzero_ps();
    m_packedParms[0] = _mm_setzero_ps();
    m_packedParms[1] = _mm_setzero_ps();
    m_mesh = 0;
    m_section = 0;
    m_primitives = 0;
    m_packedVertices = 0;
    m_sharedVertices = 0;
    m_sharedVerticesIndex = 0;
    m_primitiveDataRuns = 0;
    m_firstSharedIndex = 0;
    m_sectionIndex = -1;
    m_nodeSectionIndex = -1;
  }
  void initialize(const hknpCompressedMeshShapeTree &tree) {
    m_mesh = &tree;
    m_sharedParms[1] =
        _mm_sub_ps(tree.m_domain.m_max.m_quad, tree.m_domain.m_min.m_quad);
    m_sharedParms[0] = tree.m_domain.m_min.m_quad;
    m_sharedParms[1] = _mm_mul_ps(m_sharedParms[1], DAT_14382ab70);
  }
};
class hknpCompressedMeshShapeInternals {
public:
  template <class T> struct AabbOverlaps : hkcdSimdTree::LeafCollector {
    MeshDecoder m_decoder;
    int m_bitsShift;
    void *m_mask;
    hknpCollisionQueryContext *m_queryContext;
    const hknpAabbQuery *m_query;
    const hknpShapeQueryInfo *m_queryShapeInfo;
    const hknpCompressedMeshShape *m_targetShape;
    const hknpShapeQueryInfo *m_targetShapeInfo;
    void *m_shapeTagCodec;
    const hknpQueryFilterData *m_targetShapeFilterData;
    T *m_collector;
    virtual void addLeaves(const unsigned *, int);
  };
};
class hknpCollisionQueryCollector;
typedef hknpCompressedMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector>
    MeshQuery;
extern void hkcdTreeQueries_aabbOverlapsNearMiss_2(const hknpCompressedMeshShapeTree &, const hkAabb &,
                          void *, hkAabb &);
extern void hkcdSimdTree_aabbOverlapsNearMiss_OutOfLine(const hkcdSimdTree *, const hkAabb &, void *, hkAabb &,
                          unsigned);
extern void hkcdSimdTree_aabbOverlaps_OutOfLine(const hkcdSimdTree *, const hkAabb &, void *,
                          unsigned);
extern void hkcdTreeQueries_unary_2(const hknpCompressedMeshShapeTree &, void *, void *);
struct TreeSlot {
  hkAabb m_bounds;
  int m_index;
};
template <class T> class hkLocalArray : public hkArray<T> {
  T *m_localMemory;
  int m_initialCapacity;

public:
  __forceinline hkLocalArray(int n) : m_initialCapacity(n) {
    this->m_data = n ? hkAllocateStack<T>(n) : 0;
    this->m_capacityAndFlags = n | this->DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data)
      this->clear();
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }
};
struct OverlapWrapper {
  MeshQuery &m_query;
  hkAabb m_aabb;
};
// src: PC_PDB_2019 0x14157ca90
void hknpCompressedMeshShape::queryAabbImpl(
    hknpCollisionQueryContext *queryContext, const hknpAabbQuery &query,
    const hknpShapeQueryInfo &queryShapeInfo,
    const hknpQueryFilterData &targetShapeFilterData,
    const hknpShapeQueryInfo &targetShapeInfo, hknpCollisionQueryCollector *collector,
    hkAabb *nmpInOut) const {
  MeshQuery cmsQuery;
  const hknpCompressedMeshShapeTree &tree = m_data->m_tree;
  cmsQuery.m_decoder.initialize(tree);
  cmsQuery.m_bitsShift = 32 - tree.m_bitsPerKey;
  cmsQuery.m_mask = targetShapeInfo.m_shapeKeyMask;
  cmsQuery.m_queryContext = queryContext;
  cmsQuery.m_query = &query;
  cmsQuery.m_queryShapeInfo = &queryShapeInfo;
  cmsQuery.m_targetShape = this;
  cmsQuery.m_targetShapeInfo = &targetShapeInfo;
  cmsQuery.m_shapeTagCodec = queryContext->m_shapeTagCodec;
  cmsQuery.m_targetShapeFilterData = &targetShapeFilterData;
  cmsQuery.m_collector = collector;
  int useSimdTree = _mm_movemask_ps(_mm_cmple_ps(m_data->m_simdTree.m_nodes->lx,
                                                m_data->m_simdTree.m_nodes->hx));
  if (nmpInOut) {
    if (useSimdTree)
      hkcdSimdTree_aabbOverlapsNearMiss_OutOfLine(&m_data->m_simdTree, query.m_aabb, &cmsQuery, *nmpInOut, 1);
    else
      hkcdTreeQueries_aabbOverlapsNearMiss_2(tree, query.m_aabb, &cmsQuery, *nmpInOut);
  } else if (useSimdTree)
    hkcdSimdTree_aabbOverlaps_OutOfLine(&m_data->m_simdTree, query.m_aabb, &cmsQuery, 1);
  else {
    OverlapWrapper wrapper = {cmsQuery, query.m_aabb};
    hkLocalArray<TreeSlot> stack(64);
    hkcdTreeQueries_unary_2(tree, &stack, &wrapper);
  }
}
}   // namespace f4m_14157ca90

// @f4 0x141597dc0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::closest<hknpCompressedMeshShapeTree,hknpCompressedMeshShapeInternals::GetClosestPointsToConvexQueryUnscaled>   hkcdtreequeries.inl:433
namespace f4m_141597dd0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" const __m128 DAT_143828570;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int elemSize);
};

class hkLifoAllocator : public hkMemoryAllocator {
public:
    void* m_impl;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;

protected:
    void* allocateFromNewSlab(int numBytes);
    void slowBlockFree(void* p, int numBytesAligned);

public:
    __forceinline void* fastBlockAlloc(int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        void* cur = m_cur;
        void* next = static_cast<char*>(cur) + numBytes;
        if (numBytes <= m_slabSize && next <= m_end) {
            m_cur = next;
            return cur;
        }
        return allocateFromNewSlab(numBytes);
    }

    __forceinline void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize &&
            static_cast<char*>(p) + numBytes == static_cast<char*>(m_cur) &&
            m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            slowBlockFree(p, numBytes);
        }
    }
};

struct hkContainerHeapAllocator {
    struct Allocator : public hkMemoryAllocator {};
    __forceinline hkMemoryAllocator& get() const;
};

extern "C" hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

__forceinline hkMemoryAllocator& hkContainerHeapAllocator::get() const
{
    return hkContainerHeapAllocator_s_alloc;
}

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline hkArrayBase()
        : m_data(nullptr), m_size(0), m_capacityAndFlags(static_cast<int>(0x80000000u))
    {
    }
};

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
public:
    __forceinline hkArray() : hkArrayBase<T>() {}
    __forceinline ~hkArray()
    {
        int capFlags = this->m_capacityAndFlags;
        this->m_size = 0;
        if (capFlags >= 0) {
            Allocator().get().bufFree(this->m_data, (capFlags & 0x3fffffff) * static_cast<int>(sizeof(T)));
        }
    }
};

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator> {
public:
    T* m_localMemory;
    int m_initialCapacity;

    __forceinline explicit hkLocalArray(int capacity)
        : hkArray<T, hkContainerHeapAllocator>(), m_initialCapacity(capacity)
    {
        hkLifoAllocator* alloc = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int bytes = (capacity * static_cast<int>(sizeof(T)) + 127) & ~127;
        T* mem = static_cast<T*>(alloc->fastBlockAlloc(bytes));
        this->m_data = mem;
        m_localMemory = mem;
        this->m_capacityAndFlags = capacity | static_cast<int>(0x80000000u);
    }

    __forceinline ~hkLocalArray()
    {
        T* localMem = m_localMemory;
        if (localMem == this->m_data) {
            this->m_size = 0;
        }
        int bytes = (m_initialCapacity * static_cast<int>(sizeof(T)) + 127) & ~127;
        hkLifoAllocator* alloc = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        alloc->fastBlockFree(localMem, bytes);
    }
};

class hkVector4f {
public:
    __m128 m_quad;

    __forceinline void operator=(const hkVector4f& o) { m_quad = o.m_quad; }
};

class hkSimdFloat32 {
public:
    __m128 m_real;

    __forceinline void operator=(const hkSimdFloat32& o) { m_real = o.m_real; }
};

class hkAabb {
public:
    hkVector4f m_min;
    hkVector4f m_max;

    __forceinline void operator=(const hkAabb& other)
    {
        m_min.m_quad = other.m_min.m_quad;
        m_max.m_quad = other.m_max.m_quad;
    }
    __forceinline void getCenter(hkVector4f& c) const
    {
        c.m_quad = _mm_mul_ps(_mm_add_ps(m_min.m_quad, m_max.m_quad), DAT_143828570);
    }
    __forceinline void getHalfExtents(hkVector4f& he) const
    {
        he.m_quad = _mm_mul_ps(_mm_sub_ps(m_max.m_quad, m_min.m_quad), DAT_143828570);
    }
};

namespace hkcdTreeQueriesStacks {
    template <int N, typename T>
    struct Dynamic {
        hkLocalArray<T> m_stack;
        __forceinline Dynamic() : m_stack(N) {}
        __forceinline ~Dynamic() {}
    };
}

namespace hkcdStaticTree { class DynamicStorage5 {}; template <class S> struct Tree { struct Slot { hkVector4f m_vecs[3]; }; }; }
struct hknpCompressedMeshShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5> { typedef Slot NodeHandle; };
struct hknpCompressedMeshShapeInternals { struct GetClosestPointsToConvexQueryUnscaled {}; };

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <class QUERY>
    struct ClosestFromAabbWrapper {
        QUERY* m_query;
        hkAabb m_aabb;
        hkVector4f m_center;
        hkVector4f m_halfExtents;
        hkSimdFloat32 m_bestDistanceSquared;
        uint32_t m_hasHit;

        __forceinline ClosestFromAabbWrapper(const hkAabb& aabb, QUERY& query, const hkSimdFloat32& initDistSq)
            : m_query(&query), m_hasHit(0)
        {
            aabb.getCenter(m_center);
            aabb.getHalfExtents(m_halfExtents);
            m_aabb = aabb;
            m_bestDistanceSquared = initDistSq;
        }
    };

    template <class TREE, class STACK_INST, class WRAPPER>
    static void unary(const TREE& tree, STACK_INST& stack, WRAPPER& wrapper);

    template <class TREE, class WRAPPER>
    static __forceinline void unary(const TREE& tree, WRAPPER& wrapper)
    {
        STACK<STACK_SIZE, typename TREE::NodeHandle> stack;
        unary(tree, stack, wrapper);
    }

    template <class TREE, class QUERY>
    static hkSimdFloat32 closest(
        const TREE& tree,
        const hkAabb& aabb,
        QUERY& query,
        const hkSimdFloat32& initialDistanceSquared);
};

// src: PC_PDB_2019 0x141597dd0
template <>
template <>
hkSimdFloat32 hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::closest<
    hknpCompressedMeshShapeTree,
    hknpCompressedMeshShapeInternals::GetClosestPointsToConvexQueryUnscaled >(
    const hknpCompressedMeshShapeTree& tree,
    const hkAabb& aabb,
    hknpCompressedMeshShapeInternals::GetClosestPointsToConvexQueryUnscaled& query,
    const hkSimdFloat32& initialDistanceSquared)
{
    ClosestFromAabbWrapper<hknpCompressedMeshShapeInternals::GetClosestPointsToConvexQueryUnscaled > masterQuery(aabb, query, initialDistanceSquared);
    unary(tree, masterQuery);
    return masterQuery.m_bestDistanceSquared;
}
}   // namespace f4m_141597dd0

// @f4 0x141599380
// hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::convertFromDynamicTree<hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>   hkcdstatictree.inl:15
namespace f4m_141599390 {
#define g_vectorfConstants g_vectorfConstants_f

namespace hkcdDynamicTree {
struct CodecRawUlong {
  hkAabb m_aabb;
  hkUlong m_parent, m_children[2];
};
struct DynamicStoragePtr {
  hkArray<CodecRawUlong> m_nodes;
  hkUlong m_firstFree;
  DynamicStoragePtr() : m_firstFree(0) {}
};
template <class Storage> struct Tree : Storage {
  unsigned m_numLeaves, m_path;
  hkUlong m_root;
  Tree() {
    m_nodes.clearAndDeallocate();
    m_firstFree = 0;
    m_root = 0;
    m_path = 0;
    m_numLeaves = 0;
  }
  template <class Other> void copyTo(Other &output) const;
};
} // namespace hkcdDynamicTree
template <class Key, class Data, int SubTreeBits, int PrimitiveBits>
struct hkcdStaticMeshTreeCommonConfig {};
struct hknpCompressedMeshShapeTreeDataRun;
template <class Config, class Run> struct hkcdStaticMeshTree {
  struct DynamicTree
      : hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> {};
};
namespace hkcdStaticTree {
struct Codec3Axis {
  unsigned char m_xyz[3];
  static void pack(const hkAabb &, const hkAabb &, Codec3Axis &);
  static void unpack(const hkAabb &, const Codec3Axis &, hkAabb &);
};
struct Codec3Axis4 : Codec3Axis {
  unsigned char m_data;
  void setData(int data) { m_data = static_cast<unsigned char>(data << 1); }
  void setDelta(int delta) { m_data = static_cast<unsigned char>(delta | 1); }
};
class DynamicStorage4 {
public:
  hkArray<Codec3Axis4> m_nodes;
};
template <class Storage> struct Tree : Storage {
  hkAabb m_domain;
  template <class DynamicTree>
  void convertFromDynamicTree(const DynamicTree &dTree);
};

typedef hkcdStaticMeshTree<
    hkcdStaticMeshTreeCommonConfig<unsigned, hkUlong, 11, 21>,
    hknpCompressedMeshShapeTreeDataRun>::DynamicTree DynamicTree;
template <>
template <>
// src: PC_PDB_2019 0x141599390
void Tree<DynamicStorage4>::convertFromDynamicTree<DynamicTree>(
    const DynamicTree &dTree) {
  m_nodes.clear();
  m_domain.setEmpty();
  if (!dTree.m_numLeaves)
    return;
  DynamicTree tree;
  dTree.copyTo(tree);
  const int count = tree.m_numLeaves * 2 - 1;
  hkArray<hkAabb> bounds(count + 1);
  bounds[0] = tree.m_nodes[1].m_aabb;
  m_nodes.setSize(count);
  m_domain = bounds[0];
  Codec3Axis4 *nodes = m_nodes.begin();
  const hkcdDynamicTree::CodecRawUlong *next = tree.m_nodes.begin();
  for (int i = 0; i < count; ++i) {
    const hkcdDynamicTree::CodecRawUlong &node = next[i + 1];
    hkAabb child = node.m_aabb;
    const hkAabb &parent = bounds[static_cast<int>(node.m_parent)];
    hkUlong data = node.m_children[1];
    Codec3Axis::pack(parent, child, nodes[i]);
    Codec3Axis::unpack(parent, nodes[i], bounds[i + 1]);
    if (static_cast<int>(node.m_children[0]))
      nodes[i].setDelta(static_cast<int>(data - i - 1));
    else
      nodes[i].setData(static_cast<int>(data));
  }
}
} // namespace hkcdStaticTree
}   // namespace f4m_141599390

// @f4 0x1415995f0
// hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::convertFromDynamicTree<hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>   hkcdstatictree.inl:15
namespace f4m_141599600 {
#define g_vectorfConstants g_vectorfConstants_f

namespace hkcdDynamicTree {
struct CodecRawUlong {
  hkAabb m_aabb;
  hkUlong m_parent, m_children[2];
};
struct DynamicStoragePtr {
  hkArray<CodecRawUlong> m_nodes;
  hkUlong m_firstFree;
  DynamicStoragePtr() : m_firstFree(0) {}
};
template <class Storage> struct Tree : Storage {
  unsigned m_numLeaves, m_path;
  hkUlong m_root;
  Tree() {
    m_nodes.clearAndDeallocate();
    m_firstFree = 0;
    m_root = 0;
    m_path = 0;
    m_numLeaves = 0;
  }
  template <class Other> void copyTo(Other &output) const;
};
} // namespace hkcdDynamicTree
template <class Key, class Data, int SubTreeBits, int PrimitiveBits>
struct hkcdStaticMeshTreeCommonConfig {};
struct hknpCompressedMeshShapeTreeDataRun;
template <class Config, class Run> struct hkcdStaticMeshTree {
  struct DynamicTree
      : hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> {};
};
namespace hkcdStaticTree {
struct Codec3Axis {
  unsigned char m_xyz[3];
  static void pack(const hkAabb &, const hkAabb &, Codec3Axis &);
  static void unpack(const hkAabb &, const Codec3Axis &, hkAabb &);
};
struct Codec3Axis5 : Codec3Axis {
  unsigned char m_hiData;
  unsigned char m_loData;
  void setData(int data) {
    m_hiData = static_cast<unsigned char>((data >> 8) & 0x7f);
    m_loData = static_cast<unsigned char>(data);
  }
  void setDelta(int delta) {
    int data = delta >> 1;
    m_hiData = static_cast<unsigned char>((data >> 8) | 0x80);
    m_loData = static_cast<unsigned char>(data);
  }
};
class DynamicStorage5 {
public:
  hkArray<Codec3Axis5> m_nodes;
};
template <class Storage> struct Tree : Storage {
  hkAabb m_domain;
  template <class DynamicTree>
  void convertFromDynamicTree(const DynamicTree &dTree);
};

typedef hkcdStaticMeshTree<
    hkcdStaticMeshTreeCommonConfig<unsigned, hkUlong, 11, 21>,
    hknpCompressedMeshShapeTreeDataRun>::DynamicTree DynamicTree;
template <>
template <>
// src: PC_PDB_2019 0x141599600
void Tree<DynamicStorage5>::convertFromDynamicTree<DynamicTree>(
    const DynamicTree &dTree) {
  m_nodes.clear();
  m_domain.setEmpty();
  if (!dTree.m_numLeaves)
    return;
  DynamicTree tree;
  dTree.copyTo(tree);
  const int count = tree.m_numLeaves * 2 - 1;
  hkArray<hkAabb> bounds(count + 1);
  bounds[0] = tree.m_nodes[1].m_aabb;
  m_nodes.setSize(count);
  m_domain = bounds[0];
  Codec3Axis5 *nodes = m_nodes.begin();
  const hkcdDynamicTree::CodecRawUlong *next = tree.m_nodes.begin();
  for (int i = 0; i < count; ++i) {
    const hkcdDynamicTree::CodecRawUlong &node = next[i + 1];
    hkAabb child = node.m_aabb;
    const hkAabb &parent = bounds[static_cast<int>(node.m_parent)];
    hkUlong data = node.m_children[1];
    Codec3Axis::pack(parent, child, nodes[i]);
    Codec3Axis::unpack(parent, nodes[i], bounds[i + 1]);
    if (static_cast<int>(node.m_children[0]))
      nodes[i].setDelta(static_cast<int>(data - i - 1));
    else
      nodes[i].setData(static_cast<int>(data));
  }
}
} // namespace hkcdStaticTree
}   // namespace f4m_141599600

// @f4 0x1415998b0
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::copyTo<hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>::DynamicTre   hkcddynamictree.inl:761
namespace f4m_1415998c0 {
namespace hkcdDynamicTree
{
struct AnisotropicMetric;

template <typename Index>
struct CodecRaw
{
    typedef Index NodeIndex;

    hkAabb m_aabb;
    Index m_parent;
    Index m_children[2];

    // A free node stores its successor in the first word of its bounds.
    Index getNextFree() const { return m_aabb.m_min.getQuad().m128_u64[0]; }
    hkUint32 isInternal() const { return static_cast<hkUint32>(m_children[0]); }
};

struct CodecRawUlong : CodecRaw<hkUlong>
{};

template <int, typename Metric, typename Codec>
struct DynamicStorage
{
    typedef typename Codec::NodeIndex NodeIndex;
    typedef Codec Node;

    hkArray<Codec> m_nodes;
    NodeIndex m_firstFree;
    int m_numLeaves;
    unsigned int m_path;
    NodeIndex m_root;

    hkResult reserveNodes(int numNodes);

    void clear()
    {
        m_nodes.clearAndDeallocate();
        m_firstFree = 0;
        m_root = 0;
        m_numLeaves = 0;
        m_path = 0;
    }

    NodeIndex allocateNode()
    {
        if (!m_firstFree)
            reserveNodes(1);
        const NodeIndex index = m_firstFree;
        m_firstFree = m_nodes[static_cast<int>(index)].getNextFree();
        return index;
    }
};

struct DynamicStoragePtr : DynamicStorage<0, AnisotropicMetric, CodecRawUlong>
{};

template <typename Storage>
struct Tree : Storage
{
    template <typename Destination>
    void copyTo(Destination& destination) const;
};

}

struct hknpCompressedMeshShapeTreeDataRun;

template <class T1, class T2, int N1, int N2>
struct hkcdStaticMeshTreeCommonConfig;

template <class Config, class DataRun>
struct hkcdStaticMeshTree {
    struct DynamicTree : hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> {};
};

typedef hkcdStaticMeshTree<
    hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 31>,
    hknpCompressedMeshShapeTreeDataRun>::DynamicTree StaticMeshDynamicTree;

namespace hkcdDynamicTree {

// src: shared decorated symbol
template <>
template <>
void Tree<DynamicStoragePtr>::copyTo<StaticMeshDynamicTree>(StaticMeshDynamicTree& destination) const
{
    typedef DynamicStoragePtr Storage;
    typedef StaticMeshDynamicTree Destination;
    typedef Storage::NodeIndex SourceIndex;
    typedef Destination::NodeIndex DestinationIndex;

    destination.clear();
    destination.reserveNodes(2 * this->m_numLeaves);
    if (this->m_root)
    {
        hkArray<DestinationIndex> parents;
        parents.setSize(this->m_nodes.getSize(), 0);
        hkInplaceArray<SourceIndex, 64> pending;
        // A null pending node ends the depth-first traversal.
        pending.pushBackUnchecked(0);
        hkUlong childSlot = 0;
        SourceIndex current = this->m_root;
        do
        {
            const Storage::Node& source = this->m_nodes.begin()[current];
            const DestinationIndex parent = parents[static_cast<int>(current)];
            const hkAabb bounds = source.m_aabb;

            const DestinationIndex index = destination.allocateNode();
            Destination::Node& node = destination.m_nodes.begin()[index];
            node.m_parent = parent;
            node.m_aabb = bounds;
            if (parent)
                destination.m_nodes.begin()[parent].m_children[childSlot] = index;
            else
                destination.m_root = index;

            const SourceIndex left = source.m_children[0];
            const SourceIndex right = source.m_children[1];
            if (source.isInternal())
            {
                parents[static_cast<int>(left)] = index;
                parents[static_cast<int>(right)] = index;
                pending.pushBack(right);
                current = left;
                childSlot = 0;
            }
            else
            {
                node.m_children[1] = right;
                node.m_children[0] = left;
                current = pending.back();
                pending.popBack();
                childSlot = 1;
            }
        } while (current);
    }
    destination.m_numLeaves = this->m_numLeaves;
    destination.m_path = this->m_path;
}

} // namespace hkcdDynamicTree
}   // namespace f4m_1415998c0

// @f4 0x1415d4f00
// hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>::BuildGeometryProvider<hknpCompressedMeshShapeInternals::GeometryProvider>::B   hkcdstaticmeshtreebuildtypes.inl:41
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415d4f10 {
// src: PC_PDB_2019 0x1415d4f10
// hkcdStaticMeshTree<...>::BuildGeometryProvider<hknpCompressedMeshShapeInternals::GeometryProvider> constructor:
// keeps the source geometry, starts with the identity triangle remap and marks every vertex as used.
#define HK_DISABLE_MATH_CONSTRUCTORS

// Private stand-in for hkBitField (hkArray<hkUint32> words + bit count).
class hkBitFieldStandIn
{
public:
    __forceinline hkBitFieldStandIn() : m_numBits(0) {}

    __forceinline int getNumWords() const { return (m_numBits + 31) >> 5; }

    __forceinline void setSizeAndFill(int numBits, int value)
    {
        m_numBits = numBits;
        const int numWords = getNumWords();
        m_words.setSize(numWords);
        const hkUint32 fill = value ? 0xffffffff : 0;
        hkUint32* words = m_words.begin();
        for (int i = numWords - 1; i >= 0; i--)
        {
            *words++ = fill;
        }
    }

    hkArray<hkUint32> m_words;
    int m_numBits;
};

// Private stand-in: the source geometry interface (triangle count in slot 1, vertex count in slot 2).
class hknpCompressedMeshShapeGeometryStandIn
{
public:
    virtual ~hknpCompressedMeshShapeGeometryStandIn();
    virtual int getNumTriangles() const = 0;
    virtual int getNumVertices() const = 0;
};

namespace hknpCompressedMeshShapeInternals
{
    struct GeometryProvider
    {
        hknpCompressedMeshShapeGeometryStandIn* m_geometry;
    };
}

struct hknpCompressedMeshShapeTreeDataRun;

template <typename A, typename B, int C, int D>
struct hkcdStaticMeshTreeCommonConfig;

template <typename CONFIG, typename DATARUN>
struct hkcdStaticMeshTree
{
    struct GeometryProvider
    {
        virtual ~GeometryProvider() {}
        virtual int getNumTriangles() const = 0;
    };

    template <typename GEOMETRY>
    struct BuildGeometryProvider : public GeometryProvider
    {
        BuildGeometryProvider(const GEOMETRY& geometry);
        virtual ~BuildGeometryProvider();
        virtual int getNumTriangles() const;

        const GEOMETRY* m_geometry;
        hkArray<int> m_triangleRemap;
        hkBitFieldStandIn m_usedVertices;
    };
};

typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun> CmsMeshTree;

template <>
template <>
CmsMeshTree::BuildGeometryProvider<hknpCompressedMeshShapeInternals::GeometryProvider>::BuildGeometryProvider(
    const hknpCompressedMeshShapeInternals::GeometryProvider& geometry)
    : m_geometry(&geometry)
{
    const int numTriangles = geometry.m_geometry->getNumTriangles();
    m_triangleRemap.setSize(numTriangles);
    for (int i = 0; i < m_triangleRemap.getSize(); i++)
    {
        m_triangleRemap[i] = i;
    }
    m_usedVertices.setSizeAndFill(geometry.m_geometry->getNumVertices(), 1);
}
}   // namespace f4m_1415d4f10
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415d6280
// hknpCompressedMeshShapeInternals::GeometryProvider::GeometryProvider   hknpcompressedmeshshapeinternals.inl:22
namespace f4m_1415d6290 {
class hknpCompressedMeshShapeCinfo;
struct MeshCinfoDispatch {void* field00;void* field08;void* field10;void* field18;void* field20;void* field28;int(*GetNumPrimitives)(hknpCompressedMeshShapeCinfo const*);};
class hknpCompressedMeshShapeCinfo {public:MeshCinfoDispatch* vtable;};
namespace hknpCompressedMeshShapeInternals {struct GeometryProvider {struct PrimitiveCache;hknpCompressedMeshShapeCinfo const& m_cInfo;hkArray<PrimitiveCache*,hkContainerHeapAllocator> m_primitiveCaches;GeometryProvider(hknpCompressedMeshShapeCinfo const&);};
// src: PC_PDB_2019 0x1415d6290
GeometryProvider::GeometryProvider(hknpCompressedMeshShapeCinfo const& cinfo):m_cInfo(cinfo){m_primitiveCaches.setSize(m_cInfo.vtable->GetNumPrimitives(&m_cInfo),static_cast<PrimitiveCache*>(0));}
}
}   // namespace f4m_1415d6290

// @f4 0x1415d6d00
// hknpCompressedMeshShapeData::hknpCompressedMeshShapeData   hknpcompressedmeshshapeinternals.h:88
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_1415d6d10 {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* buffer, int numBytes);

    // Takes a buffer for at least reqNumInOut elements and gives back how many fit.  src: modding community
    // (Havok headers)
    template <class T>
    HK_FORCE_INLINE T* _bufAlloc(int& reqNumInOut)
    {
        int n = reqNumInOut * (int)sizeof(T);
        T* p = static_cast<T*>(bufAlloc(n));
        reqNumInOut = n / (int)sizeof(T);
        return p;
    }
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
// The result of a Havok operation.  src: modding community (Buffout 4 PDB)
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // src: PC_PDB_2019 (bound name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    // src: PC_PDB_2019 (bound name)
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
// Havok's stack-like allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator : public hkMemoryAllocator {
protected:
    // src: PC_PDB_2019 (bound name)
    void* allocateFromNewSlab(int nbytes);
    // src: PC_PDB_2019 (bound name)
    void slowBlockFree(void* p, int nbytes);
public:

    // Takes the next block of the current slab when it fits.  src: modding community (Havok headers)
    HK_FORCE_INLINE void* fastBlockAlloc(int numBytesIn)
    {
        const int numBytes = (numBytesIn + 15) & ~15;
        void* ret = m_cur;
        void* nextPtr = static_cast<char*>(ret) + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
    // Gives back the top block of the current slab by moving the top back.  src: modding community (Havok headers)
    HK_FORCE_INLINE void fastBlockFree(void* p, int numBytesIn)
    {
        const int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && static_cast<char*>(p) + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            slowBlockFree(p, numBytes);
        }
    }

    void* m_impl;               // +08
    int m_slabSize;             // +10
    void* m_cur;                // +18
    void* m_end;                // +20
    void* m_firstNonLifoEnd;    // +28
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }
    hkMemoryAllocator& heap() { return *m_heap; }
    hkLifoAllocator m_stack;    // +00
    // The temp and solver allocators before the heap.  src: reasoned
    unsigned char pad30[0x28];
    hkMemoryAllocator* m_heap;  // +58
};
// Stack blocks for n elements, in 128-byte steps.  src: modding community (Havok headers)
template <class T>
HK_FORCE_INLINE T* hkAllocateStack(int n)
{
    return static_cast<T*>(hkMemoryRouter::getInstance().stack().fastBlockAlloc((n * (int)sizeof(T) + 127) & ~127));
}
template <class T>
HK_FORCE_INLINE void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}

// The root of Havok's classes with virtual functions.  src: modding community (Buffout 4 PDB)
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject : public hkBaseObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject() {}
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject() const;

    // A new object holds one reference and has no size of its own until the heap gives one.  src: reasoned
    HK_FORCE_INLINE hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
        }
    }

    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void removeReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSize;
        };
    };
};

// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE hkRefPtr(T* e)
    {
        if (e)
            e->addReference();
        m_pntr = e;
    }
    HK_FORCE_INLINE hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = rp.m_pntr;
        return *this;
    }
    HK_FORCE_INLINE void setAndDontIncrementRefCount(T* e)
    {
        if (m_pntr && m_pntr != e)
            m_pntr->removeReference();
        m_pntr = e;
    }
    HK_FORCE_INLINE ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    T* val() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};


// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
// Type tags that choose plain copies or constructor calls.  src: modding community (Havok headers)
struct hkTypeIsPod {};
struct hkTypeIsClass {};
template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };
template <> struct hkIsPodType<char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<float> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<double> { typedef hkTypeIsPod type; };
template <class T> struct hkIsPodType<T*> { typedef hkTypeIsPod type; };

// A typed integer id with a reserved invalid value.  src: modding community (Havok headers)
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    HK_FORCE_INLINE bool isValid() const { return m_value != INVALID_VALUE; }
    TYPE m_value;
};
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkIsPodType<hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> > { typedef hkTypeIsPod type; };

struct hknpConstraintIdDiscriminant;
struct hknpBodyIdDiscriminant;
// src: modding community (Havok headers)
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;
// src: modding community (Havok headers)
struct hknpBodyId : public hkHandle<unsigned int, 0x7fffffff, hknpBodyIdDiscriminant> {
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
// The storage of Havok's dynamic array.  src: modding community (Havok headers)
template <class T>
class hkArrayBase {
public:
    HK_FORCE_INLINE hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    HK_FORCE_INLINE hkArrayBase(T* buffer, int size, int capacityAndFlags) : m_data(buffer), m_size(size), m_capacityAndFlags(capacityAndFlags) {}
    // Adds n copies of the given elements, growing through the allocator.  src: PC_PDB_2019 (bound name)
    void _append(hkMemoryAllocator& alloc, const T* a, int numElems);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    HK_FORCE_INLINE hkArray() {}
    // An array over a buffer it does not own.  src: modding community (Havok headers)
    HK_FORCE_INLINE hkArray(T* buffer, int size, int capacity)
        : hkArrayBase<T>(buffer, size, capacity | DONT_DEALLOCATE_FLAG) {}
    // An array of n elements.  src: modding community (Havok headers)
    HK_FORCE_INLINE explicit hkArray(int n)
    {
        int cap = n;
        this->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
        this->m_data = n ? Allocator::get().template _bufAlloc<T>(cap) : 0;
        this->m_size = n;
        this->m_capacityAndFlags = cap ? cap : DONT_DEALLOCATE_FLAG;
        construct(this->m_data, n, typename hkIsPodType<T>::type());
    }
    // An array of n copies of fill.  src: modding community (Havok headers)
    HK_FORCE_INLINE hkArray(int n, const T& fill)
    {
        int cap = n;
        this->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
        this->m_data = n ? Allocator::get().template _bufAlloc<T>(cap) : 0;
        this->m_size = n;
        this->m_capacityAndFlags = cap ? cap : DONT_DEALLOCATE_FLAG;
        constructWithCopy(this->m_data, n, fill, typename hkIsPodType<T>::type());
    }
    // Default-constructs n elements.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void construct(T* p, int n, hkTypeIsPod) {}
    static HK_FORCE_INLINE void construct(T* p, int n, hkTypeIsClass)
    {
        for (int i = 0; i < n; ++i)
            new (p + i) T;
    }
    // Grows the storage when needed, at least doubling it.  src: modding community (Havok headers)
    HK_FORCE_INLINE void setSize(int n)
    {
        const int cap = getCapacity();
        if (cap < n) {
            const int cap2 = 2 * cap;
            const int newSize = n < cap2 ? cap2 : n;
            hkArrayUtil::_reserve(Allocator::get(), this, newSize, sizeof(T));
        }
        this->m_size = n;
    }
    // Grows to n elements, filling the new ones with fill.  src: modding community (Havok headers)
    HK_FORCE_INLINE void setSize(int n, const T& fill)
    {
        const int oldSize = this->m_size;
        const int cap = getCapacity();
        if (cap < n) {
            const int cap2 = 2 * cap;
            const int newSize = n < cap2 ? cap2 : n;
            hkArrayUtil::_reserve(Allocator::get(), this, newSize, sizeof(T));
        }
        this->m_size = n;
        for (int i = oldSize; i < n; i++)
            this->m_data[i] = fill;
    }
    // Adds n elements at the end.  src: modding community (Havok headers)
    HK_FORCE_INLINE void append(const T* a, int numElems) { this->_append(Allocator::get(), a, numElems); }
    // A copy of another array.  src: modding community (Havok headers)
    HK_FORCE_INLINE hkArray(const hkArray& a) { this->_append(Allocator::get(), a.m_data, a.m_size); }
    // Makes room for n elements, at least doubling the storage.  src: modding community (Havok headers)
    HK_FORCE_INLINE void reserve(int n)
    {
        const int cap = getCapacity();
        if (cap < n) {
            const int cap2 = 2 * cap;
            const int newSize = n < cap2 ? cap2 : n;
            hkArrayUtil::_reserve(Allocator::get(), this, newSize, sizeof(T));
        }
    }
    // Adds one element at the end and returns it, without constructing it.  src: modding community (Havok headers)
    HK_FORCE_INLINE T& expandOne()
    {
        if (this->m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        return this->m_data[this->m_size++];
    }
    // Adds an element at the end.  src: modding community (Havok headers)
    HK_FORCE_INLINE void pushBack(const T& t)
    {
        if (this->m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        this->m_data[this->m_size] = t;
        this->m_size++;
    }
    HK_FORCE_INLINE ~hkArray() { clearAndDeallocate(); }
    HK_FORCE_INLINE int getCapacity() const { return this->m_capacityAndFlags & CAPACITY_MASK; }
    // Destroys the elements, last first.  src: modding community (Havok headers)
    HK_FORCE_INLINE void clear()
    {
        destruct(this->m_data, this->m_size);
        this->m_size = 0;
    }
    // Destroys n elements, last first.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void destruct(T* p, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    HK_FORCE_INLINE void clearAndDeallocate()
    {
        clear();
        if ((this->m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, getCapacity() * (int)sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    HK_FORCE_INLINE int getSize() const { return this->m_size; }
    HK_FORCE_INLINE T* begin() { return this->m_data; }
    HK_FORCE_INLINE const T& operator[](int i) const { return this->m_data[i]; }
    HK_FORCE_INLINE T& operator[](int i) { return this->m_data[i]; }
    // Adds an element without growing.  src: modding community (Havok headers)
    HK_FORCE_INLINE void pushBackUnchecked(const T& t)
    {
        constructWithCopy(this->m_data + this->m_size, 1, t, typename hkIsPodType<T>::type());
        this->m_size++;
    }
    // Copies t into n places.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void constructWithCopy(T* p, int n, const T& t, hkTypeIsPod)
    {
        for (int i = 0; i < n; ++i)
            p[i] = t;
    }
    static HK_FORCE_INLINE void constructWithCopy(T* p, int n, const T& t, hkTypeIsClass)
    {
        for (int i = 0; i < n; ++i)
            new (p + i) T(t);
    }

};


// Havok's string pointer (the low bit marks an owned copy).  src: modding community (Buffout 4 PDB)
class hkStringPtr {
public:
    // src: PC_PDB_2019 (bound name)
    ~hkStringPtr();
    // src: PC_PDB_2019 (bound name)
    hkStringPtr();
    // src: PC_PDB_2019 (bound name)
    hkStringPtr& operator=(const char* s);
    const char* m_stringAndFlag;
};

// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    __m128 m_quad;
};

// A counted reference to any Havok object.  src: modding community (Buffout 4 PDB)
class hkRefVariant : public hkRefPtr<hkReferencedObject> {
};

// An enum kept in a smaller integer.  src: modding community (Havok headers)
template <typename ENUM, typename STORAGE>
class hkEnum {
public:
    HK_FORCE_INLINE hkEnum() {}
    HK_FORCE_INLINE hkEnum(ENUM e) : m_storage(static_cast<STORAGE>(e)) {}
    STORAGE m_storage;
};

// Havok's one-byte bool.  src: modding community (Buffout 4 PDB)
class hkBool {
public:
    HK_FORCE_INLINE hkBool() {}
    HK_FORCE_INLINE hkBool(bool b) { m_bool = static_cast<char>(b); }
    HK_FORCE_INLINE hkBool& operator=(bool e) { m_bool = static_cast<char>(e); return *this; }
    HK_FORCE_INLINE operator bool() const { return m_bool != 0; }
    char m_bool;
};
// The vector of HK_REAL_MAX in all four lanes, from Havok's constant table.  src: reasoned
extern const __m128 DAT_143828660;
// An axis-aligned box.  src: modding community (Buffout 4 PDB)
class hkAabb {
public:
    // A box that contains nothing: the lower corner at the largest value, the upper at its negative.  src: modding
    // community (Havok headers)
    HK_FORCE_INLINE void setEmpty()
    {
        m_min.m_quad = DAT_143828660;
        const __m128i mask = _mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0);
        m_max.m_quad = _mm_xor_ps(_mm_castsi128_ps(mask), m_min.m_quad);
    }
    hkVector4f m_min;
    hkVector4f m_max;
};
// The settings of a static mesh tree: key and index types and bit counts.  src: PC_PDB_2019 (type name)
template <typename KEY, typename SHARED, int BITS_A, int BITS_B>
struct hkcdStaticMeshTreeCommonConfig {
};
// A run of primitives that share data in a compressed mesh.  src: PC_PDB_2019 (type name); fields not needed here
struct hknpCompressedMeshShapeTreeDataRun {
    unsigned int m_value;
};
// A static tree of boxes over a domain.  src: PC_PDB_2019 (type name); fields src: modding community (Havok
// headers), types not needed here
namespace hkcdStaticTree {
// The node storage with 5-byte nodes.  src: PC_PDB_2019 (type name)
struct DynamicStorage5;
template <typename STORAGE>
struct Tree {
    HK_FORCE_INLINE Tree() { m_domain.setEmpty(); }
    hkArray<unsigned char> m_nodes;                  // +00
    hkAabb m_domain;                                 // +10
};
}
// The base of the static mesh trees.  src: PC_PDB_2019 (type name); fields src: modding community (Havok headers),
// types not needed here
struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5> {
    HK_FORCE_INLINE hkcdStaticMeshTreeBase() : m_numPrimitiveKeys(0), m_bitsPerKey(0) {}
    int m_numPrimitiveKeys;                          // +30
    int m_bitsPerKey;                                // +34
    unsigned int m_maxKeyValue;                      // +38
    unsigned char pad3c[0x4];
    hkArray<unsigned char> m_sections;               // +40
    hkArray<unsigned char> m_primitives;             // +50
    hkArray<unsigned short> m_sharedVerticesIndex;   // +60
};
// A compressed static tree of mesh sections.  src: PC_PDB_2019 (type name); fields src: modding community (Havok
// headers)
template <typename CONFIG, typename DATA>
class hkcdStaticMeshTree : public hkcdStaticMeshTreeBase {
public:
    // src: PC_PDB_2019 (bound name)
    ~hkcdStaticMeshTree();
    hkArray<unsigned int> m_packedVertices;          // +70
    hkArray<unsigned __int64> m_sharedVertices;      // +80
    hkArray<DATA> m_primitiveDataRuns;               // +90
};
// The mesh tree of a compressed mesh shape.  src: PC_PDB_2019 (type name)
class hknpCompressedMeshShapeTree
    : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun> {
};
// A tree of boxes stored four children to a node, for SIMD queries.  src: modding community (Buffout 4 PDB)
class hkcdSimdTree : public hkBaseObject {
public:
    // A node: four children's boxes and data.  src: PC_PDB_2019 (type name); fields not needed here
    struct Node {
        unsigned char pad00[0x70];
    };
    HK_FORCE_INLINE hkcdSimdTree() { clear(); }
    HK_FORCE_INLINE virtual ~hkcdSimdTree() {}
    // src: PC_PDB_2019 (bound name)
    void clear();
    hkArray<Node, hkContainerHeapAllocator> m_nodes;    // +08
    unsigned char pad18[0x8];
};
// The data of a compressed mesh shape: its mesh tree and a SIMD tree.  src: PC_PDB_2019 0x1415d6d10 (type, fields)
struct hknpCompressedMeshShapeData : public hkReferencedObject {
    // src: PC_PDB_2019 (bound name)
    hknpCompressedMeshShapeData();
    // src: PC_PDB_2019 (bound name)
    virtual ~hknpCompressedMeshShapeData();

    hknpCompressedMeshShapeTree m_meshTree;    // +10
    hkcdSimdTree m_simdTree;                   // +B0
};

// Starts with an empty mesh tree and an empty SIMD tree.  src: PC_PDB_2019 0x1415d6d10
hknpCompressedMeshShapeData::hknpCompressedMeshShapeData()
{
}
}   // namespace f4m_1415d6d10
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x1415d7f70
// hkLocalArray<hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>::DynamicTree *>::~hkLocalArray<hkcdStaticMeshTree<hkcdStaticMesh   hklocalarray.h:54
namespace f4m_1415d7f80 {
extern "C" void* (__stdcall* __imp_TlsGetValue)(unsigned long dwTlsIndex);

// src: PC_PDB_2019 0x1415d7f80
extern unsigned int hkMemoryRouter_s_memoryRouter;

class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkLifoAllocator
{
public:
	static void free(void* p, int numBytes)
	{
		int iSize = (numBytes + 0x7F) & ~0x7F;
		hkLifoAllocator* pAlloc = (hkLifoAllocator*)__imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
		int iSize16 = (iSize + 0xF) & ~0xF;
		if (iSize <= pAlloc->m_iBlockSize
			&& (char*)p + iSize16 == pAlloc->m_pCur
			&& pAlloc->m_pBlockStart != p)
		{
			pAlloc->m_pCur = (char*)p;
			return;
		}
		pAlloc->slowBlockFree(p, iSize16);
	}

	char m_pad0[0x10];
	int m_iBlockSize;
	char m_pad1[4];
	char* m_pCur;
	char m_pad2[8];
	void* m_pBlockStart;

protected:
	void slowBlockFree(void* p, int numBytes);
};

struct Elem_1415d7f80
{
	char m_pad[8];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			A& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
	T* m_pLocal;
	int m_iLocalSize;

	~hkLocalArray()
	{
		if (m_pLocal == this->m_data)
			this->m_size = 0;

		hkLifoAllocator::free(m_pLocal, m_iLocalSize * (int)sizeof(T));
	}
};

template class hkLocalArray<Elem_1415d7f80>;
}   // namespace f4m_1415d7f80

// @f4 0x1415d81e0
// hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>::~hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __i
namespace f4m_1415d81f0 {
typedef int hkInt32;

class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int numBytes);
	virtual void blockFree(void* p, int numBytes);
	virtual void* bufAlloc(int& reqNumBytesInOut);
	virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
	static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

template <class T, class Allocator> class hkArray
{
public:
	enum
	{
		CAPACITY_MASK = 0x3FFFFFFF,
		DONT_DEALLOCATE_FLAG = 0x80000000
	};

	~hkArray()
	{
		m_size = 0;
		if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
			Allocator::get(m_data).bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
		m_data = 0;
		m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
	}

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

class hkcdStaticMeshTreeBase
{
public:
	~hkcdStaticMeshTreeBase();

	char m_base[0x70];
};

template <class IndexType, class VertexType, int A, int B> struct hkcdStaticMeshTreeCommonConfig
{
};

struct hknpCompressedMeshShapeTreeDataRun
{
	unsigned int m_value;
};

template <class Config, class DataRun> class hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
public:
	~hkcdStaticMeshTree();

	hkArray<unsigned int, hkContainerHeapAllocator> m_packedVertices;
	hkArray<unsigned __int64, hkContainerHeapAllocator> m_sharedVertices;
	hkArray<DataRun, hkContainerHeapAllocator> m_primitiveDataRuns;
};

// src: PC_PDB_2019 0x1415d81f0
template <class Config, class DataRun> hkcdStaticMeshTree<Config, DataRun>::~hkcdStaticMeshTree()
{
}

template hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::~hkcdStaticMeshTree();
}   // namespace f4m_1415d81f0

// @f4 0x1415d82d0
// hkcdStaticMeshTreeBase::BuildMapping::~BuildMapping
namespace f4m_1415d82e0 {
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
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    static __forceinline void destruct(T* p, int n) {
        for (int64_t i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    void clearAndDeallocate();
    __forceinline ~hkArray() {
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
class hkcdStaticMeshTreeBase {
public:
    struct BuildMapping {
        ~BuildMapping();
        hkArray<int, hkContainerHeapAllocator> m_triangleMapping;   // 00
        hkArray<int, hkContainerHeapAllocator> m_sectionMapping;    // 10
        hkArray<uint8_t, hkContainerHeapAllocator> m_flags;         // 20
    };
};

// src: PC_PDB_2019 0x1415d82e0
hkcdStaticMeshTreeBase::BuildMapping::~BuildMapping() {
}
}   // namespace f4m_1415d82e0

// @f4 0x1415d8840
// hkcdStaticMeshTreeBase::~hkcdStaticMeshTreeBase
namespace f4m_1415d8850 {
// src: PC_PDB_2019 0x1415d8850

class hkMemoryAllocator {
public:
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    }
};

template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

template <class T>
struct hkObjArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkObjArray() {
        T* data = m_data;
        for (int32_t i = m_size - 1; i >= 0; --i) {
            data[i].~T();
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

struct Elem5 {
    uint8_t b[5];
};

struct Elem96 {
    hkPodArray<uint32_t> m_unk00;
    uint8_t unk10[0x50];
};

class hkcdStaticMeshTreeBase {
public:
    ~hkcdStaticMeshTreeBase();
    hkPodArray<Elem5> m_unk00;            // +0x00
    uint8_t unk10[0x30];                  // +0x10
    hkObjArray<Elem96> m_unk40;           // +0x40
    hkPodArray<uint32_t> m_unk50;         // +0x50
    hkPodArray<uint16_t> m_unk60;         // +0x60
};

hkcdStaticMeshTreeBase::~hkcdStaticMeshTreeBase() {
}
}   // namespace f4m_1415d8850

// @f4 0x1415da2c0
// hkArrayBase<hkPointerMap<int,int,hkContainerHeapAllocator> >::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1415da2d0 {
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
    // src: PC_PDB_2019 0x1415da2d0
    // src: PC_PDB_2019 0x1415def80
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

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

typedef unsigned __int64 hkUlong;

template<typename KEY>
struct hkMapOperations
{
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    ~hkMapBase();

    void clearAndDeallocate(hkMemoryAllocator& alloc);

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
public:
    ~hkMap()
    {
        this->clearAndDeallocate(Allocator::get(this));
    }
};

template<typename K, typename V, typename Allocator>
class hkPointerMap
{
public:
    hkMap<hkUlong, hkUlong, hkMapOperations<hkUlong>, Allocator> m_map;
};

template void hkArrayBase<hkPointerMap<int, int, hkContainerHeapAllocator> >::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace f4m_1415da2d0

// @f4 0x1415db940
// hkArrayBase<hkPointerMap<int,int,hkContainerHeapAllocator> >::_setSize   hkarray.inl:310
namespace f4m_1415db950 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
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

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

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

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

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

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // src: PC_PDB_2019 0x1415db950
    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

typedef unsigned __int64 hkUlong;

template<typename KEY>
struct hkMapOperations
{
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    hkMapBase() : m_elem(0), m_numElems(0), m_hashMod(-1) {}
    ~hkMapBase();

    void clearAndDeallocate(hkMemoryAllocator& alloc);

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
public:
    ~hkMap()
    {
        this->clearAndDeallocate(Allocator::get(this));
    }
};

template<typename K, typename V, typename Allocator>
class hkPointerMap
{
public:
    hkMap<hkUlong, hkUlong, hkMapOperations<hkUlong>, Allocator> m_map;
};

template void hkArrayBase<hkPointerMap<int, int, hkContainerHeapAllocator> >::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_1415db950

// @f4 0x1415dc660
// hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>::CustomGeometryConverter::appendCustomPrimitiveToGeometry   hkcdstaticmeshtree.inl:1236
namespace f4m_1415dc670 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkGeometry;

namespace hkcdStaticTree {
struct Codec3Axis4 { hkUint8 m_xyz[3], m_data; };
struct Codec3Axis5;
template <class Codec> struct DynamicStorage {
    hkArray<Codec> m_nodes;
};
class DynamicStorage5 : public DynamicStorage<Codec3Axis5> {};
class DynamicStorage4 : public DynamicStorage<Codec3Axis4> {};
template <class Storage> struct Tree : Storage {
    hkAabb m_domain;
    void getNodeAabb(int node, hkAabb& aabb) const;
};
} // namespace hkcdStaticTree

struct hkcdStaticMeshTreeBase : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5> {
    struct CodecParameters {
        hkVector4f offset, scale;
    };
    struct Primitive {
        enum Type { INVALID, TRIANGLE, QUAD, CUSTOM };
        unsigned char m_indices[4];
        Type getType() const {
            const int d = m_indices[3], c = m_indices[2], b = m_indices[1];
            if (d == c) {
                if (c == b)
                    return CUSTOM;
                return TRIANGLE;
            }
            if (m_indices[0] == 0xde && b == 0xad && c == 0xde && d == b)
                return INVALID;
            return QUAD;
        }
    };
    struct Section : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4> {
        float m_codecParms[6];
        unsigned m_firstPackedVertex;
        struct SharedVertices {
            unsigned m_data;
        } m_sharedVertices;
        struct Primitives {
            unsigned m_data;
        } m_primitives;
        struct DataRuns {
            unsigned m_data;
        } m_dataRuns;
        unsigned char m_numPackedVertices, m_numSharedIndices;
        unsigned short m_leafIndex;
        unsigned char m_page, m_flags, m_layerData, m_unusedData;
    };
};

template<class Packed, class Shared, int PackedBits, int SharedBits>
struct hkcdStaticMeshTreeCommonConfig {};
struct hknpCompressedMeshShapeTreeDataRunData { hkUint16 m_data; };
struct hknpCompressedMeshShapeTreeDataRun {
    hknpCompressedMeshShapeTreeDataRunData m_value;
    hkUint8 m_index, m_count;
};
template<class Config, class DataRun> struct hkcdStaticMeshTree : hkcdStaticMeshTreeBase {
    struct Decoder {
        CodecParameters m_sharedParms, m_packedParms;
        const hkcdStaticMeshTree *m_mesh;
        const Section *m_section;
        const Primitive *m_primitives;
        const unsigned *m_packedVertices;
        const hkUint64 *m_sharedVertices;
        const unsigned short *m_sharedVerticesIndex;
        const DataRun *m_primitiveDataRuns;
        int m_firstSharedIndex, m_sectionIndex, m_nodeSectionIndex;
    };
    class CustomGeometryConverter {
    public:
        virtual void appendCustomPrimitiveToGeometry(const Decoder&, int, hkGeometry&) const;
        static void appendVerticesAsConvexHull(const hkVector4f*, int, int, hkGeometry&);
    };
};
typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned, hkUint64, 11, 21>,
                           hknpCompressedMeshShapeTreeDataRun> MeshTree;

extern const hkQuadReal DAT_14382ab80;
extern const hkQuadReal DAT_14382ab90;
extern const __m128i DAT_142dbe680;
extern const __m128i DAT_142dbe690;
extern const __m128i DAT_142dbe6a0;
extern const __m128i DAT_142dbe6b0;
extern const __m128i DAT_142dbe6c0;
extern const __m128i DAT_142dbe6d0;
extern const char DAT_142dbe0b0[];

// Packed vertices are stored in 64-bit words. Narrower vertices run in reverse order within each word.
static __forceinline int swap16(int i) { return (i & 0xfffffffc) - (i & 3) + 3; }
static __forceinline int swap32(int i) { return (i & 0xfffffffe) - (i & 1) + 1; }

static __forceinline int findLeaf(const MeshTree::Section* tree, int data)
{
    for (int i = 0; i < tree->m_nodes.getSize(); ++i) {
        const hkcdStaticTree::Codec3Axis4& node = tree->m_nodes[i];
        if (!(node.m_data & 1) && data == (node.m_data >> 1)) {
            return i;
        }
    }
    return -1;
}

static __forceinline void decode16(hkUint16 packed, const hkVector4f& origin, const hkVector4f& scale, hkVector4f& out)
{
    const __m128i xyz = _mm_setr_epi32(packed & 0x1f, (packed >> 5) & 0x1f, packed >> 10, 0);
    out.m_quad = _mm_add_ps(_mm_mul_ps(_mm_cvtepi32_ps(xyz), scale.m_quad), origin.m_quad);
}

static __forceinline void decode32(const hkUint32* packed, const hkVector4f& origin, const hkVector4f& scale, hkVector4f& out)
{
    const __m128i v = _mm_castps_si128(_mm_load_ss(reinterpret_cast<const float*>(packed)));
    const __m128i maskZ = DAT_142dbe6d0, maskY = DAT_142dbe6c0, maskX = DAT_142dbe6b0;
    const __m128i z = _mm_and_si128(_mm_shuffle_epi32(_mm_srli_epi32(v, 22), 0), maskZ);
    const __m128i x = _mm_and_si128(v, maskX);
    const __m128i y = _mm_and_si128(_mm_shuffle_epi32(_mm_srli_epi32(v, 11), 0), maskY);
    const __m128i xyz = _mm_or_si128(_mm_or_si128(z, x), y);
    out.m_quad = _mm_add_ps(_mm_mul_ps(_mm_cvtepi32_ps(xyz), scale.m_quad), origin.m_quad);
}

static __forceinline void decode64(const hkUint64* packed, const hkVector4f& origin, const hkVector4f& scale, hkVector4f& out)
{
    const __m128i v = _mm_castpd_si128(_mm_load_sd(reinterpret_cast<const double*>(packed)));
    const __m128i maskZ = DAT_142dbe6a0, maskY = DAT_142dbe690, maskX = DAT_142dbe680;
    const __m128i z = _mm_and_si128(_mm_shuffle_epi32(_mm_srli_epi32(v, 10), 0x55), maskZ);
    const __m128i x = _mm_and_si128(v, maskX);
    const __m128i y = _mm_and_si128(_mm_srli_epi32(_mm_slli_si128(v, 2), 5), maskY);
    const __m128i xyz = _mm_or_si128(_mm_or_si128(z, x), y);
    out.m_quad = _mm_add_ps(_mm_mul_ps(_mm_cvtepi32_ps(xyz), scale.m_quad), origin.m_quad);
}

static __forceinline const hknpCompressedMeshShapeTreeDataRun* getPrimitiveData(const MeshTree::Decoder& decoder, int primitiveIndex)
{
    const hknpCompressedMeshShapeTreeDataRun* runs = decoder.m_primitiveDataRuns;
    const hknpCompressedMeshShapeTreeDataRun* run = 0;
    int last = int(decoder.m_section->m_dataRuns.m_data & 255) - 1;
    int first = 0;
    int count = last - first + 1;
    while (count > 4) {
        const int middle = (last + first) >> 1;
        const int offset = primitiveIndex - runs[middle].m_index;
        if (offset >= 0) {
            if (offset < runs[middle].m_count) {
                run = &runs[middle];
                return run;
            }
            first = middle + 1;
        } else {
            last = middle;
        }
        count = last - first + 1;
    }
    {
        const hknpCompressedMeshShapeTreeDataRun* current = runs + first;
        for (int i = 0; i < count; ++i, ++current) {
            const int offset = primitiveIndex - current->m_index;
            if (offset >= 0 && offset < current->m_count) {
                run = current;
                break;
            }
        }
    }
    return run;
}

// src: PC_PDB_2019 0x1415dc670
template<>
void MeshTree::CustomGeometryConverter::appendCustomPrimitiveToGeometry(const MeshTree::Decoder& decoder,
                                                                        int primitiveIndex, hkGeometry& geometry) const
{
    hkVector4f origin, maximum;
    {
        hkAabb aabb;
        const MeshTree::Primitive& primitive = decoder.m_primitives[primitiveIndex];
        if (primitive.getType() == MeshTree::Primitive::CUSTOM)
            decoder.m_section->getNodeAabb(decoder.m_primitives[primitiveIndex].m_indices[1], aabb);
        else
            decoder.m_section->getNodeAabb(findLeaf(decoder.m_section, primitiveIndex), aabb);

        origin = aabb.m_min;
        maximum = aabb.m_max;
    }

    // The first word holds the vertex count, radius flags, compression method and shape type.
    const hkLong headerIndex = decoder.m_primitives[primitiveIndex].m_indices[0];
    const hkUint16* headers = decoder.m_sharedVerticesIndex;
    const hkUint16 info = headers[headerIndex];
    const hkUint16 firstPackedVertex = headers[hkUint8(headerIndex) + 1];
    const int numVertices = hkMath::min2(int(info >> 8), 256);
    hkVector4f vertices[256];
    switch ((info >> 4) & 3) {
    case 0: {
        const hkUint64* packed = decoder.m_sharedVertices + firstPackedVertex;
        int i = 0;
        for (; i < numVertices - 1; i += 2) {
            hkVector4f* out = &vertices[i];
            decode64(&packed[i], decoder.m_sharedParms.offset, decoder.m_sharedParms.scale, out[0]);
            decode64(&packed[i + 1], decoder.m_sharedParms.offset, decoder.m_sharedParms.scale, out[1]);
        }
        for (; i < numVertices; ++i) {
            decode64(&packed[i], decoder.m_sharedParms.offset, decoder.m_sharedParms.scale, vertices[i]);
        }
    } break;
    case 1: {
        hkVector4f scale;
        scale.setSub(maximum, origin);
        scale.m_quad = _mm_mul_ps(scale.m_quad, _mm_load_ps(DAT_14382ab80.m128_f32));
        const hkUint32* packed =
            reinterpret_cast<const hkUint32*>(decoder.m_sharedVertices + firstPackedVertex);
        int i = 0;
        for (; i < numVertices - 1; i += 2) {
            hkVector4f* out = &vertices[i];
            decode32(&packed[swap32(i)], origin, scale, out[0]);
            decode32(&packed[swap32(i + 1)], origin, scale, out[1]);
        }
        for (; i < numVertices; ++i) {
            decode32(&packed[swap32(i)], origin, scale, vertices[i]);
        }
    } break;
    case 2: {
        hkVector4f scale;
        scale.setSub(maximum, origin);
        scale.m_quad = _mm_mul_ps(scale.m_quad, _mm_load_ps(DAT_14382ab90.m128_f32));
        const hkUint16* packed =
            reinterpret_cast<const hkUint16*>(decoder.m_sharedVertices + firstPackedVertex);
        int i = 0;
        for (; i < numVertices - 1; i += 2) {
            hkVector4f* out = &vertices[i];
            decode16(packed[swap16(i)], origin, scale, out[0]);
            decode16(packed[swap16(i + 1)], origin, scale, out[1]);
        }
        for (; i < numVertices; ++i) {
            decode16(packed[swap16(i)], origin, scale, vertices[i]);
        }
    } break;
    default: {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << "Compression method #"
             << ((decoder.m_sharedVerticesIndex[decoder.m_primitives[primitiveIndex].m_indices[0]] >> 4) & 3)
             << " not implemented";
        if (hkError::messageError(0x902f09ed, assertBuf, DAT_142dbe0b0, 499)) {
            __debugbreak();
        }
    } break;
    }

    const int material = getPrimitiveData(decoder, primitiveIndex)->m_value.m_data;
    appendVerticesAsConvexHull(vertices, numVertices, material, geometry);
}
}   // namespace f4m_1415dc670

// @f4 0x1415dd830
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::attachBranch   hkcddynamictree.inl:878
namespace f4m_1415dd840 {
// src: Havok hkcdDynamicTree (names, layouts and inlined helpers from the game's PDB records)

namespace hkcdDynamicTree {

template<class T0> struct Tree;
template<class T0> struct CodecRaw;
template<class T0> struct DefaultDynamicStorage;
template<int V0, class T1, class T2> struct DynamicStorage;

// Node with a 64-bit index codec: bounding box, parent index and two child indices.
template<> struct CodecRaw<unsigned __int64>
{
    void getAabb(hkAabb& aabb) const { aabb.m_min = m_aabb.m_min; aabb.m_max = m_aabb.m_max; }
    void setAabb(const hkAabb& aabb) { m_aabb.m_min = aabb.m_min; m_aabb.m_max = aabb.m_max; }
    unsigned __int64 getChild(int i) const { return m_children[i]; }
    void setChild(int i, unsigned __int64 child) { m_children[i] = child; }
    unsigned __int64 getParent() const { return m_parent; }
    void setParent(unsigned __int64 parent) { m_parent = parent; }
    unsigned int isInternal() const { return (unsigned int)getChild(0); }

    hkAabb m_aabb;                     // 0x00
    unsigned __int64 m_parent;         // 0x20
    unsigned __int64 m_children[2];    // 0x28
};

struct CodecRawUlong : public CodecRaw<unsigned __int64>
{
};

struct AnisotropicMetric
{
};

template<> struct DynamicStorage<0, AnisotropicMetric, CodecRawUlong> : public AnisotropicMetric
{
    hkResult reserveNodes(int numAdditionalNodes);

    // Free nodes form a list threaded through the first word of each node.
    __forceinline unsigned __int64 allocateNode()
    {
        if (!m_firstFree) reserveNodes(1);
        unsigned __int64 newNode = m_firstFree;
        m_firstFree = *reinterpret_cast<unsigned __int64*>(&m_nodes[(int)newNode]);
        return newNode;
    }

    __forceinline void releaseNode(unsigned __int64 i)
    {
        *reinterpret_cast<unsigned __int64*>(&m_nodes[(int)i]) = m_firstFree;
        m_firstFree = i;
    }

    hkArray<CodecRawUlong, hkContainerHeapAllocator> m_nodes;   // 0x00
    unsigned __int64 m_firstFree;                               // 0x10
};

template<> struct DefaultDynamicStorage<CodecRawUlong> : public DynamicStorage<0, AnisotropicMetric, CodecRawUlong>
{
};

struct DynamicStoragePtr : public DefaultDynamicStorage<CodecRawUlong>
{
};

template<> struct Tree<DynamicStoragePtr> : public DynamicStoragePtr
{
    void attachBranch(const Tree<DynamicStoragePtr>& branch, unsigned __int64 leaf);

    CodecRawUlong* getNode(unsigned __int64 i) { return m_nodes.begin() + i; }
    const CodecRawUlong* getNode(unsigned __int64 i) const { return m_nodes.begin() + i; }

    int internalIndex(unsigned __int64 parent, unsigned __int64 child) const { return getNode(parent)->getChild(1) == child; }

    __forceinline unsigned __int64 nextRightNode(unsigned __int64 root, unsigned __int64 node) const
    {
        unsigned __int64 parent = getNode(node)->getParent();
        unsigned __int64 rightNode = node;
        while (parent != root && internalIndex(parent, rightNode))
        {
            rightNode = parent;
            parent = getNode(parent)->getParent();
        }
        unsigned __int64 next = parent ? getNode(parent)->getChild(1) : rightNode;
        if (parent == root && next == rightNode) return 0;
        return next;
    }

    __forceinline unsigned __int64 nextLeftNode(unsigned __int64 root, unsigned __int64 node) const
    {
        if (node)
        {
            if (getNode(node)->isInternal()) return getNode(node)->getChild(0);
            return nextRightNode(root, node);
        }
        return 0;
    }

    __forceinline void collectNodes(unsigned __int64 parent, hkArray<unsigned __int64, hkContainerHeapAllocator>& nodes) const
    {
        if (parent)
        {
            nodes.pushBack(parent);
            if (getNode(parent)->isInternal())
            {
                for (unsigned __int64 i = getNode(parent)->getChild(0); i; i = nextLeftNode(parent, i)) nodes.pushBack(i);
            }
        }
    }

    unsigned int m_numLeaves;   // 0x18
    unsigned int m_path;        // 0x1c
    unsigned __int64 m_root;    // 0x20
};

template <typename NODE>
static __forceinline void cloneNode(const NODE* src, NODE* dst)
{
    hkAabb aabb;
    src->getAabb(aabb);
    const unsigned __int64 parent = src->getParent();
    const unsigned __int64 child0 = src->getChild(0);
    const unsigned __int64 child1 = src->getChild(1);
    dst->setAabb(aabb);
    dst->setParent(parent);
    dst->setChild(0, child0);
    dst->setChild(1, child1);
}

// Replaces the leaf with a copy of every node of the branch, remapping parent and child indices into this tree.
void Tree<DynamicStoragePtr>::attachBranch(const Tree<DynamicStoragePtr>& branch, unsigned __int64 leaf)
{
    hkArray<unsigned __int64, hkContainerHeapAllocator> nodes;
    branch.collectNodes(branch.m_root, nodes);
    hkArray<unsigned __int64, hkContainerHeapAllocator> newNodes;
    newNodes.setSize(nodes.getSize());
    hkPointerMap<unsigned __int64, unsigned __int64, hkContainerHeapAllocator> indexMap;
    indexMap.reserve(nodes.getSize() + 1);
    indexMap.insert(0, getNode(leaf)->getParent());
    releaseNode(leaf);
    m_numLeaves += branch.m_numLeaves - 1;
    for (int i = 0; i < newNodes.getSize(); i++)
    {
        newNodes[i] = allocateNode();
        cloneNode(branch.getNode(nodes[i]), getNode(newNodes[i]));
        indexMap.insert(nodes[i], newNodes[i]);
    }
    for (int i = 0; i < newNodes.getSize(); i++)
    {
        CodecRawUlong* nodePtr = getNode(newNodes[i]);
        nodePtr->setParent(indexMap.getValue(indexMap.findKey((int)nodePtr->getParent())));
        if (nodePtr->isInternal())
        {
            nodePtr->setChild(0, indexMap.getValue(indexMap.findKey((int)nodePtr->getChild(0))));
            nodePtr->setChild(1, indexMap.getValue(indexMap.findKey((int)nodePtr->getChild(1))));
        }
    }
}

}
}   // namespace f4m_1415dd840

// @f4 0x1415de040
// hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>::buildSimdTree   hkcdstaticmeshtree.inl:1331
namespace f4m_1415de050 {
extern const __m128i DAT_142dbe6d0;
extern const __m128i DAT_142dbe6c0;
extern const __m128i DAT_142dbe6b0;
extern const __m128i DAT_142dbe6a0;
extern const __m128i DAT_142dbe690;
extern const __m128i DAT_142dbe680;
extern const hkVector4f DAT_14382ab70;

namespace hkcdDynamicTree {
template <class Index> struct CodecRaw {
  hkAabb m_aabb;
  Index m_parent, m_children[2];
  void setChild(int side, Index value) { m_children[side] = value; }
  unsigned isInternal() const { return static_cast<unsigned>(m_children[0]); }
  void setAabb(const hkAabb &aabb) { m_aabb = aabb; }
  Index getChild(int side) const { return m_children[side]; }
  void include(const hkAabb &box) { m_aabb.includeAabb(box); }
  void getAabb(hkAabb &out) const { out = m_aabb; }
};
struct CodecRawUlong : CodecRaw<hkUlong> {};
struct AnisotropicMetric {
  struct MetricData {
    hkVector4f m_center, m_extent;
  };
  template <class Node>
  int metricSelect(const MetricData &, const Node *__restrict, const Node *__restrict) const;
};
template <class Node>
inline int AnisotropicMetric::metricSelect(const MetricData &metricData, const Node *__restrict x,
                                           const Node *__restrict y) const {
  hkVector4f cx, ex, cy, ey;
  hkAabb xAabb;
  x->getAabb(xAabb);
  hkAabb yAabb;
  y->getAabb(yAabb);
  xAabb.getCenter2(cx);
  xAabb.getExtents(ex);
  cx.sub(metricData.m_center);
  ex.add(metricData.m_extent);
  yAabb.getCenter2(cy);
  yAabb.getExtents(ey);
  cy.sub(metricData.m_center);
  ey.add(metricData.m_extent);
  const hkSimdFloat32 xCost = cx.lengthSquared<3>() * ex.horizontalAdd<3>();
  const hkSimdFloat32 yCost = cy.lengthSquared<3>() * ey.horizontalAdd<3>();
  return (xCost > yCost) ? 1 : 0;
}
template <int fixed, class Metric, class Node> struct DynamicStorage : Metric {
  hkArray<Node> m_nodes;
  hkUlong m_firstFree;
  hkResult reserveNodes(int numAdditionalNodes);
  Node *allocateNode(hkUlong &newNode) {
    if (m_firstFree == 0) { reserveNodes(1); }
    newNode = m_firstFree;
    Node *const &node = m_nodes.begin() + newNode;
    const Node &freeNode = m_nodes[static_cast<int>(m_firstFree)];
    m_firstFree = *reinterpret_cast<const hkUlong *>(&freeNode);
    return node;
  }
};
struct DynamicStoragePtr : DynamicStorage<0, AnisotropicMetric, CodecRawUlong> {};
template <class Storage> struct Tree : Storage {
  unsigned m_numLeaves, m_path;
  hkUlong m_root;

  Tree() { clear(); }
  void clear() {
    m_nodes.clearAndDeallocate();
    m_firstFree = 0;
    m_root = 0;
    m_numLeaves = 0;
    m_path = 0;
  }
  CodecRawUlong *getNode(hkUlong index) { return m_nodes.begin() + index; }
  hkUlong getIndex(const CodecRawUlong *n) const { return static_cast<hkUlong>(n - m_nodes.begin()); }

protected:
  // Both insertion paths expand the complete traversal.
  __forceinline void internalInsert(hkUlong leafIndex, hkUlong insertionPoint, const hkAabb &leafAabb) {
    if (insertionPoint) {
      hkUlong branchIndex;
      CodecRawUlong *newParent = allocateNode(branchIndex);
      CodecRawUlong *sibling = getNode(insertionPoint);

      while (sibling->isInternal()) {
        MetricData metric;
        metric.m_center.setAdd(leafAabb.m_max, leafAabb.m_min);
        metric.m_extent.setSub(leafAabb.m_max, leafAabb.m_min);
        CodecRawUlong *children[2] = {getNode(sibling->getChild(0)), getNode(sibling->getChild(1))};
        sibling->include(leafAabb);
        sibling = children[metricSelect(metric, children[0], children[1])];
      }
      hkUlong parent = getIndex(newParent);
      if (sibling->m_parent) {
        hkUlong side = getNode(sibling->m_parent)->m_children[1] == getIndex(sibling);
        getNode(sibling->m_parent)->m_children[side] = parent;
      } else {
        m_root = parent;
      }
      newParent->m_parent = sibling->m_parent;
      newParent->m_children[0] = getIndex(sibling);
      newParent->m_children[1] = leafIndex;
      sibling->m_parent = parent;
      getNode(leafIndex)->m_parent = parent;
      hkAabb mergedAabb = sibling->m_aabb;
      mergedAabb.includeAabb(leafAabb);
      newParent->m_aabb = mergedAabb;
    } else {
      m_root = leafIndex;
      getNode(leafIndex)->m_parent = 0;
    }
  }
  __forceinline void internalInsert(hkUlong leafIndex, hkUlong insertionPoint) {
    const hkAabb leafAabb = getNode(leafIndex)->m_aabb;
    internalInsert(leafIndex, insertionPoint, leafAabb);
  }

public:
  template <class T> __forceinline hkUlong insert(const hkAabb &aabb, T data) {
    hkUlong leaf;
    CodecRawUlong *added = allocateNode(leaf);
    added->setChild(0, 0);
    added->setChild(1, static_cast<hkUlong>(data));
    added->setAabb(aabb);
    internalInsert(leaf, m_root);
    ++m_numLeaves;
    return leaf;
  }
  hkResult rebuildBranchSAH(hkUlong branch, hkBool minimize, int numBins, int bottomUpThreshold);
  void compactIndices();
  hkResult rebuildSAH(hkBool minimize = true, int numBins = 32, int bottomUpThreshold = 16) {
    return rebuildBranchSAH(m_root, minimize, numBins, bottomUpThreshold);
  }
  void rebuild() {
    if (rebuildSAH() == HK_SUCCESS)
      compactIndices();
  }
};
} // namespace hkcdDynamicTree

struct hkcdSimdTree {
  template <class TreeType> void buildFromGenericTree(const TreeType &tree);
};

namespace hkcdStaticTree {
struct Codec3Axis {
  hkUint8 m_xyz[3];
  static void unpack(const hkAabb &parent, const Codec3Axis &child, hkAabb &aabbOut);
};
struct Codec3Axis4 : Codec3Axis {
  hkUint8 m_data;
};
struct Codec3Axis5;
template <class Codec> struct DynamicStorage {
  hkArray<Codec> m_nodes;
};
class DynamicStorage5 : public DynamicStorage<Codec3Axis5> {};
class DynamicStorage4 : public DynamicStorage<Codec3Axis4> {};
template <class Storage> struct Tree : Storage {
  hkAabb m_domain;
  int findLeafByValue(int value) const;
};
} // namespace hkcdStaticTree

typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4> SectionTree;

// getNodeAabb receives the section tree as its first argument and writes the third.
// @f4-second-body 0x1415e6460
void hkcdStaticTree_Tree_getNodeAabb(const SectionTree *tree, int node, hkAabb &aabb) {
  hkAabb bounds = tree->m_domain;
  int current = 0;
  while (current != node) {
    int children[2] = { current + 1, current + (tree->m_nodes[current].m_data & 0xfe) };
    const int side = node >= children[1];
    const int next = children[side];
    hkAabb child;
    hkcdStaticTree::Codec3Axis::unpack(bounds, tree->m_nodes[next], child);
    current = next;
    bounds = child;
  }
  aabb = bounds;
}

struct hkcdStaticMeshTreeBase : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5> {
  struct CodecParameters {
    hkVector4f offset, scale;
    void load(const float *p) {
      offset.load<4, HK_IO_NATIVE_ALIGNED>(p);
      scale.load<3, HK_IO_NATIVE_ALIGNED>(p + 3);
      scale.zeroComponent<3>();
    }
  };
  struct Primitive {
    enum Type { INVALID, TRIANGLE, QUAD, CUSTOM };
    unsigned char m_indices[4];
    Type getType() const {
      const int d = m_indices[3], c = m_indices[2], b = m_indices[1];
      if (d == c) {
        if (c == b)
          return CUSTOM;
        return TRIANGLE;
      }
      // The invalid primitive repeats the first pair of indices.
      if (m_indices[0] == 0xde && b == 0xad && c == 0xde && d == b)
        return INVALID;
      return QUAD;
    }
  };
  struct Section : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4> {
    float m_codecParms[6];
    unsigned m_firstPackedVertex;
    struct SharedVertices {
      unsigned m_data;
    } m_sharedVertices;
    struct Primitives {
      unsigned m_data;
    } m_primitives;
    struct DataRuns {
      unsigned m_data;
    } m_dataRuns;
    unsigned char m_numPackedVertices, m_numSharedIndices;
    unsigned short m_leafIndex;
    unsigned char m_page, m_flags, m_layerData, m_unusedData;
  };
  int m_numPrimitiveKeys, m_bitsPerKey;
  unsigned m_maxKeyValue;
  hkArray<Section> m_sections;
  hkArray<Primitive> m_primitives;
  hkArray<unsigned short> m_sharedVerticesIndex;
};

template <class Packed, class Shared, int PackedBits, int SharedBits> struct hkcdStaticMeshTreeCommonConfig {};
struct hknpCompressedMeshShapeTreeDataRun;

template <class Config, class DataRun> struct hkcdStaticMeshTree : hkcdStaticMeshTreeBase {
  hkArray<unsigned> m_packedVertices;
  hkArray<hkUint64> m_sharedVertices;
  hkArray<DataRun> m_primitiveDataRuns;

  struct ExpandedKey {
    int m_section, m_primitive;
    ExpandedKey(unsigned key) : m_section(key >> 8), m_primitive((key >> 1) & 127) {}
  };
  struct Decoder {
    CodecParameters m_sharedParms, m_packedParms;
    const hkcdStaticMeshTree *m_mesh;
    const Section *m_section;
    const Primitive *m_primitives;
    const unsigned *m_packedVertices;
    const hkUint64 *m_sharedVertices;
    const unsigned short *m_sharedVerticesIndex;
    const DataRun *m_primitiveDataRuns;
    int m_firstSharedIndex, m_sectionIndex, m_nodeSectionIndex;

    Decoder(const hkcdStaticMeshTree &tree) {
      const hkcdStaticMeshTree *mesh = &tree;
      m_packedParms.offset.setZero();
      m_packedParms.scale.setZero();
      m_primitives = 0;
      m_packedVertices = 0;
      m_sharedVertices = 0;
      m_sharedVerticesIndex = 0;
      m_mesh = mesh;
      m_section = 0;
      m_firstSharedIndex = 0;
      m_sectionIndex = -1;
      m_nodeSectionIndex = -1;
      m_sharedParms.offset = mesh->m_domain.m_min;
      m_sharedParms.scale.setSub(mesh->m_domain.m_max, mesh->m_domain.m_min);
      m_sharedParms.scale.mul(DAT_14382ab70);
    }
    __forceinline void setSection(int sectionIndex) {
      if (sectionIndex != m_sectionIndex || m_nodeSectionIndex != sectionIndex) {
        m_section = m_mesh->m_sections.begin() + sectionIndex;
        m_nodeSectionIndex = sectionIndex;
        m_sectionIndex = sectionIndex;
        m_firstSharedIndex = m_section->m_sharedVertices.m_data & 255;
        m_packedVertices = m_mesh->m_packedVertices.begin() + m_section->m_firstPackedVertex;
        m_sharedVertices = m_mesh->m_sharedVertices.begin() + (m_section->m_page << 16);
        m_sharedVerticesIndex =
            m_mesh->m_sharedVerticesIndex.begin() + (hkUlong(m_section->m_sharedVertices.m_data) >> 8);
        m_primitives = m_mesh->m_primitives.begin() + (hkUlong(m_section->m_primitives.m_data) >> 8);
        m_packedParms.load(m_section->m_codecParms);
        m_sharedVerticesIndex -= int(m_section->m_sharedVertices.m_data & 255u);
      }
    }
    const Primitive &getPrimitive(unsigned key) const { return m_primitives[int((key & 255) >> 1)]; }
    __forceinline void decodeVertex(int index, hkVector4f &out) const {
      if (index >= m_firstSharedIndex) {
        const __m128i bits = _mm_castpd_si128(
            _mm_load_sd(reinterpret_cast<const double *>(m_sharedVertices + m_sharedVerticesIndex[index])));
        const __m128i maskZ = DAT_142dbe6a0;
        const __m128i maskY = DAT_142dbe690;
        const __m128i maskX = DAT_142dbe680;
        __m128i z = _mm_and_si128(_mm_shuffle_epi32(_mm_srli_epi32(bits, 10), 0x55), maskZ);
        __m128i x = _mm_and_si128(bits, maskX);
        __m128i y = _mm_and_si128(_mm_srli_epi32(_mm_slli_si128(bits, 2), 5), maskY);
        out.m_quad = _mm_add_ps(
            _mm_mul_ps(_mm_cvtepi32_ps(_mm_or_si128(_mm_or_si128(z, x), y)), m_sharedParms.scale.m_quad),
            m_sharedParms.offset.m_quad);
      } else {
        const __m128i bits = _mm_castps_si128(_mm_load_ss(reinterpret_cast<const float *>(m_packedVertices + index)));
        const __m128i maskZ = DAT_142dbe6d0;
        const __m128i maskY = DAT_142dbe6c0;
        const __m128i maskX = DAT_142dbe6b0;
        __m128i z = _mm_and_si128(_mm_shuffle_epi32(_mm_srli_epi32(bits, 22), 0), maskZ);
        __m128i x = _mm_and_si128(bits, maskX);
        __m128i y = _mm_and_si128(_mm_shuffle_epi32(_mm_srli_epi32(bits, 11), 0), maskY);
        out.m_quad = _mm_add_ps(
            _mm_mul_ps(_mm_cvtepi32_ps(_mm_or_si128(_mm_or_si128(z, x), y)), m_packedParms.scale.m_quad),
            m_packedParms.offset.m_quad);
      }
    }
  };

  unsigned getFirstKey() const {
    if (m_sections.getSize())
      return 0;
    return 0xffffffff;
  }
  unsigned getNextKey(unsigned primitiveKey) const;
  const Primitive *getSectionPrimitives(int sectionIndex) const {
    const Primitive *primitives = 0;
    if (sectionIndex != -1) {
      const Section *const &section = &m_sections[sectionIndex];
      primitives = m_primitives.begin() + (hkUlong(section->m_primitives.m_data) >> 8);
    }
    return primitives;
  }
  void buildSimdTree(hkcdSimdTree &treeOut) const;
};
typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned, hkUint64, 11, 21>,
                           hknpCompressedMeshShapeTreeDataRun>
    MeshTree;

template <>
// src: PC_PDB_2019 0x1415de050
void MeshTree::buildSimdTree(hkcdSimdTree &treeOut) const {
  hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> dynamicTree;
  dynamicTree.reserveNodes(m_primitives.getSize() * 2);
  Decoder decoder(*this);
  for (unsigned key = getFirstKey(); key != 0xffffffff; key = getNextKey(key)) {
    ExpandedKey expKey(key);
    decoder.setSection(expKey.m_section);
    const Primitive &primitive = getSectionPrimitives(expKey.m_section)[expKey.m_primitive];
    const Primitive::Type type = primitive.getType();
    if (type == Primitive::CUSTOM) {
      const Primitive &custom = decoder.getPrimitive(key);
      hkAabb aabb;
      if (custom.getType() == Primitive::CUSTOM)
        hkcdStaticTree_Tree_getNodeAabb(decoder.m_section, decoder.getPrimitive(key).m_indices[1], aabb);
      else
        hkcdStaticTree_Tree_getNodeAabb(decoder.m_section, decoder.m_section->findLeafByValue(expKey.m_primitive), aabb);
      dynamicTree.insert(aabb, key);
    } else if (type != Primitive::INVALID) {
      const Primitive &p = decoder.getPrimitive(key);
      hkVector4f vertices[4];
      decoder.decodeVertex(p.m_indices[0], vertices[0]);
      decoder.decodeVertex(p.m_indices[1], vertices[1]);
      decoder.decodeVertex(p.m_indices[2], vertices[2]);
      decoder.decodeVertex(p.m_indices[3], vertices[3]);
      const int numTriangles = 1 + (p.m_indices[2] != p.m_indices[3]);
      hkAabb aabb;
      aabb.m_min.setMin(vertices[0], vertices[1]);
      aabb.m_max.setMax(vertices[0], vertices[1]);
      aabb.m_min.setMin(aabb.m_min, vertices[2]);
      aabb.m_max.setMax(aabb.m_max, vertices[2]);
      aabb.m_min.setMin(aabb.m_min, vertices[3]);
      aabb.m_max.setMax(aabb.m_max, vertices[3]);
      dynamicTree.insert(aabb, key);
      if (numTriangles == 2)
        key++;
    }
  }
  dynamicTree.rebuild();
  treeOut.buildFromGenericTree(dynamicTree);
}
}   // namespace f4m_1415de050

// @f4 0x1415def70
// hkArrayBase<hkPointerMap<int,int,hkContainerHeapAllocator> >::clear   hkarray.inl:90
namespace f4m_1415def80 {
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

    // Destroys the elements.
    // src: PC_PDB_2019 0x1415def80
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    // src: PC_PDB_2019 0x1415def80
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

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

typedef unsigned __int64 hkUlong;

template<typename KEY>
struct hkMapOperations
{
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    ~hkMapBase();

    void clearAndDeallocate(hkMemoryAllocator& alloc);

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
public:
    ~hkMap()
    {
        this->clearAndDeallocate(Allocator::get(this));
    }
};

template<typename K, typename V, typename Allocator>
class hkPointerMap
{
public:
    hkMap<hkUlong, hkUlong, hkMapOperations<hkUlong>, Allocator> m_map;
};

template void hkArrayBase<hkPointerMap<int, int, hkContainerHeapAllocator> >::clear();
}   // namespace f4m_1415def80

// @f4 0x1415e0040
// hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>::computeConnectivity   hkcdstaticmeshtree.inl:1150
namespace f4m_1415e0050 {
#define HK_DISABLE_MATH_CONSTRUCTORS
namespace hkcdStaticTree {
struct Codec3Axis4 {
  unsigned char data[4];
};
struct Codec3Axis5 {
  unsigned char data[5];
};
template <class Codec> struct DynamicStorage {
  hkArray<Codec> m_nodes;
};
class DynamicStorage5 : public DynamicStorage<Codec3Axis5> {};
class DynamicStorage4 : public DynamicStorage<Codec3Axis4> {};
template <class Storage> struct Tree : Storage {
  hkAabb m_domain;
};
} // namespace hkcdStaticTree

struct hkcdStaticMeshTreeBase
    : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5> {
  struct CodecParameters {
    hkVector4f m_origin, m_scale;
  };
  struct Edge {
    unsigned m_key : 30;
    unsigned m_idx : 2;
    Edge() : m_key(0x3fffffff), m_idx(3) {}
  };
  struct Links {
    Edge m_links[3];
  };
  struct Primitive {
    unsigned char m_indices[4];
    enum Type : unsigned { INVALID, TRIANGLE, QUAD, CUSTOM };
    __forceinline Type getType() const {
      const int d = m_indices[3], c = m_indices[2], b = m_indices[1];
      if (d == c)
        return c == b ? CUSTOM : TRIANGLE;
      if (m_indices[0] == 0xde && b == 0xad && c == 0xde && d == b)
        return INVALID;
      return QUAD;
    }
  };
  struct Section : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4> {
    float m_codecParms[6];
    unsigned m_firstPackedVertex;
    struct SharedVertices {
      unsigned m_data;
    } m_sharedVertices;
    struct Primitives {
      unsigned m_data;
    } m_primitives;
    struct DataRuns {
      unsigned m_data;
    } m_dataRuns;
    unsigned char m_numPackedVertices, m_numSharedIndices;
    unsigned short m_leafIndex;
    unsigned char m_page, m_flags, m_layerData, m_unusedData;
  };
  int m_numPrimitiveKeys, m_bitsPerKey;
  unsigned m_maxKeyValue;
  hkArray<Section> m_sections;
  hkArray<Primitive> m_primitives;
  hkArray<unsigned short> m_sharedVerticesIndex;
};

template <class Packed, class Shared, int PackedBits, int SharedBits>
struct hkcdStaticMeshTreeCommonConfig {};
struct hknpCompressedMeshShapeTreeDataRun {
  unsigned m_data;
};

template <class Config, class DataRun>
struct hkcdStaticMeshTree : hkcdStaticMeshTreeBase {
  hkArray<unsigned> m_packedVertices;
  hkArray<hkUint64> m_sharedVertices;
  hkArray<DataRun> m_primitiveDataRuns;
  void computeConnectivity(hkArray<Links>& connectivity) const;
};
typedef hkcdStaticMeshTree<
    hkcdStaticMeshTreeCommonConfig<unsigned, hkUint64, 11, 21>,
    hknpCompressedMeshShapeTreeDataRun>
    MeshTree;

extern const int hkcdStaticMeshTreeBase_Primitive_g_typeToNumTriangles[4];

namespace {
struct ActiveEdge {
  unsigned m_start, m_end;
  MeshTree::Edge m_edge;
};

struct Decoder {
  MeshTree::CodecParameters m_sharedParms, m_packedParms;
  const MeshTree* m_mesh;
  const MeshTree::Section* m_section;
  const MeshTree::Primitive* m_primitives;
  const unsigned* m_packedVertices;
  const hkUint64* m_sharedVertices;
  const hkUint16* m_sharedVerticesIndex;
  const hknpCompressedMeshShapeTreeDataRun* m_primitiveDataRuns;
  int m_firstSharedIndex, m_sectionIndex, m_nodeSectionIndex;

  __forceinline void initialize(const MeshTree* mesh) {
    m_mesh = mesh;
    m_section = 0;
    m_primitives = 0;
    m_sharedVerticesIndex = 0;
    m_firstSharedIndex = 0;
    m_sectionIndex = -1;
    m_nodeSectionIndex = -1;
  }

  __forceinline void setSection(int index) {
    if (index == m_sectionIndex && m_nodeSectionIndex == index)
      return;
    m_section = &m_mesh->m_sections[index];
    m_nodeSectionIndex = index;
    m_sectionIndex = index;
    m_sharedVerticesIndex = m_mesh->m_sharedVerticesIndex.begin() +
                            (hkUlong(m_section->m_sharedVertices.m_data) >> 8);
    m_firstSharedIndex = m_section->m_sharedVertices.m_data & 255;
    m_primitives = m_mesh->m_primitives.begin() + (hkUlong(m_section->m_primitives.m_data) >> 8);
    m_sharedVerticesIndex -= int(m_section->m_sharedVertices.m_data & 255);
  }

  __forceinline void getPrimitiveVerticesIds(int index, unsigned* ids) const {
    const unsigned sharedBase = unsigned(m_mesh->m_sections.getSize()) << 16;
    const unsigned localBase = unsigned(m_sectionIndex) << 16;
    for (int i = 0; i < 4; ++i) {
      int vertex = m_primitives[index].m_indices[i];
      if (vertex >= m_firstSharedIndex)
        ids[i] = sharedBase + m_sharedVerticesIndex[vertex];
      else
        ids[i] = localBase + vertex;
    }
  }

  __forceinline unsigned getPrimitiveKey(int primitive, int triangle) const {
    return (unsigned(m_sectionIndex) << 8) | (primitive << 1) | triangle;
  }
};
}

// src: PC_PDB_2019 0x1415e0050
template <> void MeshTree::computeConnectivity(hkArray<Links>& connectivity) const {
  hkInplaceArray<hkArray<ActiveEdge>, 64> activeEdges(64);
  Decoder decoder;
  decoder.initialize(this);
  connectivity.setSize(m_maxKeyValue + 1);
  for (int sectionIndex = 0; sectionIndex < m_sections.getSize(); ++sectionIndex) {
    decoder.setSection(sectionIndex);
    const int numPrimitives = decoder.m_section->m_primitives.m_data & 255;
    for (int primitiveIndex = 0; primitiveIndex < numPrimitives; ++primitiveIndex) {
      const Primitive& primitive = decoder.m_primitives[primitiveIndex];
      if (unsigned(primitive.getType() - 1) > 1)
        continue;
      unsigned ids[4];
      decoder.getPrimitiveVerticesIds(primitiveIndex, ids);
      const int numTriangles = hkcdStaticMeshTreeBase_Primitive_g_typeToNumTriangles[primitive.getType()];
      int excludes[2] = {-1, -1};
      if (numTriangles == 2) {
        excludes[0] = 2;
        excludes[1] = 0;
        int keyA = decoder.getPrimitiveKey(primitiveIndex, 0);
        int keyB = decoder.getPrimitiveKey(primitiveIndex, 1);
        connectivity[keyA].m_links[2].m_key = keyB;
        connectivity[keyA].m_links[2].m_idx = 0;
        connectivity[keyB].m_links[0].m_key = keyA;
        connectivity[keyB].m_links[0].m_idx = 2;
      }
      for (int triangleIndex = 0; triangleIndex < numTriangles; ++triangleIndex) {
        unsigned tids[3] = {ids[0], ids[1 + triangleIndex], ids[2 + triangleIndex]};
        for (int edgeIndex = 0; edgeIndex < 3; ++edgeIndex) {
          if (excludes[triangleIndex] == edgeIndex)
            continue;
          ActiveEdge edge;
          edge.m_start = tids[edgeIndex];
          edge.m_end = tids[(edgeIndex + 1) % 3];
          edge.m_edge.m_key = decoder.getPrimitiveKey(primitiveIndex, triangleIndex);
          edge.m_edge.m_idx = edgeIndex;
          const unsigned hash = ((edge.m_start ^ edge.m_end) * 37) & 63;
          hkArray<ActiveEdge>& table = activeEdges[hash];
          int existingIndex = table.getSize() - 1;
          for (; existingIndex >= 0; --existingIndex) {
            if (table[existingIndex].m_start == edge.m_end && table[existingIndex].m_end == edge.m_start)
              break;
          }
          if (existingIndex == -1) {
            table.pushBack(edge);
          } else {
            const ActiveEdge& kA = table[existingIndex];
            Edge& link = connectivity[edge.m_edge.m_key].m_links[edgeIndex];
            Edge& opposite = connectivity[kA.m_edge.m_key].m_links[kA.m_edge.m_idx];
            link.m_key = kA.m_edge.m_key;
            link.m_idx = kA.m_edge.m_idx;
            opposite = edge.m_edge;
            table.removeAt(existingIndex);
          }
        }
      }
    }
  }
}
}   // namespace f4m_1415e0050

// @f4 0x1415e3490
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::detachBranch   hkcddynamictree.inl:833
namespace f4m_1415e34a0 {
namespace hkcdDynamicTree {
template <class Index> struct CodecRaw {
  hkAabb m_aabb;
  Index m_parent, m_children[2];
  const hkAabb &getAabb() const { return m_aabb; }
  Index getParent() const { return m_parent; }
  void setAabb(const hkAabb &bounds) { m_aabb = bounds; }
  void setParent(Index p) { m_parent = p; }
  void setChild(int i, Index v) { m_children[i] = v; }
  Index getChild(int i) const { return m_children[i]; }
  hkBool32 isInternal() const { return static_cast<hkBool32>(m_children[0]); }
};
struct CodecRawUlong : CodecRaw<hkUlong> {};
struct AnisotropicMetric {};
template <int Fixed, class Metric, class Node> struct DynamicStorage : Metric {
  hkArray<Node> m_nodes;
  hkUlong m_firstFree;
  hkResult reserveNodes(int);
  void releaseAll() {
    m_nodes.clearAndDeallocate();
    m_firstFree = 0;
  }
  hkUlong allocateNode() {
    if (!m_firstFree)
      reserveNodes(1);
    hkUlong result = m_firstFree;
    const Node &first = m_nodes[static_cast<int>(m_firstFree)];
    m_firstFree = *reinterpret_cast<const hkUlong *>(&first.m_aabb);
    return result;
  }
  void releaseNode(hkUlong id) {
    *reinterpret_cast<hkUlong *>(&m_nodes[static_cast<int>(id)]) = m_firstFree;
    m_firstFree = id;
  }
};
struct DynamicStoragePtr : DynamicStorage<0, AnisotropicMetric, CodecRawUlong> {
};
template <class Storage> struct Tree : Storage {
  unsigned m_numLeaves, m_path;
  hkUlong m_root;
  const CodecRawUlong *getNode(hkUlong index, bool useCache = true) const {
    return m_nodes.begin() + index;
  }
  CodecRawUlong *getNode(hkUlong index, bool useCache = true) {
    return m_nodes.begin() + index;
  }
  hkUlong next(hkUlong current, hkUlong root) {
    if (!current)
      return 0;
    if (getNode(current)->isInternal())
      return getNode(current)->m_children[0];
    hkUlong previous = current, parent = getNode(current)->m_parent;
    while (parent != root && getNode(parent)->m_children[1] == previous) {
      previous = parent;
      parent = getNode(previous)->m_parent;
    }
    hkUlong sibling = parent ? getNode(parent)->m_children[1] : previous;
    return parent == root && sibling == previous ? 0 : sibling;
  }
  __forceinline void collectNodes(hkUlong node, hkArray<hkUlong> &nodes) {
    if (node) {
      nodes.pushBack(node);
      if (getNode(node)->isInternal()) {
        for (hkUlong current = getNode(node)->m_children[0]; current;
             current = next(current, node))
          nodes.pushBack(current);
      }
    }
  }
  void cloneNode(hkUlong id, const CodecRawUlong &source) {
    hkAabb bounds = source.getAabb();
    CodecRawUlong *dest = getNode(id);
    hkUlong parent = source.getParent();
    hkUlong left = source.getChild(0);
    hkUlong right = source.getChild(1);
    dest->setAabb(bounds);
    dest->setParent(parent);
    dest->setChild(0, left);
    dest->setChild(1, right);
  }
  void clear() {
    Storage::releaseAll();
    m_root = 0;
    m_numLeaves = 0;
    m_path = 0;
  }
  void detachBranch(hkUlong node, hkUlong leafData, Tree &branchOut);
};
template <>
// src: PC_PDB_2019 0x1415e34a0
void Tree<DynamicStoragePtr>::detachBranch(hkUlong node, hkUlong leafData,
                                           Tree &branchOut) {
  branchOut.clear();
  hkArray<hkUlong> nodes;
  collectNodes(node, nodes);
  hkPointerMap<int, int> indexMap;
  indexMap.reserve(nodes.getSize());
  for (int i = 0; i < nodes.getSize(); ++i) {
    hkUlong oldIndex = nodes[i];
    hkUlong newIndex = branchOut.allocateNode();
    CodecRawUlong *nodePtr = getNode(oldIndex);
    int leaf = !nodePtr->isInternal();
    indexMap.insert(static_cast<int>(nodes[i]), static_cast<int>(newIndex));
    branchOut.cloneNode(newIndex, *nodePtr);
    branchOut.m_numLeaves += leaf;
    m_numLeaves -= leaf;
    if (i)
      releaseNode(oldIndex);
    else {
      ++m_numLeaves;
      nodePtr->setChild(1, leafData);
      nodePtr->setChild(0, 0);
      branchOut.m_root = newIndex;
    }
  }
  for (int i = 0; i < nodes.getSize(); ++i) {
    CodecRawUlong &n = *branchOut.getNode(
        indexMap.getValue(indexMap.findKey(static_cast<int>(nodes[i]))));
    n.setParent(indexMap.getWithDefault(static_cast<int>(n.getParent()), 0));
    if (n.isInternal()) {
      n.setChild(0, indexMap.getValue(
                        indexMap.findKey(static_cast<int>(n.getChild(0)))));
      n.setChild(1, indexMap.getValue(
                        indexMap.findKey(static_cast<int>(n.getChild(1)))));
    }
  }
}
} // namespace hkcdDynamicTree
}   // namespace f4m_1415e34a0

// @f4 0x1415e5890
// hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>::Decoder::getCustomPrimitiveVertices   hkcdstaticmeshtree.inl:475
namespace f4m_1415e58a0 {
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HKVOLATILE_SPECIAL_MEMBERS

// Havok 2014.1 compressed mesh shape cast (hknpCompressedMeshShape.cpp): a leaf of the mesh tree is one primitive,
// decoded into the context's target triangle (triangles and quads) or into a convex shape built on the stack
// (custom primitives), then cast against with the collision query dispatcher.

class hkcdVertex : public hkVector4f
{
};

template <typename T>
class hkRelArray
{
	public:

		__forceinline T* begin() const { return reinterpret_cast<T*>(reinterpret_cast<hkUint8*>(const_cast<hkRelArray*>(this)) + m_offset); }
		__forceinline int getSize() const { return m_size; }
		__forceinline void _setSize(int size) { m_size = hkUint16(size); }
		__forceinline void _setOffset(int offset) { m_offset = hkUint16(offset); }

		hkUint16 m_size;
		hkUint16 m_offset;
};

// The vertex codecs' component masks and the inverse quantization scales of the custom primitive vertex formats.
extern const hkIntVector DAT_142dbe680;
extern const hkIntVector DAT_142dbe690;
extern const hkIntVector DAT_142dbe6a0;
extern const hkIntVector DAT_142dbe6b0;
extern const hkIntVector DAT_142dbe6c0;
extern const hkIntVector DAT_142dbe6d0;
extern __declspec(align(16)) const hkFloat32 DAT_14382ab80[4];
extern __declspec(align(16)) const hkFloat32 DAT_14382ab90[4];
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hkcdStaticMeshTreeBase
{
	// A primitive: four vertex indices; a custom primitive keeps the index of its header in m_indices[0].
	struct Primitive
	{
		enum Type
		{
			INVALID,
			TRIANGLE,
			QUAD,
			CUSTOM
		};

		__forceinline Type getType() const
		{
			const int d = m_indices[3];
			const int c = m_indices[2];
			const int b = m_indices[1];
			const int a = m_indices[0];
			if (d == c)
			{
				if (c == b)
				{
					return CUSTOM;
				}
				return TRIANGLE;
			}
			if (a == 0xde && b == 0xad && c == 0xde && d == 0xad)
			{
				return INVALID;
			}
			return QUAD;
		}

		hkUint8 m_indices[4];
	};

	// Dequantization of a vertex: offset + integer coordinates * scale.
	struct VertexDecoder
	{
		hkVector4f m_offset;
		hkVector4f m_scale;
	};

	// Vertex quantized in an integer: X and Y bits from the bottom, Z in the remaining top bits.
	template <typename T, int BITS_X, int BITS_Y>
	struct VertexCODEC
	{
	};
};

template <>
struct hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11>
{
	static __forceinline void decode(const hkUint32& packed, hkVector4fParameter offset, hkVector4fParameter scale, hkVector4f& vertexOut)
	{
		hkIntVector value; value.load<1>(&packed);
		hkIntVector z; z.setShiftRight32<22>(value); z.setBroadcast<0>(z); z.setAnd(z, DAT_142dbe6d0);
		hkIntVector y; y.setShiftRight32<11>(value); y.setBroadcast<0>(y); y.setAnd(y, DAT_142dbe6c0);
		hkIntVector x; x.setAnd(value, DAT_142dbe6b0);
		hkIntVector xyz; xyz.setOr(z, x); xyz.setOr(xyz, y);
		hkVector4f v; xyz.convertS32ToF32(v);
		hkVector4f result; result.setAddMul(offset, v, scale);
		vertexOut = result;
	}

	static __forceinline void decode(const hkUint32& packed, const hkcdStaticMeshTreeBase::VertexDecoder& decoder, hkVector4f& vertexOut)
	{
		decode(packed, decoder.m_offset, decoder.m_scale, vertexOut);
	}
};

template <>
struct hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21>
{
	static __forceinline void decode(const hkUint64& packed, hkVector4fParameter offset, hkVector4fParameter scale, hkVector4f& vertexOut)
	{
		hkIntVector value; value.load<2>(reinterpret_cast<const hkUint32*>(&packed));
		hkIntVector z; z.setShiftRight32<10>(value); z.setBroadcast<1>(z); z.setAnd(z, DAT_142dbe6a0);
		hkIntVector y; y.setShiftRight128<2>(value); y.setShiftRight32<5>(y); y.setAnd(y, DAT_142dbe690);
		hkIntVector x; x.setAnd(value, DAT_142dbe680);
		hkIntVector xyz; xyz.setOr(z, x); xyz.setOr(xyz, y);
		hkVector4f v; xyz.convertS32ToF32(v);
		hkVector4f result; result.setAddMul(offset, v, scale);
		vertexOut = result;
	}

	static __forceinline void decode(const hkUint64& packed, const hkcdStaticMeshTreeBase::VertexDecoder& decoder, hkVector4f& vertexOut)
	{
		decode(packed, decoder.m_offset, decoder.m_scale, vertexOut);
	}
};

typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11> hkcdPackedVertexCodec;
typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21> hkcdSharedVertexCodec;

namespace hkcdStaticTree
{
	struct Codec3Axis4
	{
		__forceinline int getData() const { return m_data >> 1; }

		hkUint8 m_xyz[3];
		hkUint8 m_data;
	};

	class DynamicStorage4
	{
		public:

			hkArray<Codec3Axis4> m_nodes;
			hkAabb m_domain;
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		struct Slot
		{
			hkAabb m_aabb;
			int m_index;
		};

		struct NodeContext : public Slot
		{
			const Codec3Axis4* m_node;
		};

		int findLeafByValue(int value) const;
		void getNodeAabb(int nodeIndex, hkAabb& aabbOut) const;
	};
}

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint16 m_value;
	hkUint8 m_index;
	hkUint8 m_count;
};

struct hkcdStaticMeshSection : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
{
	hkFloat32 m_codecParms[6];
	hkUint32 m_firstPackedVertex;
	hkUint32 m_sharedVertices;
	hkUint32 m_primitives;
	hkUint32 m_dataRuns;
	hkUint8 m_numPackedVertices;
	hkUint8 m_numSharedIndices;
	hkUint16 m_leafIndex;
	hkUint8 m_page;
	hkUint8 m_flags;
	hkUint8 m_layerData;
	hkUint8 m_unusedData;

	__forceinline int getNumDataRuns() const { return m_dataRuns & 0xff; }
};

struct hknpCompressedMeshShapeTree
{
	hkArray<hkcdStaticTree::Codec3Axis4> m_nodes;
	hkAabb m_domain;
	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;
};

struct hknpCollisionQueryType
{
	enum Enum { UNDEFINED, RAY_CAST, SHAPE_CAST, POINT, GET_CLOSEST_POINTS, QUERY_AABB };
};

struct hknpCollisionDispatchType
{
	enum Enum { NONE, CONVEX, COMPOSITE, DISTANCE_FIELD, USER };
};

struct hknpShapeType
{
	enum Enum { CONVEX };
};

struct hknpBodyIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;
struct hknpMaterialIdDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;
typedef hkUint32 hknpShapeKey;

class hknpBody;
class hknpShape;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
class hknpCollisionQueryCollector;

class hknpShapeKeyMask : public hkBaseObject
{
	public:

		virtual void setShapeKeyEnabled(hknpShapeKey key, bool isEnabled) = 0;
		virtual bool commitChanges() = 0;
		virtual bool isShapeKeyEnabled(hknpShapeKey key) const = 0;
};

struct hknpQueryFilterData
{
	__forceinline hknpQueryFilterData() : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0) {}

	hknpMaterialId m_materialId;
	hkPadSpu<hkUint32> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
};

class hknpShapeKeyPath
{
	public:

		__forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

		__forceinline hknpShapeKey getKey() const { return m_key; }

		__forceinline hknpShapeKey makeKey(hknpShapeKey subKey, int subKeySize) const
		{
			return (((subKey + 1) << (sizeof(hknpShapeKey) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
		}

		__forceinline void appendSubKey(hknpShapeKey subKey, int subKeySize)
		{
			m_key = makeKey(subKey, subKeySize);
			m_size += subKeySize;
		}

		hknpShapeKey m_key;
		int m_size;
};

struct hknpShapeQueryInfo
{
	__forceinline hknpShapeQueryInfo() {}
	__forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
	{
		m_body = other.m_body;
		m_rootShape = other.m_rootShape;
		m_parentShape = other.m_parentShape;
		m_shapeKeyPath = other.m_shapeKeyPath;
		m_shapeToWorld = other.m_shapeToWorld;
		m_shapeKeyMask = 0;
		m_shapeIsScaled = other.m_shapeIsScaled;
		m_shapeScaleMode = other.m_shapeScaleMode;
		m_shapeScale = other.m_shapeScale;
		m_shapeScaleOffset = other.m_shapeScaleOffset;
		m_shapeConvexRadius = other.m_shapeConvexRadius;
	}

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

class hknpCollisionFilter : public hkReferencedObject
{
	public:

		struct FilterInput
		{
			hknpQueryFilterData m_filterData;
			hkPadSpu<const hknpBody*> m_body;
			hkPadSpu<const hknpShape*> m_rootShape;
			hkPadSpu<const hknpShape*> m_parentShape;
			hkPadSpu<hknpShapeKey> m_shapeKey;
			hkPadSpu<const hknpShape*> m_shape;
		};

		virtual int filterBodyPairs(void* pairs, int numPairs, void* world) const;
		virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
			const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

class hknpShapeTagCodec : public hkReferencedObject
{
	public:

		virtual void init();
		virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
			const hknpShape* rootShape, const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape,
			hknpQueryFilterData* filterDataInOut) const;
};

struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
	hkPadSpu<const hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpShapeCastQuery : public hknpCollisionQuery
{
	hkPadSpu<const hknpShape*> m_shape;
	hkVector4f m_origin;
	hkVector4f m_direction;
};

class hknpShape : public hkReferencedObject
{
	public:

		enum FlagsEnum
		{
			IS_CONVEX_SHAPE = 1 << 0,
			IS_CONVEX_POLYTOPE_SHAPE = 1 << 1,
			IS_TRIANGLE_OR_QUAD_SHAPE = 1 << 4,
			IS_SPHERE_SHAPE = 1 << 8
		};

		enum ScaleMode
		{
			SCALE_SURFACE,
			SCALE_VERTICES
		};

		__forceinline hknpShape(int flags, hknpCollisionDispatchType::Enum dispatchType, hkReal convexRadius)
		{
			m_properties = 0;
			m_flags = hkUint16(flags);
			m_numShapeKeyBits = 0;
			m_dispatchType = hkUint8(dispatchType);
			m_convexRadius = convexRadius;
			m_userData = 0;
		}

		virtual hknpShapeType::Enum getType() const;

		hkUint16 m_flags;
		hkUint8 m_numShapeKeyBits;
		hkUint8 m_dispatchType;
		hkReal m_convexRadius;
		hkUint64 m_userData;
		const void* m_properties;
};

class hknpConvexShape : public hknpShape
{
	public:

		__forceinline hknpConvexShape(int flags, int numVertices, hkReal radius, int sizeOfBaseClass)
		:	hknpShape(flags, hknpCollisionDispatchType::CONVEX, radius)
		{
			m_vertices._setOffset(sizeOfBaseClass - 0x30);
			m_vertices._setSize(numVertices);
		}

		__forceinline hkcdVertex* getVertices() const { return m_vertices.begin(); }
		__forceinline int getNumberOfVertices() const { return m_vertices.getSize(); }

		hkUint64 m_reserved28;
		hkRelArray<hkcdVertex> m_vertices;
		hkUint32 m_reserved34[3];
};

class hknpSphereShape : public hknpConvexShape
{
	public:

		__forceinline hknpSphereShape(hkVector4fParameter center, hkReal radius)
		:	hknpConvexShape(IS_CONVEX_SHAPE | IS_TRIANGLE_OR_QUAD_SHAPE | IS_SPHERE_SHAPE, 4, radius, sizeof(hknpSphereShape))
		{
			hkcdVertex* vertices = getVertices();
			vertices[0] = static_cast<const hkcdVertex&>(center);
			vertices[1] = static_cast<const hkcdVertex&>(center);
			vertices[2] = static_cast<const hkcdVertex&>(center);
			vertices[3] = static_cast<const hkcdVertex&>(center);
			vertices[0].setInt24W(0);
			vertices[1].setInt24W(0);
			vertices[2].setInt24W(0);
			vertices[3].setInt24W(0);
		}

		virtual hknpShapeType::Enum getType() const;
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
	public:

		struct Face
		{
			hkUint16 m_firstIndex;
			hkUint8 m_numIndices;
			hkUint8 m_minHalfAngle;
		};

		__forceinline hknpConvexPolytopeShape(int flags, int numVertices, int numFaces, int numIndices, hkReal radius, int sizeOfBaseClass)
		:	hknpConvexShape(flags, numVertices, radius, sizeOfBaseClass)
		{
			const int numPlanes = HK_NEXT_MULTIPLE_OF(4, numFaces);
			const int verticesEnd = sizeOfBaseClass + numVertices * int(sizeof(hkcdVertex));
			const int planesEnd = verticesEnd + numPlanes * int(sizeof(hkVector4f));
			const int facesEnd = planesEnd + HK_NEXT_MULTIPLE_OF(4, numFaces) * int(sizeof(Face));
			m_planes._setSize(numPlanes);
			m_planes._setOffset(verticesEnd - 0x40);
			m_faces._setSize(numFaces);
			m_faces._setOffset(planesEnd - 0x44);
			m_indices._setSize(numIndices);
			m_indices._setOffset(facesEnd - 0x48);
		}

		__forceinline hkVector4f* getPlanes() const { return m_planes.begin(); }

		hkRelArray<hkVector4f> m_planes;
		hkRelArray<Face> m_faces;
		hkRelArray<hkUint8> m_indices;
		hkUint32 m_reserved4c;
};

class hknpCapsuleShape : public hknpConvexPolytopeShape
{
	public:

		__forceinline hknpCapsuleShape(hkVector4fParameter a, hkVector4fParameter b, hkReal radius)
		:	hknpConvexPolytopeShape(IS_CONVEX_SHAPE | IS_CONVEX_POLYTOPE_SHAPE | 0x100, 8, 6, 24, radius, sizeof(hknpCapsuleShape))
		{
			init(a, b);
		}

		virtual hknpShapeType::Enum getType() const;

	protected:

		void init(hkVector4fParameter a, hkVector4fParameter b);

	public:

		hkVector4f m_a;
		hkVector4f m_b;
};

namespace hkcdTriangleUtil
{
	__forceinline void calcNonUnitNormal(hkVector4fParameter vA, hkVector4fParameter vB, hkVector4fParameter vC, hkVector4f& normalOut)
	{
		hkVector4f vAB; vAB.setSub(vB, vA);
		hkVector4f vAC; vAC.setSub(vC, vA);
		normalOut.setCross(vAB, vAC);
	}
}

class hknpTriangleShape : public hknpConvexPolytopeShape
{
	public:

		// Sets the four vertices (d == a for a triangle) and the two face planes.
		__forceinline void setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c, hkVector4fParameter d)
		{
			hkcdVertex* vertices = getVertices();
			hkVector4f* planes = getPlanes();
			hkVector4f plane;
			hkcdTriangleUtil::calcNonUnitNormal(a, b, c, plane);
			const hkSimdFloat32 invLength = plane.lengthInverse<3>();
			plane.setPlaneConstant(a);
			plane.mul(invLength);
			vertices[0] = static_cast<const hkcdVertex&>(a);
			vertices[1] = static_cast<const hkcdVertex&>(b);
			vertices[2] = static_cast<const hkcdVertex&>(c);
			vertices[3] = static_cast<const hkcdVertex&>(d);
			vertices[0].setInt24W(0);
			vertices[1].setInt24W(1);
			vertices[2].setInt24W(2);
			vertices[3].setInt24W(3);
			planes[0] = plane;
			planes[1].setNeg<4>(plane);
			planes[2] = plane;
			planes[3] = plane;
		}

		__forceinline void setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
		{
			hkcdVertex* vertices = getVertices();
			hkVector4f* planes = getPlanes();
			hkVector4f plane;
			hkcdTriangleUtil::calcNonUnitNormal(a, b, c, plane);
			const hkSimdFloat32 invLength = plane.lengthInverse<3>();
			plane.setPlaneConstant(a);
			plane.mul(invLength);
			vertices[0] = static_cast<const hkcdVertex&>(a);
			vertices[1] = static_cast<const hkcdVertex&>(b);
			vertices[2] = static_cast<const hkcdVertex&>(c);
			vertices[3] = static_cast<const hkcdVertex&>(a);
			vertices[0].setInt24W(0);
			vertices[1].setInt24W(1);
			vertices[2].setInt24W(2);
			vertices[3].setInt24W(0);
			planes[0] = plane;
			planes[1].setNeg<4>(plane);
			planes[2] = plane;
			planes[3] = plane;
		}
};

class hknpCollisionQueryDispatcherBase
{
	public:

		void castShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
			const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
			const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
			const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
			hknpCollisionQueryCollector* startPointCollector) const;
};

namespace hknpShapeUtil
{
	void calcScalingParameters(hknpShapeType::Enum shapeType, const hkcdVertex* __restrict vertices, int numVertices,
		hknpShape::ScaleMode scaleMode, hkVector4f* __restrict scaleInOut, float* __restrict radiusInOut,
		hkVector4f* __restrict offsetOut);
}

class hkBitFieldStandIn
{
	public:

		__forceinline int getSize() const { return m_numBits; }
		__forceinline int get(int index) const { return (m_words[index >> 5] >> (index & 0x1f)) & 1; }

		hkArray<hkUint32> m_words;
		int m_numBits;
};

class hknpCompressedMeshShape : public hknpShape
{
	public:

		hkUint8 m_compositeData[0x40];
		hkBitFieldStandIn m_quadIsFlat;
};



struct SharedCodec
{
	static __forceinline int getSwappedIndex(int i) { return i; }
	static __forceinline void decode(const hkUint64& packed, const hkcdStaticMeshTreeBase::VertexDecoder& params, hkVector4f& out) { hkcdSharedVertexCodec::decode(packed, params, out); }
};
struct Codec32
{
	static __forceinline int getSwappedIndex(hkUint32 i) { return int((i & ~hkUint32(1)) - (i & 1) + 1); }
	static __forceinline void decode(const hkUint32& packed, const hkcdStaticMeshTreeBase::VertexDecoder& params, hkVector4f& out) { hkcdPackedVertexCodec::decode(packed, params.m_offset, params.m_scale, out); }
};
struct Codec16
{
	static __forceinline int getSwappedIndex(hkUint32 i) { return int((i & ~hkUint32(3)) - (i & 3) + 3); }
	static __forceinline void decode(hkUint32 packed, const hkcdStaticMeshTreeBase::VertexDecoder& params, hkVector4f& out)
	{
		hkIntVector xyz; xyz.set(packed & 0x1f, (packed >> 5) & 0x1f, packed >> 10, 0);
		hkVector4f v; xyz.convertS32ToF32(v);
		out.setAddMul(params.m_offset, v, params.m_scale);
	}
};

template <typename TYPE, typename SHARED, int BITS_PACKED, int BITS_SHARED>
struct hkcdStaticMeshTreeCommonConfig
{
};

template <typename CONFIG, typename DATARUN>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
	struct Decoder
	{
		__forceinline const hkUint16* getCustomPrimitive(int primitiveIndex) const
		{
			return &m_sharedVerticesIndex[m_primitives[primitiveIndex].m_indices[0]];
		}

		// Index of the i-th N-bit word of a stream of big-endian 64-bit words.
		template <int N>
		static __forceinline int getSwappedIndex(hkUint32 i) { return int((i & ~hkUint32(N - 1)) - (i & (N - 1)) + (N - 1)); }

		static __forceinline void decodeVertex16(hkUint32 packed, hkVector4fParameter offset, hkVector4fParameter scale, hkVector4f& vertexOut)
		{
			hkIntVector xyz; xyz.set(packed & 0x1f, (packed >> 5) & 0x1f, packed >> 10, 0);
			hkVector4f v; xyz.convertS32ToF32(v);
			vertexOut.setAddMul(offset, v, scale);
		}

		template <typename CODEC, typename T>
		__forceinline void decompressCustomPrimitiveVertices(const hkcdStaticMeshTreeBase::VertexDecoder& params, int numVertices, const T* data, hkVector4f* __restrict verticesOut) const
		{
			int i = 0;
			for (; i < numVertices - 1; i += 2)
			{
				CODEC::decode(data[CODEC::getSwappedIndex(i)], params, verticesOut[i]);
				CODEC::decode(data[CODEC::getSwappedIndex(i + 1)], params, verticesOut[i + 1]);
			}
			for (; i < numVertices; ++i)
			{
				CODEC::decode(data[CODEC::getSwappedIndex(i)], params, verticesOut[i]);
			}
		}

		// src: PC_PDB_2019 0x1415e58a0
		int getCustomPrimitiveVertices(int primitiveIndex, const hkAabb& aabb, hkVector4f* __restrict verticesOut, int maxVertices) const
		{
			const int customIndex = m_primitives[primitiveIndex].m_indices[0];
			const hkUint16 info = m_sharedVerticesIndex[customIndex];
			const int numVertices = hkMath::min2(int(info >> 8), maxVertices);
			const hkUint16 dataOffset = m_sharedVerticesIndex[customIndex + 1];
			switch ((info >> 4) & 3)
			{
				case 0:
				{
					const hkUint64* data = &m_sharedVertices[dataOffset];
					decompressCustomPrimitiveVertices<SharedCodec>(m_sharedDecoder, numVertices, data, verticesOut);
				}
				break;

				case 1:
				{
					hkcdStaticMeshTreeBase::VertexDecoder params;
					params.m_offset = aabb.m_min;
					params.m_scale.setSub(aabb.m_max, aabb.m_min);
					hkVector4f invBitScales; invBitScales.load<4>(DAT_14382ab80);
					params.m_scale.mul(invBitScales);
					const hkUint32* data = reinterpret_cast<const hkUint32*>(&m_sharedVertices[dataOffset]);
					decompressCustomPrimitiveVertices<Codec32>(params, numVertices, data, verticesOut);
				}
				break;

				case 2:
				{
					hkcdStaticMeshTreeBase::VertexDecoder params;
					params.m_offset = aabb.m_min;
					params.m_scale.setSub(aabb.m_max, aabb.m_min);
					hkVector4f invBitScales; invBitScales.load<4>(DAT_14382ab90);
					params.m_scale.mul(invBitScales);
					const hkUint16* data = reinterpret_cast<const hkUint16*>(&m_sharedVertices[dataOffset]);
					decompressCustomPrimitiveVertices<Codec16>(params, numVertices, data, verticesOut);
				}
				break;

				default:
				{
					if(1) { char assertBuf[512]; hkErrStream ostr(assertBuf,sizeof(assertBuf)); ostr << "Compression method #" << ((getCustomPrimitive(primitiveIndex)[0] >> 4) & 3) << " not implemented"; if ( hkError::messageError(0x902f09ed, assertBuf, "P:\\P4\\Other\\DevRel\\Clients\\Bethesda\\Institute\\2014_1_0\\Source\\Geometry/Internal/DataStructures/StaticMeshTree/hkcdStaticMeshTree.inl", 499) ) { __debugbreak();; } } else;
				}
				break;
			}
			return numVertices;
		}

		hkcdStaticMeshTreeBase::VertexDecoder m_sharedDecoder;
		hkcdStaticMeshTreeBase::VertexDecoder m_decoder;
		const hknpCompressedMeshShapeTree* m_mesh;
		const hkcdStaticMeshSection* m_section;
		const hkcdStaticMeshTreeBase::Primitive* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const DATARUN* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
	};
};

template struct hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<hkUint32, hkUint64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>;
}   // namespace f4m_1415e58a0

// @f4 0x141600f80
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::rebuildGlobalSAH   hkcddynamictree.inl:711
namespace f4m_141600f90 {
extern const char DAT_142dbe6e0[];
extern const char DAT_142cfcc10[];
extern const char DAT_142dbe6f0[];
namespace hkcdDynamicTree {
struct CodecRawUlong {
  hkAabb m_aabb;
  hkUlong m_parent, m_children[2];
};
struct DynamicStoragePtr {
  hkArray<CodecRawUlong> m_nodes;
  hkUlong m_firstFree;
  DynamicStoragePtr() : m_firstFree(0) {}
};
template <class Storage> struct Tree : Storage {
  unsigned m_numLeaves, m_path;
  hkUlong m_root;
  Tree() {
    m_nodes.clearAndDeallocate();
    m_firstFree = 0;
    m_root = 0;
    m_path = 0;
    m_numLeaves = 0;
  }
  template <class Other> void copyTo(Other &output) const;
  hkSimdFloat32 computeCost() const;
  hkResult rebuildBranchSAH(hkUlong branch, hkBool minimize, int numBins,
                            int bottomUpThreshold);
  void rebuildGlobalSAH(int minBins, int maxBins, int step);
};

// src: PC_PDB_2019 0x141600f90
template <>
void Tree<DynamicStoragePtr>::rebuildGlobalSAH(int minBins, int maxBins,
                                               int step) {
  Tree current;
  copyTo(current);
  hkSimdFloat32 initial;
  {
    const hkSimdFloat32 measured = current.computeCost();
    initial = measured;
  }
  if (minBins <= maxBins) {
    hkSimdFloat32 cost;
    cost = initial;
    for (int i = minBins; i <= maxBins; i += step) {
      rebuildBranchSAH(m_root, true, i, 16);
      hkSimdFloat32 newCost;
      {
        const hkSimdFloat32 &measured = computeCost();
        newCost.m_real = measured.m_real;
      }
      if (newCost < cost) {
        {
          char reportBuf[512];
          hkErrStream ostr(reportBuf, sizeof(reportBuf));
          ostr << DAT_142dbe6e0 << i << DAT_142cfcc10 << newCost.getReal();
          hkError::messageReport(-1, reportBuf, DAT_142dbe6f0, 720);
        }
        copyTo(current);
        cost = newCost;
      }
    }
  }
  current.copyTo(*this);
}
} // namespace hkcdDynamicTree
}   // namespace f4m_141600f90
