#pragma once
#include "havok/common/base/types/hkbasetypes.h"

class hkSimdFloat32;
class hknpCollisionCacheConsumer;
class hknpModifierSharedData;
class hknpSignedDistanceFieldChildCollisionCache;
class hknpSimulationThreadContext;
struct hknpCdBody;

class hknpCachedVertexReader {
public:
    hknpCachedVertexReader(hknpCollisionCacheConsumer *);
    void readContactPointCache(const hknpSimulationThreadContext &, const hknpModifierSharedData &, hknpCdBody *, hknpCdBody *, unsigned short, unsigned short, hkSimdFloat32 &, hkSimdFloat32 &, hkSimdFloat32 &);
    void consumeRemaining(const hknpSimulationThreadContext &, const hknpModifierSharedData &, hknpCdBody *, hknpCdBody *, unsigned short);
    hknpSignedDistanceFieldChildCollisionCache * m_currentCache;  // 0x0
    hkBool m_cacheWasCopied;  // 0x8
    int m_nextVertexIndex;  // 0xc
    hknpCollisionCacheConsumer * m_srcChildCacheConsumer;  // 0x10
};
