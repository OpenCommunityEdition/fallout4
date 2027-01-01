#pragma once
#include "havok/physics/physics/collide/narrowphase/detector/convexconvex/hknpconvexconvexcollisioncache.h"
#include "havok/physics/physics/collide/narrowphase/detector/hknpcollisioncache.h"

class hknpBody;
class hknpCollisionCacheWriter;
class hknpWorld;

class hknpSignedDistanceFieldChildCollisionCache : public hknpManifoldCollisionCache {
public:
    void init();
    void getPointIds(unsigned int *apValue) const {
        for (int i = 0; i < m_numContactPoints; ++i)
            apValue[i] = m_vertexIds[i];
    }
    unsigned short m_vertexIds[4];
    unsigned short m_shapeTag;
    unsigned char m_padding4[6];
};

struct hknpSignedDistanceFieldCollisionCache : public hknpCompositeCollisionCache {
    int getSizeInBytes() const;
    static void construct(const hknpWorld &, const hknpBody &, const hknpBody &, hknpCollisionCacheWriter *);
private:
    hknpSignedDistanceFieldCollisionCache();
};
