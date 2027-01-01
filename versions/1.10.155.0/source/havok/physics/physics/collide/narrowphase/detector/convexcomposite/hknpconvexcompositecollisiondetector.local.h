#pragma once
#include "havok/source/physics/physics/collide/shape/hknpshapecollector.h"

class hkTransformf;
class hknpCollisionCacheWriter;
class hknpShape;
class hknpSimulationThreadContext;
struct hknpCollisionShapeKeyArrayCache;

namespace `anonymous-namespace' {

class LeafShapeIterator {
public:
    LeafShapeIterator(const hknpSimulationThreadContext &, const hknpShape &, hknpCollisionShapeKeyArrayCache *, const hknpCollisionCacheWriter *);
    const hknpShapeCollector & getShapeCollector() const;
    void getNextLeafShape(const unsigned int *, const hkTransformf &, const hkTransformf &, hkTransformf *, unsigned int *);
    void skipNextCachedLeafShape(unsigned int);
protected:
    const hknpShape * m_compositeShape;  // 0x0
    hknpCollisionShapeKeyArrayCache * m_shapeKeyCache;  // 0x8
    unsigned int * m_nextKeyInShapeKeyCache;  // 0x10
    int m_numKeysLeftInShapeKeyCache;  // 0x18
    hknpShapeCollector m_leafShapeCollector;  // 0x20
    int m_numShapesLeftInCollector;  // 0xc70
    int m_triangleIndex;  // 0xc74
};

}  // namespace `anonymous-namespace'
