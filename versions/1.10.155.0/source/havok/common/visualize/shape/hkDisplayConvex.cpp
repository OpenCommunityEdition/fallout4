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

// @f4 0x141929540
// hkDisplayConvex::operator delete   hkdisplayconvex.h:17
namespace f4m_141929550 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkDisplayConvex_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141929550

// @f4 0x141929590
// hkDisplayConvex::`scalar deleting destructor'
namespace f4m_1419295a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkDisplayGeometry_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1419295a0(hkObj* self, uint32_t flags) {
    hkDisplayGeometry_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x70 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1419295a0
