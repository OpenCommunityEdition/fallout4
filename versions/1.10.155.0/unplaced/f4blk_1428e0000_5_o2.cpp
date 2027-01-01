#include "f4_common.h"
#include <float.h>


// 1.10.163: 0x1428e5280
namespace f4m_1428e5280 {
struct Vec3 {
  float axis[3];
  Vec3 operator-(const Vec3 &p) const {
    Vec3 d = {{axis[0] - p.axis[0], axis[1] - p.axis[1], axis[2] - p.axis[2]}};
    return d;
  }
  Vec3 &operator=(const Vec3 &p) {
    axis[0] = p.axis[0];
    axis[1] = p.axis[1];
    axis[2] = p.axis[2];
    return *this;
  }
};
struct WorldRect {
  float xmin, ymin, xmax, ymax;
};
struct Bounds {
  Vec3 min, max;
  WorldRect project(int face) const {
    const int d = face >> 1;
    WorldRect result;
    result.xmin = min.axis[(d + 1) % 3];
    result.ymin = min.axis[(d + 2) % 3];
    result.xmax = max.axis[(d + 1) % 3];
    result.ymax = max.axis[(d + 2) % 3];
    return result;
  }
};
struct Int2 {
  int x, y;
  Int2(int x, int y) : x(x), y(y) {}
};
struct Rect {
  Int2 min, max;
  Rect(const Int2 &a, const Int2 &b) : min(a), max(b) {}
};

static inline float toRaster(float value, float origin, float extent) {
  return (value - origin) / extent * 65535.0f;
}
struct PortalBuffer;
struct HeadBuffer;
struct SplitTree {
  int count;
  const unsigned *nodes;
  const unsigned *ranks;
  const char *splitBase;
  unsigned splitOffset;
  int splitCapacity, splitCount;
  const char *leafBase;
  unsigned leafOffset;
  unsigned rankInfo[5];
  int bitWidth;
  Bounds bounds;
};
struct PortalBuilder {
  PortalBuffer *portals;
  HeadBuffer *heads;
  int face;
  Bounds bounds;
  const SplitTree *tree;
  const unsigned *leafBits;
  int bitWidth, empty, planeAxis, projection[3];
};
extern void FUN_1428eeb10(PortalBuilder *, int, const Rect &);
PortalBuilder *FUN_1428e5280(PortalBuilder *builder, PortalBuffer *portals,
                             HeadBuffer *heads, const SplitTree *tree,
                             int face) {
  builder->portals = portals;
  builder->heads = heads;
  builder->face = face;
  builder->bounds.min.axis[0] = FLT_MAX;
  builder->bounds.min.axis[1] = FLT_MAX;
  builder->bounds.min.axis[2] = FLT_MAX;
  builder->bounds.max.axis[0] = -FLT_MAX;
  builder->bounds.max.axis[1] = -FLT_MAX;
  builder->bounds.max.axis[2] = -FLT_MAX;
  builder->tree = tree;
  if (tree->count) {
    builder->leafBits = !tree->leafOffset
                            ? 0
                            : reinterpret_cast<const unsigned *>(
                                  tree->leafBase + tree->leafOffset);
    builder->bitWidth = tree->bitWidth;
    builder->bounds = tree->bounds;
    builder->empty = (1 << builder->bitWidth) - 1;
    int normal = (builder->face >> 1) & 3;
    int u = (normal + 1) % 3, v = (normal + 2) % 3;
    builder->projection[normal] = -1;
    builder->projection[u] = 0;
    builder->projection[v] = 1;
    const WorldRect box = tree->bounds.project(builder->face);
    const Vec3 size = builder->bounds.max - builder->bounds.min;
    const int xmin = static_cast<int>(
        toRaster(box.xmin, builder->bounds.min.axis[u], size.axis[u]));
    const int ymin = static_cast<int>(
        toRaster(box.ymin, builder->bounds.min.axis[v], size.axis[v]));
    const int xmax = static_cast<int>(
        toRaster(box.xmax, builder->bounds.min.axis[u], size.axis[u]));
    const int ymax = static_cast<int>(
        toRaster(box.ymax, builder->bounds.min.axis[v], size.axis[v]));
    Rect rect(Int2(xmin, ymin), Int2(xmax, ymax));
    if (builder->bitWidth)
      FUN_1428eeb10(builder, 0, rect);
  }
  return builder;
}
}   // namespace f4m_1428e5280

// 1.10.163: 0x1428e57e0
namespace f4m_1428e57e0 {
namespace Umbra {

class Tome;

// RuntimeTomeGenerator: builds a tome while the game runs.
class RuntimeTomeGenerator {
public:
    // Result: the output of one generation.
    struct Result {
        Result();  // src: modding community (Buffout 4 PDB)

        Tome* tome;
        void* data;
        size_t size;
        int error;
    };
};

// Constructs an empty result.
RuntimeTomeGenerator::Result::Result() : tome(nullptr), data(nullptr), size(0), error(0)
{
}

}  // namespace Umbra
}   // namespace f4m_1428e57e0

// 1.10.163: 0x1428e5b60
namespace f4m_1428e5b60 {
struct Point3 {
  float v[3];
  Point3() {}
  Point3(float x, float y, float z) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
  }
  Point3 &operator=(const Point3 &other) {
    v[0] = other.v[0];
    v[1] = other.v[1];
    v[2] = other.v[2];
    return *this;
  }
  Point3 operator-(const Point3 &other) const {
    return Point3(v[0] - other.v[0], v[1] - other.v[1], v[2] - other.v[2]);
  }
};
struct Point2 {
  float x, y;
  Point2() {}
};
struct Bounds2 {
  Point2 low, high;
  Bounds2() {}
};
struct Bounds3 {
  Point3 low, high;
  Bounds2 faceBounds(int side) const {
    int normal = side >> 1;
    Bounds2 result;
    int u = (normal + 1) % 3;
    result.low.x = low.v[u];
    int v = (normal + 2) % 3;
    result.low.y = low.v[v];
    result.high.x = high.v[u];
    result.high.y = high.v[v];
    return result;
  }
  Bounds3()
      : low(FLT_MAX, FLT_MAX, FLT_MAX), high(-FLT_MAX, -FLT_MAX, -FLT_MAX) {}
};
struct Int2 {
  int x, y;
  Int2(int a, int b) : x(a), y(b) {}
};
struct Rectangle {
  Int2 low, high;
  Rectangle(Int2 lo, Int2 hi) : low(lo), high(hi) {}
};
struct SplitTree {
  int count;
  const unsigned *nodes;
  const unsigned *ranks;
  const char *splitBase;
  unsigned splitOffset;
  int splitCapacity, splitCount;
  const char *leafBase;
  unsigned leafOffset;
  unsigned leafLayout[5];
  int bitWidth;
  Bounds3 bounds;
  const unsigned *leafData() const {
    if (!leafOffset)
      return 0;
    return reinterpret_cast<const unsigned *>(leafBase + leafOffset);
  }
};
struct Portal;
template <class T> struct Buffer;
struct PortalBuilder {
  Buffer<Portal> *portals;
  Buffer<int> *heads;
  int face;
  Bounds3 bounds;
  const SplitTree *first;
  const unsigned *firstBits;
  int firstWidth, firstMask;
  const SplitTree *second;
  const unsigned *secondBits;
  int secondWidth, index, secondMask;
  int plane;
  int projection[3];
  void FUN_1428eeea0(int firstNode, const Rectangle &firstRect, int secondNode,
                     const Rectangle &secondRect);
  Rectangle project(const Bounds2 &screen, int u, int v) const {
    Point3 extent = bounds.high - bounds.low;
    Int2 high(int((screen.high.x - bounds.low.v[u]) / extent.v[u] * 65535.0f),
              int((screen.high.y - bounds.low.v[v]) / extent.v[v] * 65535.0f));
    Int2 low(int((screen.low.x - bounds.low.v[u]) / extent.v[u] * 65535.0f),
             int((screen.low.y - bounds.low.v[v]) / extent.v[v] * 65535.0f));
    return Rectangle(low, high);
  }
  PortalBuilder(Buffer<Portal> *output, Buffer<int> *links,
                const SplitTree &left, const SplitTree &right, int side,
                int base);
};
// src: Initializes the two portal split trees and starts their face-overlap
// traversal.
PortalBuilder::PortalBuilder(Buffer<Portal> *output, Buffer<int> *links,
                             const SplitTree &left, const SplitTree &right,
                             int side, int base)
    : portals(output), heads(links), face(side), first(&left), second(&right),
      index(base) {
  if (!left.count || !right.count)
    return;
  firstBits = left.leafData();
  secondBits = right.leafData();
  firstWidth = left.bitWidth;
  secondWidth = right.bitWidth;
  firstMask = (1u << firstWidth) - 1;
  secondMask = (1u << secondWidth) - 1;
  bounds = left.bounds;
  int normal = (face >> 1) & 3;
  int horizontal = (normal + 1) % 3;
  int vertical = (normal + 2) % 3;
  projection[normal] = -1;
  projection[horizontal] = 0;
  projection[vertical] = 1;
  Rectangle leftRect =
      project(left.bounds.faceBounds(face), horizontal, vertical);
  Rectangle rightRect =
      project(right.bounds.faceBounds(face), horizontal, vertical);
  if (firstWidth && secondWidth)
    FUN_1428eeea0(0, leftRect, 0, rightRect);
}
}   // namespace f4m_1428e5b60
