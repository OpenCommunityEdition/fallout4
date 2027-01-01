#pragma once
#include "havok/source/physics/physics/collide/narrowphase/detector/convexconvex/hknpconvexconvexcollisioncache.h"
#include "havok/source/physics/physics/collide/narrowphase/detector/hknpcollisioncache.h"

class hknpBody;
class hknpCollisionCacheWriter;
class hknpWorld;

class hknpSignedDistanceFieldChildCollisionCache : public hknpManifoldCollisionCache {
public:
    void init();
    void getPointIds(unsigned int *) const;
    unsigned short m_vertexIds[4];  // 0x50
    unsigned short m_shapeTag;  // 0x58
    unsigned char m_padding4[6];  // 0x5a
};

struct hknpSignedDistanceFieldCollisionCache : public hknpCompositeCollisionCache {
    int getSizeInBytes() const;
    static void construct(const hknpWorld &, const hknpBody &, const hknpBody &, hknpCollisionCacheWriter *);
private:
    hknpSignedDistanceFieldCollisionCache();
};
