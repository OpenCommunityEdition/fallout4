#pragma once
#include "havok/source/common/base/types/hksignalslots.hxx"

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
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        ShapeMutatedSignal(const hknpShapeSignals::ShapeMutatedSignal &);
        ShapeMutatedSignal();
    };
    struct ShapeDestroyedSignal : public hkSignal0 {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        ShapeDestroyedSignal(const hknpShapeSignals::ShapeDestroyedSignal &);
        ShapeDestroyedSignal();
    };
    typedef hkFlags<hknpShapeSignals::MutationFlagsEnum, unsigned char> MutationFlags;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    static const hkInternalClassMember Members[0];
    hknpShapeSignals::ShapeMutatedSignal m_shapeMutated;  // 0x0
    hknpShapeSignals::ShapeDestroyedSignal m_shapeDestroyed;  // 0x8
};
