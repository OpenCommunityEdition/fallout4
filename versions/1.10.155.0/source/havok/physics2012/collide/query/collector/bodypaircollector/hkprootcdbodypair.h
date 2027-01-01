#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkpCollidable;

struct hkpRootCdBodyPair {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpRootCdBodyPair);
    const hkpCollidable *m_rootCollidableA;
    unsigned int m_shapeKeyA;
    const hkpCollidable *m_rootCollidableB;
    unsigned int m_shapeKeyB;
};
