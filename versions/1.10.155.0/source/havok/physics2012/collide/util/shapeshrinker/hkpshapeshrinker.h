#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkBool;
class hkpBoxShape;
class hkpConvexVerticesShape;
class hkpCylinderShape;
class hkpShape;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class hkpShapeShrinker {
public:
    struct ShapePair {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ShapePair);
        hkpShape *originalShape;
        hkpShape *newShape;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpShapeShrinker);
    static hkpShape *shrinkByConvexRadius(hkpShape *, hkArray<ShapePair, hkContainerHeapAllocator> *, hkBool);
    static hkpBoxShape *shrinkBoxShape(hkpBoxShape *, float, float);
    static hkpCylinderShape *shrinkCylinderShape(hkpCylinderShape *, float, float);
    static hkpConvexVerticesShape *shrinkConvexVerticesShape(hkpConvexVerticesShape *, float, float, float, const char *, hkBool);
};
