#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"

// @f4 0x1401a2bc0
// hknpSphereShape::createInPlace   hknpsphereshape.inl:36
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1401a2bd0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdVertex : public hkVector4f
{
};

template <typename T>
struct hkRelArray
{
    __forceinline T* begin() const { return (T*)(hkUlong(this) + m_offset); }
    __forceinline int getSize() const { return m_size; }

    hkUint16 m_size;
    hkUint16 m_offset;
};

struct hknpShapeType
{
    enum Enum
    {
        CONVEX,
        CONVEX_POLYTOPE,
        SPHERE,
        CAPSULE,
        TRIANGLE
    };
};

class hknpShape : public hkReferencedObject
{
public:
    __forceinline hknpShape(hkUint16 flags, hkUint8 dispatchType)
        : m_flagsAndBits(hkUint32(flags) | hkUint32(dispatchType) << 24)
    {
        m_properties = 0;
        m_userData = 0;
    }

    virtual hknpShapeType::Enum getType() const = 0;

    union
    {
        hkUint32 m_flagsAndBits;
        struct
        {
            hkUint16 m_flags;
            hkUint8 m_numShapeKeyBits;
            hkUint8 m_dispatchType;
        };
    };
    hkReal m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    void* m_mutationSignals;
};

class hknpConvexShape : public hknpShape
{
public:
    __forceinline hknpConvexShape(hkUint16 flags, int numVertices, hkReal radius, int sizeOfBaseClass)
        : hknpShape(flags, 1)
    {
        m_convexRadius = radius;
        m_vertices.m_offset = hkUint16(sizeOfBaseClass - offsetof(hknpConvexShape, m_vertices));
        m_vertices.m_size = hkUint16(numVertices);
    }

    virtual hknpShapeType::Enum getType() const;

    __forceinline hkcdVertex* getVertices() const { return m_vertices.begin(); }

    hkRelArray<hkcdVertex> m_vertices;
    hkUint32 m_reserved[3];
};

class hknpSphereShape : public hknpConvexShape
{
public:
    __forceinline hknpSphereShape(hkVector4fParameter center, hkReal radius)
        : hknpConvexShape(1, 4, radius, sizeof(hknpSphereShape))
    {
        init(center);
    }

    virtual hknpShapeType::Enum getType() const;

    static hknpSphereShape* createInPlace(hkVector4f const& center, float radius, unsigned char* buffer, int bufferSize);

protected:
    __forceinline void init(hkVector4fParameter center)
    {
        m_flags = 0x111;
        hkcdVertex* vertices = getVertices();
        vertices[0] = (const hkcdVertex&)center;
        vertices[1] = (const hkcdVertex&)center;
        vertices[2] = (const hkcdVertex&)center;
        vertices[3] = (const hkcdVertex&)center;
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(0);
        vertices[2].setInt24W(0);
        vertices[3].setInt24W(0);
    }
};

// src: PC_PDB_2019 0x1401a2bd0
hknpSphereShape* hknpSphereShape::createInPlace(hkVector4f const& center, float radius, unsigned char* buffer, int bufferSize)
{
    hknpSphereShape* shape = new (buffer) hknpSphereShape(center, radius);
    shape->setMemorySizeAndFlags(0);
    return shape;
}
}   // namespace f4m_1401a2bd0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

