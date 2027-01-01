#pragma once
#include "havok/physics/physics/collide/narrowphase/detector/convexconvex/hknpconvexconvexcollisioncache.h"
#include "havok/physics/physics/collide/narrowphase/detector/hknpcollisioncache.h"

namespace hknpCollisionCacheUtils {

// The manifold of a convex pair does not keep the jacobian that was made for it in the last step.
static inline void moveAndConsumeChildCachesZeroJacobianPointers(hknpCollisionCache *cache, const hknpSimulationThreadContext &tl, hknpCollisionCacheStream *childCdCacheStreamPpu, hknpCollisionCacheStream *childCdCacheStreamSpu, hknpCollisionCacheWriter *childCdCacheWriter) {
    hknpCollisionDetector *detector = tl.m_modifierManager->m_collisionDetectors[cache->m_type.val()];
    if (cache->m_type == hknpCollisionCacheType::GSK) {
        hknpGskCollisionCache *gskCache = static_cast<hknpGskCollisionCache *>(cache);
        if (gskCache->hasManifoldData()) {
            hknpManifoldCollisionCache *manifoldCache = static_cast<hknpManifoldCollisionCache *>(gskCache);
            manifoldCache->m_contactJacobianBlock = 0;
            manifoldCache->m_contactJacobianOffset = 0;
        }
    }
    if (detector->m_useChildCaches) {
        static_cast<hknpCompositeCollisionDetector *>(detector)->moveAndConsumeChildCachesZeroJacobianPointers(tl, static_cast<hknpCompositeCollisionCache *>(cache), childCdCacheStreamPpu, childCdCacheStreamSpu, childCdCacheWriter);
    }
}

static inline void getLeafShapeKeys(const hknpCollisionCache *cache, unsigned int *shapeKeyA, unsigned int *shapeKeyB) {
    if (cache->m_type == hknpCollisionCacheType::GSK) {
        *shapeKeyB = cache->getShapeKey();
    } else if (cache->m_type == hknpCollisionCacheType::SET_SHAPE_KEY_A) {
        static_cast<const hknpSetShapeKeyACollisionCache *>(cache)->getLeafShapeKeysImpl(shapeKeyA, shapeKeyB);
    }
}

static inline void checkConsistency(const hknpCollisionCache *cache) {}

}  // namespace hknpCollisionCacheUtils
