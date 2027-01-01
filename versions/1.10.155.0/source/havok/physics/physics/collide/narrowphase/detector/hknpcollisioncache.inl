#pragma once
#include <cstddef>
#include "havok/physics/physics/collide/narrowphase/detector/hknpcollisiondetector.h"
#include "havok/physics/physics/dynamics/simulation/hknpsimulationthreadcontext.h"

inline hknpJacobianConsumer::hknpJacobianConsumer(hkThreadLocalBlockStreamAllocator *allocator, hkBlockStreamBase::Stream *stream)
    : hkBlockStreamBase::RandomAccessConsumer(allocator, stream) {}

inline void hknpCollisionCache::init(hknpCollisionCacheType::Enum type, int sizeInBytes) {
    m_type = type;
    m_sizeDiv16 = static_cast<unsigned char>(static_cast<unsigned int>(sizeInBytes) >> 4);
    m_linearTim = 0;
    m_qualityFlagsOrTriggerFlags = 0;
    m_scratch.m_data16 = 0;
}

inline void hknpCollisionCache::destruct(const hknpSimulationThreadContext &tl, const hknpModifierSharedData &sharedData, hknpCollisionCacheStream *childCdCacheStreamPpu, hknpCollisionCacheStream *childCdCacheStreamSpu, hknpCdBodyBase *cdBodyA, hknpCdBodyBase *cdBodyB, hknpCollisionCacheDestructReason::Enum reason) {
    hknpCollisionDetector *detector = tl.m_modifierManager->m_collisionDetectors[m_type.val()];
    detector->destructCollisionCache(tl, sharedData, this, childCdCacheStreamPpu, childCdCacheStreamSpu, cdBodyA, cdBodyB, reason);
}

inline void hknpCollisionCache::moveChildCachesWithoutConsuming(const hknpSimulationThreadContext &tl, hknpCollisionCacheWriter *childCdCacheWriter) {
    hknpCollisionDetector *detector = tl.m_modifierManager->m_collisionDetectors[m_type.val()];
    if (detector->m_useChildCaches) {
        static_cast<hknpCompositeCollisionDetector *>(detector)->moveChildCachesWithoutConsuming(tl, static_cast<hknpCompositeCollisionCache *>(this), childCdCacheWriter);
    }
}

inline void hknpSetShapeKeyACollisionCache::init(unsigned int shapeKey) {
    hknpCollisionCache::init(hknpCollisionCacheType::SET_SHAPE_KEY_A, sizeof(hknpSetShapeKeyACollisionCache));
    setShapeKey(shapeKey);
    m_nmpTimeToLive = 0;
    m_contactCacheLinearTim = 0;
    m_contactCacheAngularTim = 0;
}

inline int hknpCollisionShapeKeyArrayCache::calcCacheSizeInBytes(int numKeys) {
    const int numExtraKeys = hkMath::max2(0, hkMath::min2(numKeys - 1, maxPossibleCapacity() - 1));
    const unsigned __int64 size = offsetof(hknpCollisionShapeKeyArrayCache, m_firstKey) + sizeof(unsigned int) + numExtraKeys * sizeof(unsigned int);
    return static_cast<int>((size & ~15U) + 16);
}

inline void hknpCollisionShapeKeyArrayCache::init(int sizeInBytes) {
    hknpCollisionCache::init(hknpCollisionCacheType::SHAPE_KEY_ARRAY, sizeInBytes);
    m_numKeys = 0;
}
