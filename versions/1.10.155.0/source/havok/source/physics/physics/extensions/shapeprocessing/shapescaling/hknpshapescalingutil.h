#pragma once
#include "havok/source/common/base/types/hkrefptr.h"

class hkVector4f;
class hknpShape;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class hknpShapeScalingUtil {
public:
    struct ShapePair {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkRefPtr<const hknpShape> m_originalShape;  // 0x0
        hkRefPtr<hknpShape> m_newShape;  // 0x8
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static hknpShape * scaleShape(const hknpShape *, const hkVector4f &, hkArray<hknpShapeScalingUtil::ShapePair, hkContainerHeapAllocator> *);
};
