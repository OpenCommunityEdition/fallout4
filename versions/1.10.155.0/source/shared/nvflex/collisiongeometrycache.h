#pragma once
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "shared/nvflex/pinnedarrayallocator.h"

class BSTArrayHeapAllocator;
class NiPoint3;
class NiPoint4;
class hkTransformf;
class hknpShape;
struct FlexSolver;
struct FlexTriangleMesh;
struct hknpBodyId;
template <class T, class U> struct BSTDefaultScatterTable;
union FlexCollisionGeometry;
namespace NVFlex { class PinnedArrayAllocator; struct CollisionObjectInfo; struct Quaternion; struct Triangle; }

namespace NVFlex {

class CollisionGeometryCache {
public:
    struct ShapeRef {
        ShapeRef(const hknpShape *, unsigned int);
        ShapeRef() : shape(0) {}
        bool operator==(const NVFlex::CollisionGeometryCache::ShapeRef &rhs) const { return shape == rhs.shape; }
        const hknpShape * shape;  // 0x0
    };
    struct CachedShape {
        NVFlex::CollisionGeometryCache::ShapeRef ref;  // 0x0
        int lastUsed;  // 0x8
    };
    CollisionGeometryCache();
    ~CollisionGeometryCache();
    void Add(hknpBodyId bodiesToAdd);
    void Add(const BSTArray<hknpBodyId, BSTArrayHeapAllocator> & bodiesToAdd);
    void GetCollisionGeometry(const hknpShape & s, float flexRadius, const hkTransformf & trans, float scale, bool bodyIsInCache, NVFlex::CollisionObjectInfo & objectInfo);
    void GetCollisionGeometries(float flexRadius, const BSTArray<hknpBodyId, BSTArrayHeapAllocator> & bodiesToAdd);
    void PushToDevice(FlexSolver * solver);
    FlexTriangleMesh * FindTriangleMesh(const hknpShape * parent, unsigned int key);
    FlexTriangleMesh * CreateTriangleMesh(const hknpShape * parent, unsigned int key);
    void TrimTriangleMeshes();
    bool IsCached(hknpBodyId);
    void ClearAll();
    void ExpandAabb(int, int);
    int NumShapes() const;
private:
    void KeepThisObject(NVFlex::CollisionObjectInfo & info);
public:
    static const unsigned int initialNumShapes;
    static const unsigned int initialNumGeometries;
    BSTArray<NVFlex::CollisionObjectInfo, BSTArrayHeapAllocator> objectInfoArray;  // 0x0
    BSTHashMap<hknpBodyId, unsigned int, BSTDefaultScatterTable> objectMap;  // 0x18
    BSTHashMap<NVFlex::CollisionGeometryCache::ShapeRef, FlexTriangleMesh *, BSTDefaultScatterTable> meshMap;  // 0x48
    BSTHashMap<FlexTriangleMesh *, NVFlex::CollisionGeometryCache::CachedShape, BSTDefaultScatterTable> meshUsage;  // 0x78
    BSTArray<NVFlex::Triangle, NVFlex::PinnedArrayAllocator> triangleIndices;  // 0xa8
    BSTArray<NiPoint3, NVFlex::PinnedArrayAllocator> triangleVertices;  // 0xc0
    BSTArray<FlexCollisionGeometry, NVFlex::PinnedArrayAllocator> shapeGeometries;  // 0xd8
    BSTArray<int, NVFlex::PinnedArrayAllocator> shapeFlags;  // 0xf0
    BSTArray<int, NVFlex::PinnedArrayAllocator> shapeOffsets;  // 0x108
    BSTArray<NiPoint4, NVFlex::PinnedArrayAllocator> shapeAabbMins;  // 0x120
    BSTArray<NiPoint4, NVFlex::PinnedArrayAllocator> shapeAabbMaxs;  // 0x138
    BSTArray<NiPoint4, NVFlex::PinnedArrayAllocator> shapePositions;  // 0x150
    BSTArray<NVFlex::Quaternion, NVFlex::PinnedArrayAllocator> shapeRotations;  // 0x168
    BSTArray<NiPoint4, NVFlex::PinnedArrayAllocator> shapePrevPositions;  // 0x180
    BSTArray<NVFlex::Quaternion, NVFlex::PinnedArrayAllocator> shapePrevRotations;  // 0x198
private:
    int updateCounter;  // 0x1b0
};

}  // namespace NVFlex
