#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"

class hkVector4f;
class hknpHeightFieldShape;

namespace hknpHeightFieldShapeUtils {

struct QuadTreeWalkerStackElement {
    hkAabb m_aabb;  // 0x0
    int m_level;  // 0x20
    int m_x;  // 0x24
    int m_z;  // 0x28
    float m_minSquaredDist;  // 0x2c
};

template <int T>
struct HeightCacheT {
    struct CacheElement {
        // TODO m_x: its type differs between instantiations, such as int
        // TODO m_z: its type differs between instantiations, such as int
    };
    // TODO clear: DEPENDENT clear()
    // TODO get: DEPENDENT get(DEPENDENT, DEPENDENT, hkVector4f *, DEPENDENT *, DEPENDENT *)
    // TODO put: DEPENDENT put(DEPENDENT, DEPENDENT, const hkVector4f &, DEPENDENT, DEPENDENT)
    // TODO m_shapeTags: its type differs between instantiations, such as ?
    hknpHeightFieldShapeUtils::HeightCacheT<3>::CacheElement m_elements[8][8];
    hkVector4f m_heights[8][8];
    hkBool m_triangleFlips[8][8];
};

struct NoCacheT {
    void clear();
    bool get(int x, int z, hkVector4f * outHeight, unsigned short * shapeTag, unsigned int * triangleFlip) const;
    void put(int x, int z, const hkVector4f & height, unsigned short shapeTag, unsigned int triangleFlip);
};

template <class T, class U>
struct QuadCollector {
    QuadCollector(const hknpHeightFieldShape * obj);
    void collect4Heights(int x, int z, hkVector4f * heightOut, unsigned short * shapeTagOut, unsigned int * triangleFlipOut);
    void collect16Heights(int, int, hkVector4f *, unsigned short *, unsigned int *);
    const hknpHeightFieldShape * m_obj;
    U m_cache;
};

template <class T, class U>
struct TriangleEvaluator : public hknpHeightFieldShapeUtils::QuadCollector<hknpHeightFieldShape, U> {
    TriangleEvaluator(const hknpHeightFieldShape * obj);
    void gatherHeightsAndInfo(int x, int z);
    hkVector4f evalHeightAndDiffHeight(const hkVector4f & fracPos);
    hkVector4f m_heights;
    unsigned short m_shapeTag;
    unsigned int m_triangleFlip;
};

}  // namespace hknpHeightFieldShapeUtils
