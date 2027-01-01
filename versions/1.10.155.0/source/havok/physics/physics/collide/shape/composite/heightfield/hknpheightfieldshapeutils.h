#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkVector4f;
class hknpHeightFieldShape;

namespace hknpHeightFieldShapeUtils {

struct QuadTreeWalkerStackElement {
    hkAabb m_aabb;
    int m_level;
    int m_x;
    int m_z;
    float m_minSquaredDist;
};

template <int SIZE>
struct HeightCacheT {
    struct CacheElement {
        int m_x;
        int m_z;
    };
    void clear();
    bool get(int x, int z, hkVector4f *outHeight, unsigned short *shapeTag, unsigned int *triangleFlip) const;
    void put(int x, int z, const hkVector4f &height, unsigned short shapeTag, unsigned int triangleFlip);
    hknpHeightFieldShapeUtils::HeightCacheT<3>::CacheElement m_elements[8][8];
    hkVector4f m_heights[8][8];
    unsigned short m_shapeTags[8][8];
    hkBool m_triangleFlips[8][8];
};

struct NoCacheT {
    void clear() {}
    bool get(int x, int z, hkVector4f *outHeight, unsigned short *shapeTag, unsigned int *triangleFlip) const { return false; }
    void put(int x, int z, const hkVector4f &height, unsigned short shapeTag, unsigned int triangleFlip) {}
};

template <class SHAPE, class CACHE>
struct QuadCollector {
    QuadCollector(const hknpHeightFieldShape *obj);
    void collect4Heights(int x, int z, hkVector4f *heightOut, unsigned short *shapeTagOut, unsigned int *triangleFlipOut);
    void collect16Heights(int, int, hkVector4f *, unsigned short *, unsigned int *);
    const hknpHeightFieldShape *m_obj;
    CACHE m_cache;
};

template <class SHAPE, class CACHE>
struct TriangleEvaluator : public hknpHeightFieldShapeUtils::QuadCollector<hknpHeightFieldShape, CACHE> {
    TriangleEvaluator(const hknpHeightFieldShape *obj);
    void gatherHeightsAndInfo(int x, int z);
    hkVector4f evalHeightAndDiffHeight(const hkVector4f &fracPos);
    hkVector4f m_heights;
    unsigned short m_shapeTag;
    unsigned int m_triangleFlip;
};

}  // namespace hknpHeightFieldShapeUtils
