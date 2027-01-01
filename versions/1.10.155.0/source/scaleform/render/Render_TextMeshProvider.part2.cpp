#include "f4_common.h"
#include <math.h>

// @f4 0x1424688f0
// Scaleform::Alg::QuickSortSliced<Scaleform::Render::ArrayPaged<Scaleform::Render::TmpTextMeshEntry,6,4>,Scaleform::Render::TextMeshProvider::CmpEntries>   sf_alg.h:171
namespace f4m_142468900 {
namespace Scaleform {
namespace Alg {

struct TmpTextMeshEntry_142468900 {
    uint16_t unk00;
    uint16_t unk02;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

template <class T, int PageSh>
struct ArrayPaged_142468900 {
    enum {
        PageShift = PageSh,
        PageSize = 1 << PageShift,
        PageMask = PageSize - 1
    };
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    T** Pages;

    T& operator[](size_t i) {
        return Pages[i >> PageShift][i & PageMask];
    }
};

struct CmpEntries_142468900 {
    bool operator()(const TmpTextMeshEntry_142468900& a, const TmpTextMeshEntry_142468900& b) const {
        if (a.unk00 != b.unk00) return a.unk00 < b.unk00;
        if (a.unk10 != b.unk10) return a.unk10 < b.unk10;
        return a.unk04 < b.unk04;
    }
};

template <class T>
static __forceinline void Swap(T& a, T& b) {
    T temp = a;
    a = b;
    b = temp;
}

// src: PC_PDB_2019 0x142468900
void QuickSortSliced_142468900(
    ArrayPaged_142468900<TmpTextMeshEntry_142468900, 6>& arr,
    size_t start,
    size_t end,
    CmpEntries_142468900 less) {
    enum {
        Threshold = 9
    };

    if (end - start < 2) {
        return;
    }

    intptr_t stack[80];
    intptr_t* top = stack;
    intptr_t base = static_cast<intptr_t>(start);
    intptr_t limit = static_cast<intptr_t>(end);

    for (;;) {
        intptr_t len = limit - base;
        intptr_t i;
        intptr_t j;
        intptr_t pivot;

        if (len > Threshold) {
            pivot = base + len / 2;
            Swap(arr[base], arr[pivot]);

            i = base + 1;
            j = limit - 1;

            if (less(arr[j], arr[i])) {
                Swap(arr[j], arr[i]);
            }
            if (less(arr[base], arr[i])) {
                Swap(arr[base], arr[i]);
            }
            if (less(arr[j], arr[base])) {
                Swap(arr[j], arr[base]);
            }

            for (;;) {
                do {
                    i++;
                } while (less(arr[i], arr[base]));
                do {
                    j--;
                } while (less(arr[base], arr[j]));

                if (i > j) {
                    break;
                }

                Swap(arr[i], arr[j]);
            }

            Swap(arr[base], arr[j]);

            if (j - base > limit - i) {
                top[0] = base;
                top[1] = j;
                base = i;
            } else {
                top[0] = i;
                top[1] = limit;
                limit = j;
            }
            top += 2;
        } else {
            j = base;
            i = j + 1;

            for (; i < limit; j = i, i++) {
                for (; less(arr[j + 1], arr[j]); j--) {
                    Swap(arr[j + 1], arr[j]);
                    if (j == base) {
                        break;
                    }
                }
            }
            if (top > stack) {
                top -= 2;
                base = top[0];
                limit = top[1];
            } else {
                break;
            }
        }
    }
}

}  // namespace Alg
}  // namespace Scaleform
}   // namespace f4m_142468900

// @f4 0x14246ffb0
// Scaleform::Render::TextMeshProvider::generateNullVectorMesh   render_textmeshprovider.cpp:1177
namespace f4m_14246ffc0 {
namespace Scaleform {
namespace Render {

struct VertexFormat;

template <class T> class Matrix2x4 {
    T M[2][4];
};

extern "C" const VertexFormat Render_VertexXY16iCF32_Format;
extern "C" const Matrix2x4<float> Render_Matrix2x4_Identity;

struct VectorVertex {
    int16_t X, Y;
    uint32_t Color;
    uint16_t Factors;
};

class VertexOutput {
public:
    struct Fill {
        unsigned VertexCount, IndexCount;
        const VertexFormat* pFormat;
        const void* pFillData;
        const void* pMeshData;
    };

    virtual ~VertexOutput();
    virtual bool BeginOutput(const Fill* fills, unsigned fillCount, const Matrix2x4<float>& vertexMatrix);
    virtual void EndOutput();
    virtual void SetVertices(unsigned fillIndex, unsigned offset, void* vertices, unsigned count);
    virtual void SetIndices(unsigned fillIndex, unsigned offset, uint16_t* indices, unsigned count);
};

class TextMeshProvider {
    bool generateNullVectorMesh(VertexOutput* output);
};

// src: PC_PDB_2019 0x14246ffc0
bool TextMeshProvider::generateNullVectorMesh(VertexOutput* output)
{
    VectorVertex vertex = {0, 0, 0, 0};
    uint16_t indices[3];
    indices[0] = indices[1] = indices[2] = 0;
    VertexOutput::Fill fill = {1, 3, &Render_VertexXY16iCF32_Format, nullptr, nullptr};
    if (!output->BeginOutput(&fill, 1, Render_Matrix2x4_Identity))
        return false;
    output->SetVertices(0, 0, &vertex, 1);
    output->SetIndices(0, 0, indices, 3);
    output->EndOutput();
    return true;
}

}
}
}   // namespace f4m_14246ffc0

// @f4 0x142470090
// Scaleform::Render::VectorGlyphShape::generateNullVectorMesh   render_textmeshprovider.cpp:100
namespace f4m_1424700a0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

namespace Scaleform {
namespace Render {

struct VertexFormat;

template <class T> class Matrix2x4 {
    T M[2][4];
};

extern "C" const VertexFormat Render_VertexXY16iCF32_Format;
extern "C" const Matrix2x4<float> Render_Matrix2x4_Identity;

struct VectorVertex {
    int16_t X, Y;
    uint32_t Color;
    uint16_t Factors;
};

class VertexOutput {
public:
    struct Fill {
        unsigned VertexCount, IndexCount;
        const VertexFormat* pFormat;
        const void* pFillData;
        const void* pMeshData;
    };

    virtual ~VertexOutput();
    virtual bool BeginOutput(const Fill* fills, unsigned fillCount, const Matrix2x4<float>& vertexMatrix);
    virtual void EndOutput();
    virtual void SetVertices(unsigned fillIndex, unsigned offset, void* vertices, unsigned count);
    virtual void SetIndices(unsigned fillIndex, unsigned offset, uint16_t* indices, unsigned count);
};

class TextMeshProvider {
    bool generateNullVectorMesh_1424700a0(VertexOutput* output);
};

// src: PC_PDB_2019 0x1424700a0
bool TextMeshProvider::generateNullVectorMesh_1424700a0(VertexOutput* output)
{
    VectorVertex vertex = {0, 0, 0, 0};
    uint16_t indices[3];
    indices[0] = indices[1] = indices[2] = 0;
    VertexOutput::Fill fill = {1, 3, &Render_VertexXY16iCF32_Format, nullptr, nullptr};
    if (!output->BeginOutput(&fill, 1, Render_Matrix2x4_Identity))
        return false;
    output->SetVertices(0, 0, &vertex, 1);
    output->SetIndices(0, 0, indices, 3);
    output->EndOutput();
    return true;
}

}
}
}   // namespace f4m_1424700a0

// @f4 0x142471fa0
// Scaleform::Render::TextMeshProvider::setMeshData   render_textmeshprovider.cpp:493
namespace f4m_142471fb0 {
extern const unsigned char Scaleform_Render_Factors[4];
namespace Scaleform {
namespace Render {
struct TessMesh {
  unsigned fields[8];
};
struct TessVertex {
  float x, y;
  unsigned index;
  unsigned short styles[2], flags, mesh;
};
struct MeshVertex {
  short x, y;
  unsigned color;
  unsigned char factor, weight;
};
class TessBase {
public:
  virtual void Slot0();
  virtual void Slot1();
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual void Slot8();
  virtual void Slot9();
  virtual void Slot10();
  virtual void Slot11();

  virtual unsigned GetMeshTriangleCount(unsigned) const;
  virtual void GetMesh(unsigned, TessMesh *);
  virtual unsigned GetVertices(TessMesh *, TessVertex *, unsigned);
  virtual void GetTrianglesI16(unsigned, unsigned short *, unsigned, unsigned);
};
class VertexOutput {
public:
  virtual ~VertexOutput();
  virtual void BeginOutput();
  virtual void EndOutput();
  virtual void SetVertices(unsigned, unsigned, const void *, unsigned);
  virtual void SetIndices(unsigned, unsigned, const unsigned short *, unsigned);
};
class TextMeshProvider {
public:
  struct VertexCountType {
    unsigned vertices, triangles;
  };
  void setMeshData(TessBase *, VertexOutput *, const unsigned long *,
                   VertexCountType &);
};
// src: PC_PDB_2019 0x142471fb0
void TextMeshProvider::setMeshData(TessBase *tess, VertexOutput *verOut,
                                   const unsigned long *colors,
                                   VertexCountType &verCount) {
  TessMesh mesh;
  TessVertex vertices[64];
  MeshVertex output[64];
  unsigned short indices[64 * 3];
  tess->GetMesh(0, &mesh);
  unsigned count;
  while ((count = tess->GetVertices(&mesh, vertices, 64)) != 0) {
    for (unsigned i = 0; i < count; ++i) {
      const TessVertex &v = vertices[i];
      MeshVertex &out = output[i];
      out.x = (short)floorf(v.x < 0 ? v.x - 0.5f : v.x + 0.5f);
      out.y = (short)floorf(v.y < 0 ? v.y - 0.5f : v.y + 0.5f);
      if (v.flags & 16)
        out.color = ((colors[v.styles[0] - 1] | colors[v.styles[1] - 1]) >> 1) &
                    0x7f7f7f7f;
      else
        out.color = colors[v.styles[(v.flags >> 5) & 1] - 1];
      out.factor = Scaleform_Render_Factors[v.flags & 3];
      out.weight = Scaleform_Render_Factors[(v.flags >> 2) & 3];
    }
    verOut->SetVertices(0, verCount.vertices, output, count);
    verCount.vertices += count;
  }
  unsigned i = 0;
  unsigned total = tess->GetMeshTriangleCount(0);
  while (i < total) {
    unsigned n = 64;
    if (i + n > total)
      n = total - i;
    if (!n)
      break;
    tess->GetTrianglesI16(0, indices, i, n);
    verOut->SetIndices(0, verCount.triangles * 3, indices, n * 3);
    verCount.triangles += n;
    i += n;
  }
}
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142471fb0
