#pragma once

class hknpCdPairWriter;
class hknpCollideTimers;
class hknpCollisionCacheConsumer;
class hknpCollisionCacheStream;
class hknpCollisionCacheWriter;
class hknpInternalCollideSharedData;
class hknpSimulationThreadContext;
struct hknpCsContactJacInjector;

class hknpCollidePipeline {
public:
    enum DmaChannels {
        DMA_ID_MESH_GET_MOTIONS = 9,
        DMA_ID_MESH_GET_SHAPES,
    };
    static void mergeAndCollide2Streams(const hknpSimulationThreadContext &, const hknpInternalCollideSharedData &, int, hknpCollisionCacheConsumer &, hknpCollisionCacheStream &, hknpCollisionCacheStream *, hknpCollisionCacheConsumer *, hknpCollisionCacheStream *, hknpCollisionCacheStream *, hknpCollisionCacheWriter &, hknpCollisionCacheWriter &, hknpCollisionCacheWriter *, hknpCollisionCacheWriter *, hknpCollisionCacheWriter *, hknpCollisionCacheWriter *, hknpCdPairWriter &, hknpCsContactJacInjector *, hknpCsContactJacInjector *, hknpCsContactJacInjector *, hknpCollideTimers *);
};
