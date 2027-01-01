#include "f4_common.h"
#include <algorithm>


// 1.10.163: 0x1428ad130
namespace f4m_1428ad130 {
extern const float DAT_142c48d68;
extern const float DAT_142c4b1f4;

namespace Umbra {
class Vector3 {
  public:
    float v[3];
    Vector3(float a, float b, float c) {
        v[0] = a;
        v[1] = b;
        v[2] = c;
    }
};

struct PortalTome;
struct VertexOffset {
    unsigned bytes;

    const Vector3 *resolve(const PortalTome *tome) const {
        return reinterpret_cast<const Vector3 *>(reinterpret_cast<const char *>(tome) + bytes);
    }
};

struct PortalTome {
    unsigned version, checksum, byteSize, metadata[2];
    Vector3 minimum, maximum;
    unsigned spatialIndex[17];
    VertexOffset gateVertices;
};

struct PortalGeometry {
    const PortalTome *tome;
    int targetCluster, numGates;
    Vector3 cachedMin, cachedMax;
    Vector3 center, boundMin, boundMax;
    int numVertices, firstVertex;
    int gateIndices[16];
    bool userPortal;
};

static inline const float &smaller(const float &a, const float &b) { return a <= b ? a : b; }
static inline const float &larger(const float &a, const float &b) { return a >= b ? a : b; }

struct PortalBounds {
    Vector3 low, high;
    void include(Vector3 point) {
        low = Vector3(smaller(low.v[0], point.v[0]), smaller(low.v[1], point.v[1]),
                      smaller(low.v[2], point.v[2]));
        high = Vector3(larger(high.v[0], point.v[0]), larger(high.v[1], point.v[1]),
                       larger(high.v[2], point.v[2]));
    }
};

static inline const PortalGeometry *geometryFor(const void *handle) {
    if (!handle)
        return 0;
    return reinterpret_cast<const PortalGeometry *>((reinterpret_cast<uintptr_t>(handle) + 7) &
                                                    ~uintptr_t(7));
}

class PortalInfo {
    unsigned char m_mem[160];

  public:
    void getAABB(Vector3 &minimum, Vector3 &maximum) const;
};

// src: PDB 1.10.155
void PortalInfo::getAABB(Vector3 &minimum, Vector3 &maximum) const {
    const PortalGeometry *geometry = geometryFor(m_mem);
    if (geometry->userPortal) {
        PortalBounds bounds = {Vector3(DAT_142c48d68, DAT_142c48d68, DAT_142c48d68),
                               Vector3(DAT_142c4b1f4, DAT_142c4b1f4, DAT_142c4b1f4)};
        const int count = geometry->numVertices;
        const VertexOffset offset = geometry->tome->gateVertices;
        for (int i = 0; i < count; ++i) {
            const int index = geometry->firstVertex + i;
            const Vector3 *vertices = offset.resolve(geometry->tome);
            bounds.include(vertices[index]);
        }
        minimum = bounds.low;
        maximum = bounds.high;
    } else {
        minimum = geometry->cachedMin;
        maximum = geometry->cachedMax;
    }
}
} // namespace Umbra
}   // namespace f4m_1428ad130
