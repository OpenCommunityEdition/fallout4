#pragma once
#include "havok/source/physics/physics/collide/narrowphase/detector/hknpcollisioncache.h"

class hknpBody;
class hknpCollisionCacheWriter;
class hknpWorld;

struct hknpCompositeCompositeCollisionCache : public hknpCompositeCollisionCache {
    static void construct(const hknpWorld &, const hknpBody &, const hknpBody &, hknpCollisionCacheWriter *);
    int getSizeInBytes() const;
    void init();
    void resetCollisionCacheImpl();
private:
    hknpCompositeCompositeCollisionCache();
};
