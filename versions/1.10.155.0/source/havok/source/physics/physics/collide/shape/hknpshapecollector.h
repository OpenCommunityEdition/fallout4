#pragma once
#include "havok/common/base/container/array/hkfixedinplacearray.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/physics/physics/collide/shape/convex/triangle/hknptriangleshape.h"
#include "havok/source/physics/physics/hknptypes.h"

class hknpShape;
class hknpTriangleShape;
struct hknpShapeTagPathEntry;

struct hknpShapeCollector {
    enum Flags {
        TRANSFORM_IS_IDENTITY = 1,
        TRANSFORM_MODIFIED,
        ROTATION_IS_IDENTITY = 4,
        COLLECTOR_HAS_BEEN_RESET = 8,
        COLLECTOR_STORES_TRIANGLES = 16,
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpShapeCollector(hknpTriangleShape * triangleShapePrototype);
    void reset(const hkTransformf & transform, int numTriangles);
    void checkForReset();
    void prepareShape(int index);
    hkTransformf m_transformOut;  // 0x0
    hkVector4f m_scaleOut;  // 0x40
    unsigned int m_flags;  // 0x50
    const hknpShape * m_shapeOut;  // 0x58
    unsigned short m_shapeTagOut;  // 0x60
    hknpTriangleShape * m_triangleShapePrototype;  // 0x68
    const hknpShape * m_parentShape;  // 0x70
    hknpShapeKeyPath m_parentShapeKeyPath;  // 0x78
    hkFixedInplaceArray<hknpShapeTagPathEntry, 8> m_shapeTagPath;  // 0x80
    hkVector4f m_vertices[40];  // 0x190
    unsigned short m_shapeTags[10];  // 0x410
    unsigned short m_trianglesFlags[10];  // 0x424
    float m_convexRadius;  // 0x438
    unsigned char m_shapeBuffer[2048];  // 0x440
    int m_debugNumShapesStored;  // 0xc40
};

struct hknpShapeCollectorWithInplaceTriangle : public hknpShapeCollector {
    hknpShapeCollectorWithInplaceTriangle();
    ~hknpShapeCollectorWithInplaceTriangle();
    hknpInplaceTriangleShape m_inplaceTriangleShape;  // 0xc50
};
