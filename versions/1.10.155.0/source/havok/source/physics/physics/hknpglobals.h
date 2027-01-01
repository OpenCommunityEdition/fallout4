#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/object/hksingleton.h"
#include "havok/source/physics/physics/collide/shape/convex/triangle/hknptriangleshape.h"

class hkVector4f;
class hknpGlobals;
class hknpTriangleShape;
struct hkContainerHeapAllocator;

class hknpGlobals : public hkReferencedObject, public hkSingleton<hknpGlobals> {
public:
    static const hknpTriangleShape * getReferenceTriangleShape();
    static const hkArray<hkVector4f, hkContainerHeapAllocator> & getConvexShapeDisplayExpansionNormals();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpGlobals();
protected:
    hknpInplaceTriangleShape m_referenceTriangleShape;  // 0x10
    hkArray<hkVector4f, hkContainerHeapAllocator> m_convexShapeDisplayExpansionNormals;  // 0x100
};
