#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkTransformf;
class hkVector4f;
class hknpConvexShape;
class hknpModifierSharedData;
class hknpSimulationThreadContext;
struct hknpCdBody;
struct hknpCvxCvxCollideTimers;
struct hknpGskCollisionCache;
struct hknpManifold;

class hknpCollision2DFastProcessUtil {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpCollision2DFastProcessUtil);
    static int collide(const hknpSimulationThreadContext &, hknpCvxCvxCollideTimers *, const hknpModifierSharedData &, const hkTransformf &, unsigned int, const hknpCdBody &, const hknpCdBody &, hknpGskCollisionCache *, hknpGskCollisionCache *, hknpManifold *);
    static int collideWithInteriorTriangle(const hknpSimulationThreadContext &tl, const hknpModifierSharedData &sharedData, const hkTransformf &aTb, unsigned int delayProcessCallback, const hknpCdBody &cdBodyA, const hknpCdBody &cdBodyB, hknpGskCollisionCache *cache, hknpGskCollisionCache *cacheOnPpu, hknpManifold *manifoldOut);
    static void getIndexedVertices(const hknpConvexShape *, int, int &, const hkVector4f *&, const unsigned char *&);
};
