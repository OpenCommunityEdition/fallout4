#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkpCollidable;
class hkpRayShapeCollectionFilter;

struct hkpShapeRayCastInput {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpShapeRayCastInput);
    hkpShapeRayCastInput();
    hkVector4f m_from;
    hkVector4f m_to;
    unsigned int m_filterInfo;
    const hkpRayShapeCollectionFilter *m_rayShapeCollectionFilter;
    const hkpCollidable *m_collidable;
    unsigned __int64 m_userData;
};
