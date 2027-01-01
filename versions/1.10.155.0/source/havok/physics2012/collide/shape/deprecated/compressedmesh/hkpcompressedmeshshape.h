#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/collide/shape/compound/collection/hkpshapecollection.h"
#include "havok/physics2012/collide/shape/hkpshape.h"
#include "havok/physics2012/collide/util/welding/hkpweldingutility.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkQsTransformf;
class hkSimdFloat32;
class hkTransformf;
class hkpMeshMaterial;
class hkpNamedMeshMaterial;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkpShapeBufferStorage;

class hkpCompressedMeshShape : public hkpShapeCollection {
public:
    enum MaterialType {
        MATERIAL_NONE,
        MATERIAL_SINGLE_VALUE_PER_CHUNK,
        MATERIAL_ONE_BYTE_PER_TRIANGLE,
        MATERIAL_TWO_BYTES_PER_TRIANGLE,
        MATERIAL_FOUR_BYTES_PER_TRIANGLE,
    };
    class Chunk {
    public:
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Chunk);
        static const hkClass &staticClass();
        Chunk(hkFinishLoadedObjectFlag);
        Chunk(const Chunk &);
        Chunk();
        void getTriangle(int, int, int, float, hkVector4f &, hkVector4f &, hkVector4f &) const;
        void getTriangle(int, float, hkVector4f &, hkVector4f &, hkVector4f &) const;
        int getNextIndex(int, int &) const;
        int getNumTriangles() const;
        void getVertices(float, const hkQsTransformf &, hkArray<hkVector4f, hkContainerHeapAllocator> &) const;
        void decompressVertex(short, const hkSimdFloat32 &, hkVector4f &);
        static const hkInternalClassMember Members[];
        hkVector4f m_offset;
        hkArray<unsigned short, hkContainerHeapAllocator> m_vertices;
        hkArray<unsigned short, hkContainerHeapAllocator> m_indices;
        hkArray<unsigned short, hkContainerHeapAllocator> m_stripLengths;
        hkArray<unsigned short, hkContainerHeapAllocator> m_weldingInfo;
        unsigned int m_materialInfo;
        unsigned short m_reference;
        unsigned short m_transformIndex;
    };
    struct BigTriangle {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(BigTriangle);
        static const hkClass &staticClass();
        BigTriangle();
        static const hkInternalClassMember Members[];
        unsigned short m_a;
        unsigned short m_b;
        unsigned short m_c;
        unsigned int m_material;
        unsigned short m_weldingInfo;
        unsigned short m_transformIndex;
    };
    struct ConvexPiece {
        static const hkClass &staticClass();
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ConvexPiece);
        ConvexPiece(hkFinishLoadedObjectFlag);
        ConvexPiece(const ConvexPiece &);
        ConvexPiece();
        void getVertices(float, const hkQsTransformf &, hkArray<hkVector4f, hkContainerHeapAllocator> &) const;
        static const hkInternalClassMember Members[];
        hkVector4f m_offset;
        hkArray<unsigned short, hkContainerHeapAllocator> m_vertices;
        unsigned short m_reference;
        unsigned short m_transformIndex;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkpCompressedMeshShape);
    static const hkClass &staticClass();
    hkpCompressedMeshShape(hkFinishLoadedObjectFlag);
    hkpCompressedMeshShape(int, float);
    virtual unsigned int getFirstKey() const;
    virtual unsigned int getNextKey(unsigned int) const;
    unsigned int checkShapeKey(unsigned int) const;
    virtual const hkpShape *getChildShape(unsigned int, hkpShapeBufferStorage &) const;
    virtual unsigned int getCollisionFilterInfo(unsigned int) const;
    float getRadius() const;
    void setRadius(float);
    const hkVector4f &getScaling() const;
    void setScaling(const hkVector4f &);
    virtual void setWeldingInfo(unsigned int, short);
    virtual void initWeldingInfo(hkpWeldingUtility::WeldingType);
    int getMaterialIndex(unsigned int) const;
    const hkpMeshMaterial *getMaterial(unsigned int) const;
    void setShapeKeyBitsPerIndex(int);
    virtual void getAabb(const hkTransformf &, float, hkAabb &) const;
    virtual int calcSizeForSpu(const hkpShape::CalcSizeForSpuInput &, int) const;
    void getChunkAabb(const Chunk &, hkAabb &);
    void getConvexPieceAabb(const ConvexPiece &, hkAabb &);
    int isValidShapeKey(unsigned int);
    void getBigTriangle(int, hkVector4f &, hkVector4f &, hkVector4f &, unsigned short *) const;
    static const hkInternalClassMember Members[];
    static const int MAX_CONVEX_VERTICES;
    static const int MAX_CONVEX_FACES;
    static hkVector4f m_spuPlanes[64];
    int m_bitsPerIndex;
    int m_bitsPerWIndex;
    int m_wIndexMask;
    int m_indexMask;
    float m_radius;
    hkEnum<hkpWeldingUtility::WeldingType, unsigned char> m_weldingType;
    hkEnum<MaterialType, unsigned char> m_materialType;
    hkArray<unsigned int, hkContainerHeapAllocator> m_materials;
    hkArray<unsigned short, hkContainerHeapAllocator> m_materials16;
    hkArray<unsigned char, hkContainerHeapAllocator> m_materials8;
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_transforms;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_bigVertices;
    hkArray<BigTriangle, hkContainerHeapAllocator> m_bigTriangles;
    hkArray<Chunk, hkContainerHeapAllocator> m_chunks;
    hkArray<ConvexPiece, hkContainerHeapAllocator> m_convexPieces;
    float m_error;
    hkAabb m_bounds;
    unsigned int m_defaultCollisionFilterInfo;
    hkpMeshMaterial *m_meshMaterials;
    unsigned short m_materialStriding;
    unsigned short m_numMaterials;
    hkArray<hkpNamedMeshMaterial, hkContainerHeapAllocator> m_namedMaterials;
    hkVector4f m_scaling;
};
