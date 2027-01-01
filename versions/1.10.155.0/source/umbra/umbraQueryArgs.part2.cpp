#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x1428fd920
// ??$isPixelAARectVisible@$00@ImpOcclusionBuffer@Umbra@@AEBA_NAEBVVector2i@1@0M@Z
namespace f4m_1428fd930 {
namespace Umbra {
class Vector2i {
public:
  int x, y;
};
template <class T> inline const T &maximum(const T &a, const T &b) {
  return a > b ? a : b;
}
template <class T> inline const T &minimum(const T &a, const T &b) {
  return a < b ? a : b;
}
extern const unsigned DAT_1430a0e08[4], DAT_1430a0e18[4], DAT_1430a0e28[4],
    DAT_1430a0e38[4];
extern const unsigned DAT_1430a0dc8[4], DAT_1430a0dd8[4], DAT_1430a0de8[4],
    DAT_1430a0df8[4];
typedef void (*IndexCallback)(void *);
extern void DepthBuffer_CachedBlockRow_ctor(void *);
extern void DepthBuffer_CachedBlockRow_dtor(void *);
extern void eh_vector_constructor_iterator(void *, size_t, int, IndexCallback, IndexCallback);
extern void eh_vector_destructor_iterator(void *, size_t, int, IndexCallback);

namespace DepthBuffer_CachedBlockRow_ctor_2 {
struct Base {
  void *buffer;
  struct Entry {
    int depth, index;
  } *entry;
  int previous;
  Base();
};
} // namespace DepthBuffer_CachedBlockRow_ctor_2
namespace DepthBuffer_CachedBlockRow_dtor_2 {
struct SavedIndex : public DepthBuffer_CachedBlockRow_ctor_2::Base {
  using DepthBuffer_CachedBlockRow_ctor_2::Base::Base;
  ~SavedIndex();
};
} // namespace DepthBuffer_CachedBlockRow_dtor_2
struct DepthBufferAccess {
  typedef DepthBuffer_CachedBlockRow_dtor_2::SavedIndex SavedIndex;
  const void *context;
  const __m128 *buffer;
  float maxDepth;
  bool writable;
  SavedIndex entries[2];
  DepthBufferAccess() : context(0), buffer(0), maxDepth(1.0f) {
    // Q14: Keep the constructor cleanup path explicit without changing the normal body.
    if (false)
      eh_vector_constructor_iterator(entries, sizeof(SavedIndex), 2, DepthBuffer_CachedBlockRow_ctor,
                    DepthBuffer_CachedBlockRow_dtor);
    entries[0].buffer = 0;
  }
  void bind(const __m128 *data) {
    buffer = data;
    writable = false;
  }
  ~DepthBufferAccess() {
    // Q14: Keep the destructor cleanup path explicit without changing the normal body.
    if (false)
      eh_vector_destructor_iterator(entries, sizeof(SavedIndex), 2, DepthBuffer_CachedBlockRow_dtor);
  }
};
struct DepthIterator {
  const char *row;
  const char *endRow;
  const __m128 *tile;
  int offset;
  int tilesMinusOne, left;
  DepthIterator(const DepthBufferAccess &access, int x, int y, int right,
                int bottom) {
    bottom -= y;
    row = reinterpret_cast<const char *>(access.buffer) + y * 1024;
    endRow = row + bottom * 1024;
    offset = x * 64;
    tilesMinusOne = right - x;
    left = --tilesMinusOne;
  }
  const __m128 *first(ptrdiff_t firstTile) const {
    return reinterpret_cast<const __m128 *>(row + firstTile);
  }
  bool done() const { return left == 0 && row >= endRow; }
  void advance(ptrdiff_t firstTile) {
    if (!left) {
      row += 1024;
      if (row < endRow) {
        tile = first(firstTile);
        left = tilesMinusOne;
      }
    } else {
      tile += 4;
      --left;
    }
  }
};
class ImpOcclusionBuffer {
public:
  char cameraAndBounds[0x5a0];
  __m128 m_depth[16 * 16 * 4];

private:
  template <int All>
  bool isPixelAARectVisible(const Vector2i &, const Vector2i &, float) const;
};
// src: reasoned from the four-row depth test and the mask tables
template <int All>
bool ImpOcclusionBuffer::isPixelAARectVisible(const Vector2i &minimumPixel,
                                              const Vector2i &maximumPixel,
                                              float depth) const {
  int x0 = maximum(minimumPixel.x, 0), x1 = minimum(maximumPixel.x, 64);
  int y0 = maximum(minimumPixel.y, 0), y1 = minimum(maximumPixel.y, 64);
  if (x0 >= x1 || y0 >= y1)
    return false;
  int bx = x0 >> 2, ex = (x1 + 3) >> 2, by = y0 >> 2, ey = (y1 + 3) >> 2;

  const size_t leftIndex = x0 & 3;
  const unsigned leftBits = (All ? DAT_1430a0e08 : DAT_1430a0dc8)[leftIndex];
  __m128i left = _mm_set1_epi32(leftBits);
  const size_t rightIndex = x1 & 3;
  const unsigned rightBits = (All ? DAT_1430a0e18 : DAT_1430a0dd8)[rightIndex];
  __m128i right = _mm_set1_epi32(rightBits);

  const size_t topIndex = y0 & 3;
  __m128i top = _mm_set1_epi32((All ? DAT_1430a0e28 : DAT_1430a0de8)[topIndex]);
  const size_t bottomIndex = y1 & 3;
  __m128i bottom =
      _mm_set1_epi32((All ? DAT_1430a0e38 : DAT_1430a0df8)[bottomIndex]);

  DepthBufferAccess reader;
  reader.bind(m_depth);
  DepthIterator it(reader, bx, by, ex, ey);
  const ptrdiff_t firstTile = it.offset;
  it.tile = it.first(firstTile);
  int rowsRemaining = ey - by - 1;
  if (!rowsRemaining)
    top = _mm_and_si128(bottom, top);
  if (!it.tilesMinusOne)
    left = _mm_and_si128(right, left);
  __m128 target = _mm_set1_ps(depth);
  __m128i mask = _mm_and_si128(top, left);
  __m128 visible, occluded;
  occluded = visible = _mm_setzero_ps();
  // A single failing pixel settles the all-pixels test. The other mode
  // succeeds as soon as one covered pixel passes.
  while (!it.done()) {
    const __m128 *tile = it.tile;
    __m128i next = top;
    if (!it.left) {
      if (_mm_movemask_ps(_mm_or_ps(visible, occluded)))
        return !All;
      mask = _mm_and_si128(mask, right);
      top = --rowsRemaining == 0 ? bottom : _mm_set1_epi32(-1);
      next = _mm_and_si128(top, left);
    }
    const __m128i bits = _mm_set_epi32(8, 4, 2, 1);
    __m128i inactive0 = _mm_cmpeq_epi32(
        _mm_and_si128(_mm_slli_epi32(bits, 0), mask), _mm_setzero_si128());
    __m128 row0 = _mm_andnot_ps(_mm_castsi128_ps(inactive0),
                                All ? _mm_cmplt_ps(tile[0], target)
                                    : _mm_cmple_ps(target, tile[0]));
    __m128i inactive1 = _mm_cmpeq_epi32(
        _mm_and_si128(_mm_slli_epi32(bits, 4), mask), _mm_setzero_si128());
    __m128 row1 = _mm_andnot_ps(_mm_castsi128_ps(inactive1),
                                All ? _mm_cmplt_ps(tile[1], target)
                                    : _mm_cmple_ps(target, tile[1]));
    __m128i inactive2 = _mm_cmpeq_epi32(
        _mm_and_si128(_mm_slli_epi32(bits, 8), mask), _mm_setzero_si128());
    __m128 row2 = _mm_andnot_ps(_mm_castsi128_ps(inactive2),
                                All ? _mm_cmplt_ps(tile[2], target)
                                    : _mm_cmple_ps(target, tile[2]));
    __m128i inactive3 = _mm_cmpeq_epi32(
        _mm_and_si128(_mm_slli_epi32(bits, 12), mask), _mm_setzero_si128());
    __m128 row3 = _mm_andnot_ps(_mm_castsi128_ps(inactive3),
                                All ? _mm_cmplt_ps(tile[3], target)
                                    : _mm_cmple_ps(target, tile[3]));
    __m128 hits = _mm_or_ps(_mm_or_ps(_mm_or_ps(row0, row1), row2), row3);
    if (All)
      occluded = _mm_or_ps(occluded, hits);
    else
      visible = _mm_or_ps(visible, hits);
    mask = next;
    it.advance(firstTile);
  }
  if (_mm_movemask_ps(_mm_or_ps(visible, occluded)))
    return !All;
  return All != 0;
}
template bool ImpOcclusionBuffer::isPixelAARectVisible<1>(const Vector2i &,
                                                          const Vector2i &,
                                                          float) const;
} // namespace Umbra
}   // namespace f4m_1428fd930

// @f4 0x1428fdd00
// ??$isPixelAARectVisible@$0A@@ImpOcclusionBuffer@Umbra@@AEBA_NAEBVVector2i@1@0M@Z
namespace f4m_1428fdd10 {
namespace Umbra {
class Vector2i {
public:
  int x, y;
};
template <class T> inline const T &maximum(const T &a, const T &b) {
  return a > b ? a : b;
}
template <class T> inline const T &minimum(const T &a, const T &b) {
  return a < b ? a : b;
}
extern const unsigned DAT_1430a0e08[4], DAT_1430a0e18[4], DAT_1430a0e28[4],
    DAT_1430a0e38[4];
extern const unsigned DAT_1430a0dc8[4], DAT_1430a0dd8[4], DAT_1430a0de8[4],
    DAT_1430a0df8[4];
typedef void (*IndexCallback)(void *);
extern void DepthBuffer_CachedBlockRow_ctor(void *);
extern void DepthBuffer_CachedBlockRow_dtor(void *);
extern void eh_vector_constructor_iterator(void *, size_t, int, IndexCallback, IndexCallback);
extern void eh_vector_destructor_iterator(void *, size_t, int, IndexCallback);

namespace DepthBuffer_CachedBlockRow_ctor_2 {
struct Base {
  void *buffer;
  struct Entry {
    int depth, index;
  } *entry;
  int previous;
  Base();
};
} // namespace DepthBuffer_CachedBlockRow_ctor_2
namespace DepthBuffer_CachedBlockRow_dtor_2 {
struct SavedIndex : public DepthBuffer_CachedBlockRow_ctor_2::Base {
  using DepthBuffer_CachedBlockRow_ctor_2::Base::Base;
  ~SavedIndex();
};
} // namespace DepthBuffer_CachedBlockRow_dtor_2
struct DepthBufferAccess {
  typedef DepthBuffer_CachedBlockRow_dtor_2::SavedIndex SavedIndex;
  const void *context;
  const __m128 *buffer;
  float maxDepth;
  bool writable;
  SavedIndex entries[2];
  DepthBufferAccess() : context(0), buffer(0), maxDepth(1.0f) {
    // Q14: Keep the constructor cleanup path explicit without changing the normal body.
    if (false)
      eh_vector_constructor_iterator(entries, sizeof(SavedIndex), 2, DepthBuffer_CachedBlockRow_ctor,
                    DepthBuffer_CachedBlockRow_dtor);
    entries[0].buffer = 0;
  }
  void bind(const __m128 *data) {
    buffer = data;
    writable = false;
  }
  ~DepthBufferAccess() {
    // Q14: Keep the destructor cleanup path explicit without changing the normal body.
    if (false)
      eh_vector_destructor_iterator(entries, sizeof(SavedIndex), 2, DepthBuffer_CachedBlockRow_dtor);
  }
};
struct DepthIterator {
  const char *row;
  const char *endRow;
  const __m128 *tile;
  int offset;
  int tilesMinusOne, left;
  DepthIterator(const DepthBufferAccess &access, int x, int y, int right,
                int bottom) {
    bottom -= y;
    row = reinterpret_cast<const char *>(access.buffer) + y * 1024;
    endRow = row + bottom * 1024;
    offset = x * 64;
    tilesMinusOne = right - x;
    left = --tilesMinusOne;
  }
  const __m128 *first(ptrdiff_t firstTile) const {
    return reinterpret_cast<const __m128 *>(row + firstTile);
  }
  bool done() const { return left == 0 && row >= endRow; }
  void advance(ptrdiff_t firstTile) {
    if (!left) {
      row += 1024;
      if (row < endRow) {
        tile = first(firstTile);
        left = tilesMinusOne;
      }
    } else {
      tile += 4;
      --left;
    }
  }
};
class ImpOcclusionBuffer {
public:
  char cameraAndBounds[0x5a0];
  __m128 m_depth[16 * 16 * 4];

private:
  template <int All>
  bool isPixelAARectVisible(const Vector2i &, const Vector2i &, float) const;
};
// src: reasoned from the all-pixels variant at 0x1428fd930
template <int All>
bool ImpOcclusionBuffer::isPixelAARectVisible(const Vector2i &minimumPixel,
                                              const Vector2i &maximumPixel,
                                              float depth) const {
  int x0 = maximum(minimumPixel.x, 0), x1 = minimum(maximumPixel.x, 64);
  int y0 = maximum(minimumPixel.y, 0), y1 = minimum(maximumPixel.y, 64);
  if (x0 >= x1 || y0 >= y1)
    return false;
  int bx = x0 >> 2, ex = (x1 + 3) >> 2, by = y0 >> 2, ey = (y1 + 3) >> 2;

  const size_t leftIndex = x0 & 3;
  const unsigned leftBits = (All ? DAT_1430a0e08 : DAT_1430a0dc8)[leftIndex];
  __m128i left = _mm_set1_epi32(leftBits);
  const size_t rightIndex = x1 & 3;
  const unsigned rightBits = (All ? DAT_1430a0e18 : DAT_1430a0dd8)[rightIndex];
  __m128i right = _mm_set1_epi32(rightBits);

  const size_t topIndex = y0 & 3;
  __m128i top = _mm_set1_epi32((All ? DAT_1430a0e28 : DAT_1430a0de8)[topIndex]);
  const size_t bottomIndex = y1 & 3;
  __m128i bottom =
      _mm_set1_epi32((All ? DAT_1430a0e38 : DAT_1430a0df8)[bottomIndex]);

  DepthBufferAccess reader;
  reader.bind(m_depth);
  DepthIterator it(reader, bx, by, ex, ey);
  const ptrdiff_t firstTile = it.offset;
  it.tile = it.first(firstTile);
  int rowsRemaining = ey - by - 1;
  if (!rowsRemaining)
    top = _mm_and_si128(bottom, top);
  if (!it.tilesMinusOne)
    left = _mm_and_si128(right, left);
  __m128 target = _mm_set1_ps(depth);
  __m128i mask = _mm_and_si128(top, left);
  __m128 visible, occluded;
  visible = occluded = _mm_setzero_ps();
  // A single failing pixel settles the all-pixels test. The other mode
  // succeeds as soon as one covered pixel passes.
  while (!it.done()) {
    const __m128 *tile = it.tile;
    __m128i next = top;
    if (!it.left) {
      if (_mm_movemask_ps(_mm_or_ps(visible, occluded)))
        return !All;
      mask = _mm_and_si128(mask, right);
      top = --rowsRemaining == 0 ? bottom : _mm_set1_epi32(-1);
      next = _mm_and_si128(top, left);
    }
    const __m128i bits = _mm_set_epi32(8, 4, 2, 1);
    __m128i inactive0 = _mm_cmpeq_epi32(
        _mm_and_si128(_mm_slli_epi32(bits, 0), mask), _mm_setzero_si128());
    __m128 row0 = _mm_andnot_ps(_mm_castsi128_ps(inactive0),
                                All ? _mm_cmplt_ps(tile[0], target)
                                    : _mm_cmple_ps(target, tile[0]));
    __m128i inactive1 = _mm_cmpeq_epi32(
        _mm_and_si128(_mm_slli_epi32(bits, 4), mask), _mm_setzero_si128());
    __m128 row1 = _mm_andnot_ps(_mm_castsi128_ps(inactive1),
                                All ? _mm_cmplt_ps(tile[1], target)
                                    : _mm_cmple_ps(target, tile[1]));
    __m128i inactive2 = _mm_cmpeq_epi32(
        _mm_and_si128(_mm_slli_epi32(bits, 8), mask), _mm_setzero_si128());
    __m128 row2 = _mm_andnot_ps(_mm_castsi128_ps(inactive2),
                                All ? _mm_cmplt_ps(tile[2], target)
                                    : _mm_cmple_ps(target, tile[2]));
    __m128i inactive3 = _mm_cmpeq_epi32(
        _mm_and_si128(_mm_slli_epi32(bits, 12), mask), _mm_setzero_si128());
    __m128 row3 = _mm_andnot_ps(_mm_castsi128_ps(inactive3),
                                All ? _mm_cmplt_ps(tile[3], target)
                                    : _mm_cmple_ps(target, tile[3]));
    __m128 hits = _mm_or_ps(_mm_or_ps(_mm_or_ps(row0, row1), row2), row3);
    if (All)
      occluded = _mm_or_ps(occluded, hits);
    else
      visible = _mm_or_ps(visible, hits);
    mask = next;
    it.advance(firstTile);
  }
  if (_mm_movemask_ps(_mm_or_ps(visible, occluded)))
    return !All;
  return All != 0;
}
template bool ImpOcclusionBuffer::isPixelAARectVisible<0>(const Vector2i &,
                                                          const Vector2i &,
                                                          float) const;
} // namespace Umbra
}   // namespace f4m_1428fdd10

// @f4 0x1428fee20
// ?combine@ImpOcclusionBuffer@Umbra@@QEAAXAEBV12@@Z
namespace f4m_1428fee30 {
namespace Umbra {
template <class T> inline const T &maximum(const T &a, const T &b) {
  return a >= b ? a : b;
}
template <class T> inline const T &minimum(const T &a, const T &b) {
  return a <= b ? a : b;
}
typedef void (*IndexCallback)(void *);
extern void DepthBuffer_CachedBlockRow_ctor(void *);
extern void DepthBuffer_CachedBlockRow_dtor(void *);
extern void eh_vector_constructor_iterator(void *, size_t, int, IndexCallback, IndexCallback);
extern void eh_vector_destructor_iterator(void *, size_t, int, IndexCallback);

namespace DepthBuffer_CachedBlockRow_ctor_2 {
struct Base {
  void *buffer;
  struct Entry {
    int depth, index;
  } *entry;
  int previous;
  Base();
};
} // namespace DepthBuffer_CachedBlockRow_ctor_2
namespace DepthBuffer_CachedBlockRow_dtor_2 {
struct SavedIndex : public DepthBuffer_CachedBlockRow_ctor_2::Base {
  using DepthBuffer_CachedBlockRow_ctor_2::Base::Base;
  ~SavedIndex();
};
} // namespace DepthBuffer_CachedBlockRow_dtor_2
struct DepthBufferAccess {
  typedef DepthBuffer_CachedBlockRow_dtor_2::SavedIndex SavedIndex;
  const void *context;
  const __m128 *buffer;
  float maxDepth;
  bool writable;
  SavedIndex entries[2];
  DepthBufferAccess() : context(0), buffer(0), maxDepth(1.0f) {
    // Q14: Keep the constructor cleanup path explicit without changing the normal body.
    if (false)
      eh_vector_constructor_iterator(entries, sizeof(SavedIndex), 2, DepthBuffer_CachedBlockRow_ctor,
                    DepthBuffer_CachedBlockRow_dtor);
  }
  void reset() { entries[0].buffer = 0; }
  void bind(const __m128 *data) {
    buffer = data;
    writable = false;
  }
  ~DepthBufferAccess() {
    // Q14: Keep the cleanup path explicit without changing the normal body.
    if (false)
      eh_vector_destructor_iterator(entries, sizeof(SavedIndex), 2, DepthBuffer_CachedBlockRow_dtor);
  }
};
struct Rect {
  int left, top, right, bottom;
  Rect(const Rect &r)
      : left(r.left), top(r.top), right(r.right), bottom(r.bottom) {}
  void include(const Rect &other) {
    left = minimum(left, other.left);
    top = minimum(top, other.top);
    right = maximum(right, other.right);
    bottom = maximum(bottom, other.bottom);
  }
};
class ImpOcclusionBuffer;
extern void Umbra_Transformer_setScissor(ImpOcclusionBuffer *, const Rect &);

struct DepthIterator {
  char *row;
  char *endRow;
  __m128 *tile;
  int firstTile, tilesMinusOne, left;
  DepthIterator(const __m128 *data, int x, int y, int right, int bottom) {
    bottom -= y;
    char *start =
        reinterpret_cast<char *>(const_cast<__m128 *>(data)) + y * 1024;
    endRow = start + bottom * 1024;
    row = start;
    firstTile = x * 64;
    tilesMinusOne = (right - x) / 2 - 1;
    left = tilesMinusOne;
    tile = reinterpret_cast<__m128 *>(row + firstTile);
  }

  struct DepthQuad {
    __m128 depths;
    explicit DepthQuad(__m128 v) : depths(v) {}
    __m128 values() const { return depths; }
    void store(__m128 *out) const { *out = values(); }
    DepthQuad maximum(const DepthQuad &other) const {
      return DepthQuad(_mm_max_ps(values(), other.values()));
    }
  };
  // Each tile covers two adjacent four-by-four blocks.
  struct Block {
    __m128 values[4];
    __m128 *row(int y) { return values + y; }
  };
  __m128 *data() const { return tile; }
  Block *blocks() const { return reinterpret_cast<Block *>(data()); }
  template <int i> Block &block() const { return blocks()[i / 4]; }
  template <int i> __m128 *pixels() const { return block<i>().row(i % 4); }
  template <int i> DepthQuad load() const { return DepthQuad(*pixels<i>()); }
  template <int i> void store(const DepthQuad &q) const {
    q.store(pixels<i>());
  }
  template <int i> void merge(const DepthIterator &other) {
    store<i>(load<i>().maximum(other.load<i>()));
  }

  bool done() const { return left == 0 && row >= endRow; }
  void advance() {
    if (!left) {
      row += 1024;
      if (row < endRow) {
        tile = reinterpret_cast<__m128 *>(row + firstTile);
        left = tilesMinusOne;
      }
    } else {
      tile += 8;
      --left;
    }
  }
};

class ImpOcclusionBuffer {
  char camera[0x570];
  Rect m_scissor;
  char bufferState[16];
  void *m_buffer;
  int m_flags;
  float m_maxDepth;
  __m128 m_depth[16 * 16 * 4];

public:
  void combine(const ImpOcclusionBuffer &other);
};
// src: reasoned from the scissor and depth-buffer merge at 0x1428fee30
void ImpOcclusionBuffer::combine(const ImpOcclusionBuffer &other) {
  Rect source = other.m_scissor;
  if (other.m_maxDepth > m_maxDepth)
    m_maxDepth = other.m_maxDepth;
  Rect bounds = m_scissor;
  bounds.include(source);
  Umbra_Transformer_setScissor(this, bounds);
  if (m_buffer && other.m_buffer) {
    DepthBufferAccess dst;
    dst.reset();
    DepthBufferAccess src;
    src.reset();
    dst.bind(m_depth);
    src.bind(other.m_depth);
    int bottom = source.bottom >> 2, right = source.right >> 2;
    int top = source.top >> 2, left = source.left >> 2;
    DepthIterator target(dst.buffer, left, top, right, bottom);
    DepthIterator input(src.buffer, left, top, right, bottom);
    while (true) {
      if (target.done())
        return;
      target.merge<0>(input);
      target.merge<1>(input);
      target.merge<2>(input);
      target.merge<3>(input);
      target.merge<4>(input);
      target.merge<5>(input);
      target.merge<6>(input);
      target.merge<7>(input);
      target.advance();
      input.advance();
    }
  }
}
} // namespace Umbra
}   // namespace f4m_1428fee30

// @f4 0x1428ffde0
// ?getMaxDeviceZ@Transformer@Umbra@@QEBAMT__m128@@0@Z
namespace f4m_1428ffdf0 {
// Target: Umbra_Transformer_getMaxDeviceZ (151 bytes)

struct Vec4 {
    __m128 m_quad;
    void setSelect(const __m128& mask, const Vec4& t, const Vec4& f)
    {
        m_quad = _mm_or_ps(_mm_and_ps(mask, t.m_quad), _mm_andnot_ps(mask, f.m_quad));
    }
    __m128 dot4(const Vec4& o) const
    {
        const __m128 x2 = _mm_mul_ps(m_quad, o.m_quad);
        const __m128 sum0 = _mm_add_ps(_mm_shuffle_ps(x2, x2, _MM_SHUFFLE(1, 1, 1, 1)), _mm_shuffle_ps(x2, x2, _MM_SHUFFLE(0, 0, 0, 0)));
        const __m128 sum1 = _mm_shuffle_ps(x2, x2, _MM_SHUFFLE(2, 2, 2, 2));
        const __m128 sum2 = _mm_shuffle_ps(x2, x2, _MM_SHUFFLE(3, 3, 3, 3));
        return _mm_add_ps(_mm_add_ps(sum0, sum1), sum2);
    }
};

struct Obj {
    char pad0[0x20];
    Vec4 row0;
    Vec4 row1;
    char pad1[0x340 - 0x40];
    __m128 mask;
};

struct __declspec(align(16)) V2 { float x, y; };

float Umbra_Transformer_getMaxDeviceZ(Obj* self, const Vec4& a, const Vec4& b)
{
    Vec4 v;
    v.setSelect(self->mask, b, a);
    V2 r = { 0.0f, 0.0f };
    _mm_store_ps(&r.x, _mm_unpacklo_ps(self->row0.dot4(v), self->row1.dot4(v)));
    if (r.x <= 0.0f) return 0.0f;
    return r.x / r.y;
}
}   // namespace f4m_1428ffdf0
