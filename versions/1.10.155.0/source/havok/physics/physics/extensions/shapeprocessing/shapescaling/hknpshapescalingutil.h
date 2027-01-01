#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkrefptr.h"

class hkVector4f;
class hknpShape;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class hknpShapeScalingUtil {
public:
    struct ShapePair {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ShapePair);
        hkRefPtr<const hknpShape> m_originalShape;
        hkRefPtr<hknpShape> m_newShape;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpShapeScalingUtil);
    static hknpShape *scaleShape(const hknpShape *, const hkVector4f &, hkArray<ShapePair, hkContainerHeapAllocator> *);
};
