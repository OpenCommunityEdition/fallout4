#include "f4_common.h"
#include <xmmintrin.h>
#include <algorithm>
#include <functional>
#include <emmintrin.h>


// 1.10.163: 0x142925500
namespace f4m_142925500 {
// The class names and method signature come from the 1.10.155 symbols.
// We named the fields, parameters, locals, helpers, DepthSpan, BlockColumns
// and WideTileCursor.
// Each 32-bit coverage word describes one 8x4 tile.
namespace Umbra {
class BlockRasterBuffer {
public:
    unsigned char firstX, firstY, endX, endY;
    const __m128i* masks;
};

class DepthBuffer {
public:
    const void* owner;
    char* samples;
    float maxDepth;
};

// The first row of the rectangle and the row past its end.
struct DepthSpan {
    static const int rowBytes = 1024;
    char* start;
    char* limit;

    DepthSpan(char* samples, int top, int bottom) {
        start = samples + top * rowBytes;
        limit = start + (bottom - top) * rowBytes;
    }
};

// Horizontal range in 4x4 blocks. The offset to the first block is in bytes.
struct BlockColumns {
    static const int blockBytes = 4 * 4 * sizeof(float);
    int offset;
    int width;

    // Q14: Compute the byte offset before the width.
    BlockColumns(int left, int right) {
        offset = left * blockBytes;
        width = right - left;
    }
};

// Each step covers 128 bytes. A row of eight tiles occupies 1024 bytes.
struct WideTileCursor {
    DepthBuffer* buffer;
    int index;
    char* row;
    char* end;
    int xOffset;
    int last;
    char* block;
    int blocksLeft;

    WideTileCursor(DepthBuffer& depth, const DepthSpan& span, int left, int right) {
        buffer = &depth;
        index = 0;
        row = span.start;
        begin(BlockColumns(left, right), span.limit);
    }

    // Q14: Store the byte offset, then the row limit. Set both counts after the block.
    void begin(const BlockColumns& columns, char* limit) {
        xOffset = columns.offset;
        end = limit;
        const int lastPair = columns.width / 2 - 1;
        block = row + columns.offset;
        blocksLeft = last = lastPair;
    }

    float* samples() const { return reinterpret_cast<float*>(block); }
    __m128* rows() const { return reinterpret_cast<__m128*>(block); }

    void advance() {
        if (blocksLeft == 0) {
            row += DepthSpan::rowBytes;
            if (row < end) {
                block = row + xOffset;
                blocksLeft = last;
            }
        } else {
            block += 2 * BlockColumns::blockBytes;
            --blocksLeft;
        }
    }
};

static inline int anyBitSet(__m128i value) {
    return _mm_movemask_epi8(_mm_cmpeq_epi32(_mm_setzero_si128(), value)) != 0xffff;
}

static inline __m128i invert(__m128i value) {
    return _mm_andnot_si128(value, _mm_set1_epi32(-1));
}

// Q14: Write the eight vectors explicitly and walk the rows for full-tile maxima.
static inline void fillTile(__m128* rows, __m128 depth) {
    rows[0] = depth;
    rows[1] = depth;
    rows[2] = depth;
    rows[3] = depth;
    rows[4] = depth;
    rows[5] = depth;
    rows[6] = depth;
    rows[7] = depth;
}

static inline void raiseTile(__m128* rows, __m128 depth) {
    __m128* row = rows;
    *row = _mm_max_ps(depth, *row);
    ++row;
    *row = _mm_max_ps(depth, *row);
    ++row;
    *row = _mm_max_ps(depth, *row);
    ++row;
    *row = _mm_max_ps(depth, *row);
    ++row;
    *row = _mm_max_ps(depth, *row);
    ++row;
    *row = _mm_max_ps(depth, *row);
    ++row;
    *row = _mm_max_ps(depth, *row);
    ++row;
    *row = _mm_max_ps(depth, *row);
}

// Q14: Shift the literal lane bits by four per vector, including a shift of zero.
static inline __m128 coveredDepth(__m128i pixels, int row, __m128 depth) {
    const __m128i bits = _mm_slli_epi32(_mm_setr_epi32(1, 2, 4, 8), row * 4);
    return _mm_andnot_ps(_mm_castsi128_ps(_mm_cmpeq_epi32(_mm_and_si128(bits, pixels), _mm_setzero_si128())), depth);
}

// Q14: Force the masked tile helper inline and specialize the eight rows. Use aligned loads before masking and aligned stores.
template <int I>
static inline void raiseRow(float* rows, __m128i pixels, __m128 depth) {
    float* dst = rows + I * 4;
    const __m128 current = _mm_load_ps(dst);
    _mm_store_ps(dst, _mm_max_ps(current, coveredDepth(pixels, I, depth)));
}

static __forceinline void raiseCovered(float* rows, __m128i pixels, __m128 depth) {
    raiseRow<0>(rows, pixels, depth);
    raiseRow<1>(rows, pixels, depth);
    raiseRow<2>(rows, pixels, depth);
    raiseRow<3>(rows, pixels, depth);
    raiseRow<4>(rows, pixels, depth);
    raiseRow<5>(rows, pixels, depth);
    raiseRow<6>(rows, pixels, depth);
    raiseRow<7>(rows, pixels, depth);
}

class RasterOps {
public:
    static void updateDepthBuffer(const BlockRasterBuffer& coverage, DepthBuffer& depth, float occluderDepth);
};

// src: PDB 1.10.155 0x142925500
void RasterOps::updateDepthBuffer(const BlockRasterBuffer& coverageBuffer, DepthBuffer& depthBuffer, float occluderDepth) {
    // Q14: Reach both buffers through reference wrappers.
    std::reference_wrapper<DepthBuffer> depthRef(depthBuffer);
    std::reference_wrapper<const BlockRasterBuffer> coverageRef(coverageBuffer);
    const BlockRasterBuffer& coverage = coverageRef;
    DepthBuffer& depth = depthRef;

    // Q14: Read top, right, left and bottom.
    const int top = coverage.firstY;
    int right = coverage.endX;
    int left = coverage.firstX;
    const int bottom = coverage.endY;
    const __m128 depthVector = _mm_set1_ps(occluderDepth);
    int count = (right - left) * (bottom - top);

    // Q14: Select the maximum by address from a local copy of the input. Keep the old depth on ties
    // and read the mask pointer before storing the maximum.
    const float input = occluderDepth;
    const float oldDepth = depth.maxDepth;
    const float* maximum = &std::cref(input).get();
    if (oldDepth >= input)
        maximum = &depth.maxDepth;
    const __m128i* masks = coverage.masks;
    depth.maxDepth = *maximum;
    const bool behindAll = occluderDepth >= oldDepth;

    // Q14: Form the row span, then convert the tile columns to 4x4 blocks in place.
    const DepthSpan span(depth.samples, top, bottom);
    left <<= 1;
    right <<= 1;
    WideTileCursor it(depth, span, left, right);

    // Q14: Use a reference wrapper to keep one addressable cursor across all paths.
    std::reference_wrapper<WideTileCursor> cursor(it);

    __m128i mask = *masks;
    int anySet = anyBitSet(mask);
    int anyClear = anyBitSet(invert(mask));

    // Q14: Advance before loading the next four masks and spell out each tile update.
    // The caller must provide a readable vector after the last complete group.
    while (count >= 4) {
        const int full = !anyClear;
        const int empty = !anySet;
        ++masks;
        const __m128i next = *masks;
        anySet = anyBitSet(next);
        anyClear = anyBitSet(invert(next));
        if (full) {
            if (behindAll) {
                fillTile(cursor.get().rows(), depthVector);
                cursor.get().advance();
                fillTile(cursor.get().rows(), depthVector);
                cursor.get().advance();
                fillTile(cursor.get().rows(), depthVector);
                cursor.get().advance();
                fillTile(cursor.get().rows(), depthVector);
                cursor.get().advance();
            } else {
                raiseTile(cursor.get().rows(), depthVector);
                cursor.get().advance();
                raiseTile(cursor.get().rows(), depthVector);
                cursor.get().advance();
                raiseTile(cursor.get().rows(), depthVector);
                cursor.get().advance();
                raiseTile(cursor.get().rows(), depthVector);
                cursor.get().advance();
            }
        } else if (empty) {
            for (int i = 0; i < 4; ++i)
                cursor.get().advance();
        } else {
            raiseCovered(cursor.get().samples(), _mm_shuffle_epi32(mask, 0x00), depthVector);
            cursor.get().advance();
            raiseCovered(cursor.get().samples(), _mm_shuffle_epi32(mask, 0x55), depthVector);
            cursor.get().advance();
            raiseCovered(cursor.get().samples(), _mm_shuffle_epi32(mask, 0xaa), depthVector);
            cursor.get().advance();
            raiseCovered(cursor.get().samples(), _mm_shuffle_epi32(mask, 0xff), depthVector);
            cursor.get().advance();
        }
        mask = next;
        count -= 4;
    }

    // Q14: Skip the remainder switch for complete groups.
    if (count) {
        switch (count) {
        case 3:
            raiseCovered(cursor.get().samples(), _mm_shuffle_epi32(mask, 0x00), depthVector);
            cursor.get().advance();
            raiseCovered(cursor.get().samples(), _mm_shuffle_epi32(mask, 0x55), depthVector);
            cursor.get().advance();
            raiseCovered(cursor.get().samples(), _mm_shuffle_epi32(mask, 0xaa), depthVector);
            break;
        case 2:
            raiseCovered(cursor.get().samples(), _mm_shuffle_epi32(mask, 0x00), depthVector);
            cursor.get().advance();
            raiseCovered(cursor.get().samples(), _mm_shuffle_epi32(mask, 0x55), depthVector);
            break;
        case 1:
            raiseCovered(cursor.get().samples(), _mm_shuffle_epi32(mask, 0x00), depthVector);
            break;
        }
    }
}

}
}   // namespace f4m_142925500
