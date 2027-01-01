#include "f4_common.h"
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x1419292b0
// hkDisplayConvex::hkDisplayConvex   hkdisplayconvex.cpp:13
namespace f4m_1419292c0 {
// addr: 0x1419292c0
// src: reasoned constructor sequence

extern void* DAT_142dd50d8[];
extern void* DAT_142dd5290[];
extern "C" const __m128 DAT_143828620;
extern "C" const __m128 DAT_143828630;
extern "C" const __m128 DAT_143828640;

struct DisplayConvex_1419292c0
{
    void* vtbl;
    int32_t f08;
    void* f10;
    char pad18[8];
    __m128 f20;
    __m128 f30;
    __m128 f40;
    __m128 f50;
    int32_t f60;
};

DisplayConvex_1419292c0* hkDisplayConvex_ctor(DisplayConvex_1419292c0* self, void* geom)
{
    self->f10 = 0;
    self->f08 = 0xffff0001;
    self->f60 = 6;
    self->vtbl = DAT_142dd50d8;
    __m128* p = &self->f20;
    p[0] = DAT_143828620;
    p[1] = DAT_143828630;
    p[2] = DAT_143828640;
    p[3] = _mm_setzero_ps();
    self->vtbl = DAT_142dd5290;
    self->f10 = geom;
    return self;
}
}   // namespace f4m_1419292c0

// @f4 0x141929310
// hkDisplayConvex::buildGeometry   hkdisplayconvex.cpp:19
namespace f4m_141929320 {
// src: PC_PDB_2019 (hkDisplayConvex), 112 bytes
class hkDisplayConvex {
public:
    virtual void buildGeometry();
};

// The base display object draws no geometry.
// src: PC_PDB_2019 0x141929320
void hkDisplayConvex::buildGeometry()
{
}
}   // namespace f4m_141929320

// @f4 0x141929320
// hkDisplayConvex::getWireframeGeometry   hkdisplayconvex.cpp:25
namespace f4m_141929330 {
class hkGeometry : public hkReferencedObject {
public:
  struct Triangle {
    int m_a, m_b, m_c, m_material;
  };
  hkArray<hkVector4f> m_vertices;
  hkArray<Triangle> m_triangles;
};
class hkDisplayGeometry : public hkReferencedObject {
protected:
  hkGeometry *m_geometry;
  hkTransformf m_transform;
  int m_type;
};
class hkDisplayConvex : public hkDisplayGeometry {
public:
  virtual void getWireframeGeometry(hkArrayBase<hkVector4f> &lines,
                                    hkMemoryAllocator &a);
};
// src: PC_PDB_2019 0x141929330
void hkDisplayConvex::getWireframeGeometry(hkArrayBase<hkVector4f> &lines,
                                           hkMemoryAllocator &a) {
  if (!m_geometry)
    return;
  for (int i = m_geometry->m_triangles.getSize() - 1; i >= 0; --i) {

    int va = m_geometry->m_triangles[i].m_a;
    int vb = m_geometry->m_triangles[i].m_b;
    int vc = m_geometry->m_triangles[i].m_c;
    lines._pushBack(a, m_geometry->m_vertices[va]);
    lines._pushBack(a, m_geometry->m_vertices[vb]);
    lines._pushBack(a, m_geometry->m_vertices[va]);
    lines._pushBack(a, m_geometry->m_vertices[vc]);
    lines._pushBack(a, m_geometry->m_vertices[vb]);
    lines._pushBack(a, m_geometry->m_vertices[vc]);
  }
}
}   // namespace f4m_141929330
