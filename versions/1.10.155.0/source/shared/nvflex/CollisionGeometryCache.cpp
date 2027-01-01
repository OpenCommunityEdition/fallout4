#include "shared/nvflex/collisiongeometrycache.h"
#include "shared/nvflex/utility.h"

namespace NVFlex {

void CollisionGeometryCache::KeepThisObject(CollisionObjectInfo &info) {
    info.keepInCache = true;
}

}  // namespace NVFlex
