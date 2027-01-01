#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/object/hksingleton.h"
#include "havok/physics/physics/collide/shape/convex/triangle/hknptriangleshape.h"

class hkVector4f;
class hknpGlobals;
class hknpTriangleShape;
struct hkContainerHeapAllocator;

class hknpGlobals : public hkReferencedObject, public hkSingleton<hknpGlobals> {
public:
    static const hknpTriangleShape *getReferenceTriangleShape();
    static const hkArray<hkVector4f, hkContainerHeapAllocator> &getConvexShapeDisplayExpansionNormals();
    HK_DECLARE_CLASS_ALLOCATOR(hknpGlobals);
    hknpGlobals();
protected:
    hknpInplaceTriangleShape m_referenceTriangleShape;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_convexShapeDisplayExpansionNormals;
};
