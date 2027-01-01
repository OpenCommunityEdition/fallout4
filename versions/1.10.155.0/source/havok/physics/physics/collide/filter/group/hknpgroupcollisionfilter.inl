#pragma once
#include "havok/physics/physics/dynamics/body/hknpbody.h"
#include "havok/physics/physics/dynamics/world/hknpworld.h"

template <class CONFIG>
inline hknpGroupCollisionFilterBase<CONFIG>::hknpGroupCollisionFilterBase() : hknpCollisionFilter(TYPE_UNKNOWN), m_nextFreeSystemGroup(0) {
    for (int i = 0; i < 32; ++i) {
        m_collisionLookupTable[i] = 0xFFFFFFFF;
    }
}

// Keeps only the pairs that may collide and returns their number.
template <class CONFIG>
inline int hknpGroupCollisionFilterBase<CONFIG>::filterBodyPairs(const hknpWorld &world, hknpBodyIdPair *pairs, int numPairs) const {
    hknpBodyIdPair *out = pairs;
    const hknpBodyIdPair *in = pairs;
    for (int i = 0; i < numPairs; ++i, ++in) {
        const hknpBody &bodyA = world.getBody(in->m_bodyA);
        const hknpBody &bodyB = world.getBody(in->m_bodyB);
        if (_isCollisionEnabled(bodyA.m_collisionFilterInfo, bodyB.m_collisionFilterInfo)) {
            *out = *in;
            ++out;
        }
    }
    return static_cast<int>(out - pairs);
}

template <class CONFIG>
inline bool hknpGroupCollisionFilterBase<CONFIG>::isCollisionEnabled(hknpCollisionQueryType::Enum queryType, unsigned char broadPhaseLayerIndex) const {
    return true;
}

template <class CONFIG>
inline bool hknpGroupCollisionFilterBase<CONFIG>::isCollisionEnabled(hknpCollisionQueryType::Enum queryType, hknpBodyId bodyIdA, hknpBodyId bodyIdB) const {
    return true;
}

template <class CONFIG>
inline bool hknpGroupCollisionFilterBase<CONFIG>::isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpQueryFilterData &queryFilterData, const hknpBody &body) const {
    return _isCollisionEnabled(queryFilterData.m_collisionFilterInfo, body.m_collisionFilterInfo) != 0;
}

template <class CONFIG>
inline bool hknpGroupCollisionFilterBase<CONFIG>::isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB, const FilterInput &shapeInputA, const FilterInput &shapeInputB) const {
    return _isCollisionEnabled(shapeInputA.m_filterData.m_collisionFilterInfo, shapeInputB.m_filterData.m_collisionFilterInfo) != 0;
}

// Within a system only the parts do not collide that are excluded there; otherwise the layers decide.
template <class CONFIG>
inline unsigned int hknpGroupCollisionFilterBase<CONFIG>::_isCollisionEnabled(unsigned int infoA, unsigned int infoB) const {
    const unsigned int systemGroupMask = CONFIG::SYSTEM_GROUP_MASK << CONFIG::SYSTEM_GROUP_SHIFT;
    if (((infoA ^ infoB) & systemGroupMask) == 0 && (infoA & systemGroupMask) != 0) {
        const unsigned int difference = infoA ^ (infoB >> (CONFIG::SUB_SYSTEM_DONT_COLLIDE_WITH_SHIFT - CONFIG::SUB_SYSTEM_ID_SHIFT));
        if ((difference & (CONFIG::SUB_SYSTEM_ID_MASK << CONFIG::SUB_SYSTEM_ID_SHIFT)) == 0) {
            return 0;
        }
        return getSubSystemIdFromFilterInfo(infoB) - getSubSystemDontCollideWithFromFilterInfo(infoA);
    }
    return (1 << getLayerFromFilterInfo(infoB)) & m_collisionLookupTable[getLayerFromFilterInfo(infoA)];
}

template <class CONFIG>
inline int hknpGroupCollisionFilterBase<CONFIG>::getSystemGroupFromFilterInfo(unsigned int filterInfo) {
    return (filterInfo >> CONFIG::SYSTEM_GROUP_SHIFT) & CONFIG::SYSTEM_GROUP_MASK;
}

template <class CONFIG>
inline int hknpGroupCollisionFilterBase<CONFIG>::getSubSystemIdFromFilterInfo(unsigned int filterInfo) {
    return (filterInfo >> CONFIG::SUB_SYSTEM_ID_SHIFT) & CONFIG::SUB_SYSTEM_ID_MASK;
}

template <class CONFIG>
inline int hknpGroupCollisionFilterBase<CONFIG>::getSubSystemDontCollideWithFromFilterInfo(unsigned int filterInfo) {
    return (filterInfo >> CONFIG::SUB_SYSTEM_DONT_COLLIDE_WITH_SHIFT) & CONFIG::SUB_SYSTEM_DONT_COLLIDE_WITH_MASK;
}

template <class CONFIG>
inline int hknpGroupCollisionFilterBase<CONFIG>::getLayerFromFilterInfo(unsigned int filterInfo) {
    return filterInfo & CONFIG::LAYER_MASK;
}

template <class CONFIG>
inline int hknpGroupCollisionFilterBase<CONFIG>::setLayer(unsigned int filterInfo, int newLayer) {
    return (filterInfo & ~CONFIG::LAYER_MASK) | newLayer;
}

template <class CONFIG>
inline int hknpGroupCollisionFilterBase<CONFIG>::getNewSystemGroup() {
    return ++m_nextFreeSystemGroup;
}

template <class CONFIG>
inline unsigned int hknpGroupCollisionFilterBase<CONFIG>::calcFilterInfo(int layer, int systemGroup, int subSystemId, int subSystemDontCollideWith) {
    return (((((systemGroup << 5) | subSystemDontCollideWith) << 5) | subSystemId) << 5) | layer;
}
