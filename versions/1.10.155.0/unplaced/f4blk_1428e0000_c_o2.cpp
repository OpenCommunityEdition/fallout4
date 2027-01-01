#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>


// 1.10.163: 0x1428ecc40
namespace f4m_1428ecc40 {
namespace Umbra {
struct Vector3 {
  float x, y, z;
  Vector3() {}
  Vector3(float x, float y, float z) : x(x), y(y), z(z) {}
  Vector3(const Vector3 &other) : x(other.x), y(other.y), z(other.z) {}
};
class AABB {
public:
  Vector3 min, max;
  AABB() : min(FLT_MAX, FLT_MAX, FLT_MAX), max(-FLT_MAX, -FLT_MAX, -FLT_MAX) {}
  AABB &operator=(const AABB &b) {
    min = b.min;
    max = b.max;
    return *this;
  }
};
struct DataArray {
  const char *base;
  unsigned offset;
  int stride, count;
  DataArray() : base(0), offset(0), stride(0), count(0) {}
  DataArray(const void *base, unsigned offset, int stride, int count)
      : base(static_cast<const char *>(base)), offset(offset), stride(stride),
        count(count) {}
  const unsigned *words() const {
    const unsigned *result = 0;
    if (offset)
      result = reinterpret_cast<const unsigned *>(base + offset);
    return result;
  }
  static DataArray words(const unsigned *words, int count) {
    return DataArray(reinterpret_cast<const void *>(
                         reinterpret_cast<size_t>(words) - sizeof(unsigned)),
                     sizeof(unsigned), sizeof(unsigned), count);
  }
};
struct KDTree {
  int nodeCount;
  const unsigned *nodes;
  const unsigned *ranks;
  DataArray splits;
  static int getLUTSize(int);
  KDTree() : nodeCount(0), nodes(0) {}
  KDTree(int count, const unsigned *data, const DataArray &splits)
      : nodeCount(count), nodes(data),
        ranks(data + static_cast<unsigned>((count * 2 + 31) >> 5)),
        splits(splits) {}
};
struct MappedData {
  DataArray data;
  int first, limit;
  MappedData() : first(0) {}
  MappedData(const DataArray &array) : data(array), first(0), limit(-1) {}
};
struct GeneratorTree {
  KDTree tree;
  MappedData mapping;
  int leafBits;
  AABB bounds;
  GeneratorTree() {
  } // An empty tree initializes only its searchable fields and bounds.
};
struct LeafMap {
  int firstTreeAndFlags;
  unsigned dataOffset;
  int bitWidth, rowStride;
};
struct SerializedTreeData {
  unsigned nodesAndFlags, nodesOffset, mapOffset;
  int planeCount;
  unsigned planeOffset;
  int size() const { return nodesAndFlags >> 5; }
  const unsigned *planes(const void *base) const {
    return !planeOffset ? 0
                        : reinterpret_cast<const unsigned *>(
                              static_cast<const char *>(base) + planeOffset);
  }
  DataArray nodes(const void *base) const {
    int count = size();
    int lutBytes = KDTree::getLUTSize(count);
    return DataArray(base, nodesOffset, sizeof(unsigned),
                     ((2 * count + 31) >> 5) + lutBytes / 4);
  }
};
struct Tome {
  char header[0x2c];
  SerializedTreeData tree;
  char portalData[0x64];
  unsigned leafMapOffset, faceTreeOffset;
  template <class T> const T *data(unsigned offset) const {
    const T *result = 0;
    if (offset)
      result = reinterpret_cast<const T *>(
          reinterpret_cast<const char *>(this) + offset);
    return result;
  }
};
struct Tile {
  const AABB *bounds;
  int node, leaf, flags;
  unsigned faceMask;
  char tileData[24];
};
struct Cell {
  int owner;
  char cellData[28];
};
extern const unsigned DAT_1430a0918[];
class RuntimeTomeGenerator {
public:
  // The caller passes uninitialized result storage before the tile index.
  AABB FUN_1428ec220(int);
  GeneratorTree FUN_1428ecc40(int tile, int face);
  char state[0x58];
  const Tome **tomes;
  char tomeData[0x10];
  Tile *tiles;
  int capacity, numTiles;
  char tileState[0x94];
  bool missingTree;
  KDTree externalTree;
  char treeState[0x118];
  Cell *cells;
};
} // namespace Umbra
extern int FUN_1428e3630(const Umbra::KDTree *, int);

static inline unsigned popCount(unsigned bits) {
  bits -= (bits >> 1) & 0x55555555;
  bits = (bits & 0x33333333) + ((bits >> 2) & 0x33333333);
  bits = (bits + (bits >> 4)) & 0x0f0f0f0f;
  bits += bits >> 8;
  return (bits + (bits >> 16)) & 63;
}

Umbra::GeneratorTree Umbra::RuntimeTomeGenerator::FUN_1428ecc40(int tile,
                                                                int face) {
  if (tile >= numTiles) {
    GeneratorTree result;
    result.tree = externalTree;
    result.mapping = MappedData(DataArray::words(DAT_1430a0918, -1));
    result.leafBits = 1;
    result.bounds = FUN_1428ec220(tile);
    return result;
  }
  const Tome *tome = tomes[cells[tiles[tile].node].owner];
  const LeafMap *maps = tome->data<LeafMap>(tome->leafMapOffset);
  const SerializedTreeData *faceTrees =
      tome->data<SerializedTreeData>(tome->faceTreeOffset);
  if (maps && tiles[tile].faceMask) {
    const SerializedTreeData &root = tome->tree;
    DataArray planes(tome, root.planeOffset, sizeof(unsigned), root.size());
    KDTree tree(root.size(), root.nodes(tome).words(), planes);
    int leaf = tiles[tile].leaf;
    leaf -= FUN_1428e3630(&tree, leaf);
    unsigned skipped =
        popCount(((1u << (face + 1)) - 1) & ~tiles[tile].faceMask);
    const SerializedTreeData &desc =
        faceTrees[(maps[leaf].firstTreeAndFlags >> 3) - int(skipped) + face];
    DataArray splits = DataArray::words(desc.planes(tome), desc.planeCount);
    KDTree subtree(desc.size(), desc.nodes(tome).words(), splits);
    GeneratorTree result;
    result.tree = subtree;
    result.mapping =
        MappedData(DataArray(tome, desc.mapOffset, sizeof(unsigned), -1));
    result.leafBits = desc.nodesAndFlags & 31;
    result.bounds = *tiles[tile].bounds;
    return result;
  }
  missingTree = true;
  return GeneratorTree();
}
}   // namespace f4m_1428ecc40
