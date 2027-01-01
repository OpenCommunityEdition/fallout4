#include "havok/physics/physics/collide/dispatcher/hknpcollisiondispatcher.h"
#include "havok/physics/physics/collide/narrowphase/detector/compositecomposite/hknpcompositecompositecollisioncache.h"
#include "havok/physics/physics/collide/narrowphase/detector/convexcomposite/hknpconvexcompositecollisioncache.h"
#include "havok/physics/physics/collide/narrowphase/detector/signeddistancefield/hknpsigneddistancecollisioncache.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/collide/narrowphase/detector/convexconvex/hknpconvexconvexcollisioncache.h"
#include "havok/source/physics/physics/collide/narrowphase/detector/hknpcollisioncache.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"

namespace { void nullCacheCreator(const hknpWorld &, const hknpBody &, const hknpBody &, hknpCollisionCacheWriter *); }
namespace { void unregisteredCacheCreator(const hknpWorld &, const hknpBody &, const hknpBody &, hknpCollisionCacheWriter *); }

hknpCollisionDispatcher::hknpCollisionDispatcher() : m_keyframeCacheCreationMask(112) {
    void (**cur)(const hknpWorld &, const hknpBody &, const hknpBody &, hknpCollisionCacheWriter *) = &m_dispatchTable[0][1];
    __int64 iValue = 5;
    do {
        cur[-1] = unregisteredCacheCreator;
        *cur = unregisteredCacheCreator;
        cur[1] = unregisteredCacheCreator;
        cur[2] = unregisteredCacheCreator;
        cur[3] = unregisteredCacheCreator;
        cur = &cur[5];
        --iValue;
    } while (iValue);
    m_dispatchTable[0][0] = nullCacheCreator;
    m_dispatchTable[0][1] = nullCacheCreator;
    m_dispatchTable[1][0] = nullCacheCreator;
    m_dispatchTable[0][2] = nullCacheCreator;
    m_dispatchTable[2][0] = nullCacheCreator;
    m_dispatchTable[0][3] = nullCacheCreator;
    m_dispatchTable[3][0] = nullCacheCreator;
    m_dispatchTable[0][4] = nullCacheCreator;
    m_dispatchTable[4][0] = nullCacheCreator;
    m_dispatchTable[1][1] = hknpGskCollisionCache::construct;
    m_dispatchTable[1][2] = hknpConvexCompositeCollisionCache::construct;
    m_dispatchTable[2][1] = hknpConvexCompositeCollisionCache::construct;
    m_dispatchTable[2][2] = hknpCompositeCompositeCollisionCache::construct;
    m_dispatchTable[1][3] = hknpSignedDistanceFieldCollisionCache::construct;
    m_dispatchTable[3][1] = hknpSignedDistanceFieldCollisionCache::construct;
    m_dispatchTable[2][3] = hknpSignedDistanceFieldCollisionCache::construct;
    m_dispatchTable[3][2] = hknpSignedDistanceFieldCollisionCache::construct;
}
