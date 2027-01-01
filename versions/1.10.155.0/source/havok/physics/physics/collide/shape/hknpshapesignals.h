#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hksignalslots.hxx"

class hkClass;
struct hkInternalClassMember;
template <class T, class U> class hkFlags;

class hknpShapeSignals {
public:
    enum MutationFlagsEnum {
        MUTATION_AABB_CHANGED = 1,
        MUTATION_UPDATE_COLLISION_CACHES,
        MUTATION_REBUILD_COLLISION_CACHES = 4,
    };
    struct ShapeMutatedSignal : public hkSignal1<unsigned char> {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ShapeMutatedSignal);
        ShapeMutatedSignal(const ShapeMutatedSignal &);
        ShapeMutatedSignal() : hkSignal1<unsigned char>("ShapeMutatedSignal") {}
    };
    struct ShapeDestroyedSignal : public hkSignal0 {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ShapeDestroyedSignal);
        ShapeDestroyedSignal(const ShapeDestroyedSignal &);
        ShapeDestroyedSignal() : hkSignal0("ShapeDestroyedSignal") {}
    };
    typedef hkFlags<MutationFlagsEnum, unsigned char> MutationFlags;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpShapeSignals);
    static const hkClass &staticClass();
    static const hkInternalClassMember Members[];
    ShapeMutatedSignal m_shapeMutated;
    ShapeDestroyedSignal m_shapeDestroyed;
};
