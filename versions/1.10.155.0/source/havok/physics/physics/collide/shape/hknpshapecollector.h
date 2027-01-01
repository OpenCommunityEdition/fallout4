#pragma once
#include "havok/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/common/base/container/array/hkfixedinplacearray.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/collide/shape/convex/triangle/hknptriangleshape.h"
#include "havok/physics/physics/hknptypes.h"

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
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpShapeCollector);
    hknpShapeCollector(hknpTriangleShape *triangleShapePrototype);
    void reset(const hkTransformf &transform, int numTriangles);
    void checkForReset() {}
    void prepareShape(int index);
    hkTransformf m_transformOut;
    hkVector4f m_scaleOut;
    unsigned int m_flags;
    const hknpShape *m_shapeOut;
    unsigned short m_shapeTagOut;
    hknpTriangleShape *m_triangleShapePrototype;
    const hknpShape *m_parentShape;
    hknpShapeKeyPath m_parentShapeKeyPath;
    hkFixedInplaceArray<hknpShapeTagPathEntry, 8> m_shapeTagPath;
    hkVector4f m_vertices[40];
    unsigned short m_shapeTags[10];
    unsigned short m_trianglesFlags[10];
    float m_convexRadius;
    __declspec(align(16)) unsigned char m_shapeBuffer[2048];
    int m_debugNumShapesStored;
};

struct hknpShapeCollectorWithInplaceTriangle : public hknpShapeCollector {
    hknpShapeCollectorWithInplaceTriangle();
    ~hknpShapeCollectorWithInplaceTriangle() {}
    hknpInplaceTriangleShape m_inplaceTriangleShape;
};

#include "havok/physics/physics/collide/shape/hknpshapecollector.inl"
