#pragma once
#include "havok/physics/physics/collide/shape/hknpshapecollector.h"

class hkTransformf;
class hknpCollisionCacheWriter;
class hknpShape;
class hknpSimulationThreadContext;
struct hknpCollisionShapeKeyArrayCache;

namespace {

class LeafShapeIterator {
public:
    LeafShapeIterator(const hknpSimulationThreadContext &, const hknpShape &, hknpCollisionShapeKeyArrayCache *, const hknpCollisionCacheWriter *);
    const hknpShapeCollector &getShapeCollector() const;
    void getNextLeafShape(const unsigned int *, const hkTransformf &, const hkTransformf &, hkTransformf *, unsigned int *);
    void skipNextCachedLeafShape(unsigned int);
protected:
    const hknpShape *m_compositeShape;
    hknpCollisionShapeKeyArrayCache *m_shapeKeyCache;
    unsigned int *m_nextKeyInShapeKeyCache;
    int m_numKeysLeftInShapeKeyCache;
    hknpShapeCollector m_leafShapeCollector;
    int m_numShapesLeftInCollector;
    int m_triangleIndex;
};

}  // namespace
