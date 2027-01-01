#include "f4_common.h"
#include <cstdint>
#include "hkPlanarPrelude.h"

// @f4 0x141feec60
// hkndPlanarSimplificationImpl::Simplifier::execute   hkcdplanargeometrysimplifier.cpp:179
namespace f4m_141feec70 {
class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometryPlanesCollection;
class hkcdPlanarEntity : public hkReferencedObject {
  hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;
};
class hkcdVertexGeometry : public hkcdPlanarEntity {
public:
  typedef hkHandle<unsigned, 0, struct VPolygonIdDiscriminant> VPolygonId;
  struct VPolygon {
    unsigned m_materialId, m_userData;
  };
  struct Edge;
  struct VPolygonCollection : public hkReferencedObject {
    hkArray<unsigned> m_storage;

    struct Block {
      unsigned previousBlock, nextBlock, size;
      bool isFree() const { return previousBlock >> 31; }
    };
    const Block *blockAt(unsigned address) const {
      return reinterpret_cast<const Block *>(&m_storage[int(address)]);
    }
    const VPolygon &accessPolygon(VPolygonId polygon) const {
      return *reinterpret_cast<const VPolygon *>(&m_storage[polygon.value()]);
    }
    VPolygonId getNextPolygonId(VPolygonId polygon) const {
      return VPolygonId(next(polygon.valueUnchecked()));
    }
    unsigned next(unsigned address) const {
      const unsigned limit = m_storage.getSize() - 4;
      do {
        const Block *block = blockAt(address);
        if (!block->isFree()) {
          while (!(m_storage[address++] & 0x40000000u)) {
          }
        } else {
          address += block->size;
        }
      } while (address < limit && blockAt(address)->isFree());
      return address < limit ? address : 0;
    }
  };
  struct Vertex;
  struct Line;
  hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
  hkArray<Vertex> m_vertices;
  hkArray<Line> m_lines;
  hkArray<Edge> m_edges;
  VPolygonCollection m_polys;
};

class hkcdPlanarGeometry;
namespace hkndPlanarSimplificationImpl {
struct PolyMtlPair {
  unsigned m_materialId;
  hkcdVertexGeometry::VPolygonId m_polygonId;
};
class Simplifier {
  hkcdPlanarGeometry &m_planarGeom;
  const hkcdVertexGeometry &m_vertexGeom;

public:
  void execute();
};
} // namespace hkndPlanarSimplificationImpl
using namespace hkndPlanarSimplificationImpl;
extern bool hkndPlanarSimplificationImpl_PolyMtlPair_less(const PolyMtlPair &, const PolyMtlPair &);
extern void hkAlgorithm_quickSortRecursive(PolyMtlPair *, int, int,
                          bool (*)(const PolyMtlPair &, const PolyMtlPair &));
extern void hkndPlanarSimplificationImpl_Simplifier_simplifyCoplanar(Simplifier *, const PolyMtlPair *, int, unsigned);
// src: PC_PDB_2019 0x141feec70
void Simplifier::execute() {
  typedef hkcdVertexGeometry::VPolygonId PolygonId;
  const hkcdVertexGeometry &geom = m_vertexGeom;
  const hkcdVertexGeometry::VPolygonCollection &polys = geom.m_polys;
  hkArray<PolyMtlPair> pairs;
  for (PolygonId id = polys.getNextPolygonId(PolygonId(0)); id.isValid();
       id = polys.getNextPolygonId(id)) {
    const hkcdVertexGeometry::VPolygon &polygon = polys.accessPolygon(id);
    PolyMtlPair &pair = pairs.expandOne();
    pair.m_materialId = polygon.m_materialId & 0x1fffffffu;
    pair.m_polygonId = id;
  }
  int count = pairs.getSize();
  if (count > 1)
    hkAlgorithm_quickSortRecursive(pairs.begin(), 0, count - 1, hkndPlanarSimplificationImpl_PolyMtlPair_less);
  PolyMtlPair &sentinel = pairs.expandOne();
  sentinel.m_materialId = ~0u;
  sentinel.m_polygonId = PolygonId(0);
  int start = 0;
  unsigned material = ~0u;
  for (int i = 0; i <= count; ++i) {
    const PolyMtlPair &pair = pairs[i];
    if (material != pair.m_materialId) {
      hkndPlanarSimplificationImpl_Simplifier_simplifyCoplanar(this, &pairs[start], i - start, material);
      material = pair.m_materialId;
      start = i;
    }
  }
}
}   // namespace f4m_141feec70

