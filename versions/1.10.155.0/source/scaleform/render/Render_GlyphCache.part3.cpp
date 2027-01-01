#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x1424395d0
// Scaleform::Render::GlyphCache::getGlyphBounds   render_glyphcache.cpp:837
namespace f4m_1424395e0 {
namespace Scaleform {
namespace Render {
struct ShapePosInfo {
  unsigned Pos;
  int StartX, StartY, LastX, LastY;
  unsigned FillBase, StrokeBase, NumFillBits, NumStrokeBits, Fill0, Fill1,
      Stroke;
  float Sfactor;
  bool Initialized;
  explicit ShapePosInfo(unsigned pos)
      : Pos(pos), StartX(0), StartY(0), LastX(0), LastY(0), FillBase(0),
        StrokeBase(0), NumFillBits(0), NumStrokeBits(0), Fill0(0), Fill1(0),
        Stroke(0), Sfactor(1.0f), Initialized(false) {}
};
class ShapeDataInterface {
public:
  struct Operations {
    void *destroy;
    bool (*IsEmpty)(const ShapeDataInterface *);
    void *styleMethods[4];
    unsigned (*GetStartingPos)(const ShapeDataInterface *);
    void *rewind;
    int (*ReadPathInfo)(const ShapeDataInterface *, ShapePosInfo *, float *,
                        unsigned *);
    int (*ReadEdge)(const ShapeDataInterface *, ShapePosInfo *, float *);
    void (*SkipPathData)(const ShapeDataInterface *, ShapePosInfo *);
  } *methods;
};
struct Rect {
  union {
    struct {
      float x1, y1, x2, y2;
    };
    __m128 vector;
  };
  void SetEmpty() { vector = _mm_set_ps(-1e30f, -1e30f, 1e30f, 1e30f); }
  bool IsEmpty() const { return x1 >= x2 || y1 >= y2; }
  void Set(const Rect &b) {
    x1 = b.x1;
    y1 = b.y1;
    x2 = b.x2;
    y2 = b.y2;
  }
};
struct Font {
  struct Ops {
    void *other[7];
    Rect &(*GetGlyphBounds)(Font *, unsigned, Rect *);
  } *ops;
};
struct FontCacheHandle {
  void *links[2];
  void *pManager;
  Font *pFont;
};
struct VectorGlyphShape {
  char cacheEntry[56];
  FontCacheHandle *pFont;
  unsigned short GlyphIndex;
  unsigned char HintedVectorSize;
  char rasterKeyAndShape[29];
  Rect Bounds;
  void fontBounds() {
    pFont->pFont->ops->GetGlyphBounds(pFont->pFont, GlyphIndex, &Bounds);
  }
};
struct __declspec(align(16)) Matrix {
  float M[2][4];
};
extern void Scaleform_Render_ExpandBoundsToPath(const ShapeDataInterface &, const Matrix &,
                          ShapePosInfo *, float *, Rect *);
class GlyphCache {
  void getGlyphBounds(VectorGlyphShape *, const ShapeDataInterface *) const;
};
// src: PC_PDB_2019 0x1424395e0
void GlyphCache::getGlyphBounds(VectorGlyphShape *glyphShape,
                                const ShapeDataInterface *shapeData) const {
  if (!glyphShape->HintedVectorSize) {
    glyphShape->fontBounds();
    if (glyphShape->Bounds.IsEmpty() &&
        !shapeData->methods->IsEmpty(shapeData)) {
      Matrix trans = {1, 0, 0, 0, 0, 1, 0, 0};
      Rect bounds;
      bounds.SetEmpty();
      ShapePosInfo pos(shapeData->methods->GetStartingPos(shapeData));
      float coord[6];
      unsigned styles[3];
      while (shapeData->methods->ReadPathInfo(shapeData, &pos, coord, styles))
        Scaleform_Render_ExpandBoundsToPath(*shapeData, trans, &pos, coord, &bounds);
      glyphShape->Bounds.Set(bounds);
    }
  } else if (!shapeData->methods->IsEmpty(shapeData)) {
    Matrix trans = {1, 0, 0, 0, 0, 1, 0, 0};
    Rect bounds;
    bounds.SetEmpty();
    ShapePosInfo pos(shapeData->methods->GetStartingPos(shapeData));
    float coord[6];
    unsigned styles[3];
    while (shapeData->methods->ReadPathInfo(shapeData, &pos, coord, styles))
      Scaleform_Render_ExpandBoundsToPath(*shapeData, trans, &pos, coord, &bounds);
    glyphShape->Bounds.Set(bounds);
  } else
    glyphShape->fontBounds();
}
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1424395e0

// @f4 0x142439e20
// Scaleform::Render::GlyphCache::isOuterContourCW   render_glyphcache.cpp:859
namespace f4m_142439e30 {
namespace Scaleform {
namespace Render {
struct ShapePosInfo {
  unsigned Pos;
  int StartX, StartY, LastX, LastY;
  unsigned FillBase, StrokeBase, NumFillBits, NumStrokeBits, Fill0, Fill1,
      Stroke;
  float Sfactor;
  bool Initialized;
  explicit ShapePosInfo(unsigned pos)
      : Pos(pos), StartX(0), StartY(0), LastX(0), LastY(0), FillBase(0),
        StrokeBase(0), NumFillBits(0), NumStrokeBits(0), Fill0(0), Fill1(0),
        Stroke(0), Sfactor(1.0f), Initialized(false) {}
};
class ShapeDataInterface {
public:
  struct Operations {
    void *styleMethods[6];
    unsigned (*GetStartingPos)(const ShapeDataInterface *);
    void *rewind;
    int (*ReadPathInfo)(const ShapeDataInterface *, ShapePosInfo *, float *,
                        unsigned *);
    int (*ReadEdge)(const ShapeDataInterface *, ShapePosInfo *, float *);
    void (*SkipPathData)(const ShapeDataInterface *, ShapePosInfo *);
  } *methods;
};
class GlyphCache {
  bool isOuterContourCW(const ShapeDataInterface *shape) const;
};
// src: PC_PDB_2019 0x142439e30
bool GlyphCache::isOuterContourCW(const ShapeDataInterface *shape) const {
  bool clockwise = true;
  float x1 = 1e10f, y1 = 1e10f, x2 = -1e10f, y2 = -1e10f;
  float outerX1 = x1, outerY1 = y1, outerX2 = x2, outerY2 = y2;
  ShapePosInfo srcPos(shape->methods->GetStartingPos(shape));
  bool first = true;
  float coord[6];
  unsigned styles[3];
  while (int path =
             shape->methods->ReadPathInfo(shape, &srcPos, coord, styles)) {
    if (!first && path == 2)
      break;
    first = false;
    if (styles[0] != styles[1]) {
      float startX = coord[0], startY = coord[1], x = startX, y = startY,
            area = 0;
      while (int edge = shape->methods->ReadEdge(shape, &srcPos, coord)) {
        if (coord[0] < x1)
          x1 = coord[0];
        if (coord[1] < y1)
          y1 = coord[1];
        if (coord[0] > x2)
          x2 = coord[0];
        if (coord[1] > y2)
          y2 = coord[1];
        area += x * coord[1] - y * coord[0];
        x = coord[0];
        y = coord[1];
        if (edge == 2) {
          if (coord[2] < x1)
            x1 = coord[2];
          if (coord[3] < y1)
            y1 = coord[3];
          if (coord[2] > x2)
            x2 = coord[2];
          if (coord[3] > y2)
            y2 = coord[3];
          area += x * coord[3] - y * coord[2];
          x = coord[2];
          y = coord[3];
        }
      }
      if (x != startX || y != startY) {
        if (startX < x1)
          x1 = startX;
        if (startY < y1)
          y1 = startY;
        if (startX > x2)
          x2 = startX;
        if (startY > y2)
          y2 = startY;
        area += x * startY - y * startX;
      }
      if (x1 < outerX1 || y1 < outerY1 || x2 > outerX2 || y2 > outerY2) {
        outerX1 = x1;
        outerY1 = y1;
        outerX2 = x2;
        outerY2 = y2;
        clockwise = area > 0;
      }
    } else
      shape->methods->SkipPathData(shape, &srcPos);
  }
  return clockwise;
}
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142439e30
