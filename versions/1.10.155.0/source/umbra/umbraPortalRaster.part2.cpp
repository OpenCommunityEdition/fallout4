#include "f4_common.h"
#include <cstdint>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <string.h>
#include <stddef.h>
#include <stdint.h>
#include <algorithm>
#include <intrin.h>
#include <functional>

// @f4 0x14291fa50
// ??0BlockIterator@RasterizerImpl@Umbra@@QEAA@HHHHT__m128@@00AEAVBlockRasterBuffer@2@AEBV42@@Z
namespace f4m_14291fa60 {
typedef struct {
    void* p0;
    void* p8;
    __m128 v10;
    __m128 v20;
    __m128 v30;
    __m128 v40;
    int v50;
    int v54;
    int v58;
    int v5c;
    int v60;
} Result;

typedef struct {
    unsigned char c0;
    unsigned char c1;
    unsigned char c2;
    unsigned char pad[5];
    void* base;
} Coord;

// src: reasoned
Result* RasterizerImpl_BlockIterator_ctor(Result* out, int base, int x, int y, int z,
                      __m128 const* p1, __m128 const* p2, __m128 const* p3,
                      Coord const* a, Coord const* b)
{
    out->v20 = *p1;
    out->v10 = *p1;
    int dy = y - base;
    out->v30 = *p2;
    out->v40 = *p3;
    out->v50 = dy;

    int c = (x - a->c1) * (a->c2 - a->c0) - a->c0;
    int idx = base + c * 2;
    out->p0 = (char*)a->base + (long long)idx * 2;

    c = (x - b->c1) * (b->c2 - b->c0) - b->c0;
    idx = base + c * 2;
    out->p8 = (char*)b->base + (long long)idx * 2;

    out->v58 = (a->c2 - a->c0) * 2 - dy + 1;
    out->v5c = (b->c2 - b->c0) * 2 - dy + 1;
    out->v60 = (z - x) * dy;
    out->v50 = dy - 1;
    out->v54 = dy - 1;
    int t = out->v50; out->v50 = out->v54; out->v54 = t;
    return out;
}
}   // namespace f4m_14291fa60

// @f4 0x14291fb50
// ??0BufferAllocator@Umbra@@QEAA@XZ
namespace f4m_14291fb60 {
struct Object_14291fb60 {
    char data[0x80];
    int32_t index;     // 80
    uint32_t count;    // 84
    uint32_t capacity; // 88
};

// Clears the object with no index and a capacity of 1024.
Object_14291fb60* Umbra_BufferAllocator_ctor(Object_14291fb60* object)
{
    memset(object, 0, 0x84);
    object->index = -1;
    object->count = 0;
    object->capacity = 0x400;
    return object;
}
}   // namespace f4m_14291fb60

// @f4 0x14291fc00
// ??0TileIterator@RasterizerImpl@Umbra@@QEAA@HHHHT__m128@@00@Z
namespace f4m_14291fc10 {
extern const __m128 DAT_1467337e0;
extern const __m128 DAT_1467337f0;

struct TileRange
{
    TileRange(int minX, int minY, int maxX, int maxY,
              const __m128& origin, const __m128& axisX, const __m128& axisY);

    __m128 vUnknown00;  // meaning unknown
    __m128 vUnknown10;  // meaning unknown
    __m128 vUnknown20;  // meaning unknown
    __m128 vUnknown30;  // meaning unknown
    __m128 vUnknown40;  // meaning unknown
    __m128 vUnknown50;  // meaning unknown
    __m128 vUnknown60;  // meaning unknown
    __m128 vUnknown70;  // meaning unknown
    __m128 vUnknown80;  // meaning unknown
    int iUnknown90;  // meaning unknown
    int iUnknown94;  // meaning unknown
    int iUnknown98;  // meaning unknown
    int iUnknown9C;  // meaning unknown
    int iUnknownA0;  // meaning unknown
};

// src: reasoned from the four-unit grid and the stored tile bounds
TileRange::TileRange(int minX, int minY, int maxX, int maxY,
                     const __m128& origin, const __m128& axisX, const __m128& axisY)
{
    const int beginX = minX >> 2;
    const int beginY = minY >> 2;
    const int endX = (maxX + 3) >> 2;

    vUnknown30 = _mm_mul_ps(axisX, DAT_1467337e0);
    vUnknown40 = _mm_mul_ps(axisY, DAT_1467337e0);
    const __m128 stepX = _mm_mul_ps(axisX, DAT_1467337f0);
    vUnknown50 = stepX;
    const __m128 stepY = _mm_mul_ps(axisY, DAT_1467337f0);  // Q14: loading Y before calculating the X offset preserves scheduling.
    const __m128 offsetX = _mm_mul_ps(_mm_set1_ps(static_cast<float>(minX & 3)), stepX);
    vUnknown70 = offsetX;
    vUnknown60 = stepY;
    const __m128 offsetY = _mm_mul_ps(_mm_set1_ps(static_cast<float>(minY & 3)), stepY);
    vUnknown80 = offsetY;

    const __m128 gridX = _mm_cvtepi32_ps(_mm_set1_epi32(beginX));
    const __m128 gridY = _mm_cvtepi32_ps(_mm_set1_epi32(beginY));
    const __m128 rowOrigin = _mm_add_ps(_mm_mul_ps(gridX, vUnknown30), origin);
    const __m128 tileOrigin = _mm_add_ps(rowOrigin, _mm_mul_ps(gridY, vUnknown40));
    iUnknown90 = beginX;
    iUnknown94 = endX - 1;
    iUnknown98 = beginX;
    iUnknown9C = beginY;
    vUnknown20 = _mm_add_ps(offsetY, offsetX);  // Q14: keeping this store with the final writes preserves scheduling.
    vUnknown10 = tileOrigin;
    vUnknown00 = tileOrigin;
    const int endY = (maxY + 3) >> 2;
    iUnknownA0 = (endY - beginY) * (endX - beginX);
}
}   // namespace f4m_14291fc10

// @f4 0x14291ff10
// ?allocateBuffer@BufferAllocator@Umbra@@QEAA_NAEAVBlockRasterBuffer@2@AEBVVector4i@2@_N@Z
namespace f4m_14291ff20 {
struct Rect_14291ff20
{
    uint32_t left;
    uint32_t top;
    uint32_t right;
    unsigned int bottom;
};

struct Bounds_14291ff20
{
    uint8_t left;
    uint8_t top;
    uint8_t right;
    uint8_t bottom;
    uint32_t unk04;
    void* buffer;
};

struct AllocContext_14291ff20
{
    uint8_t unk00[0x8090];
    void* fallbackBuffer;
    bool Umbra_BufferAllocator_allocateBuffer(Bounds_14291ff20* bounds,
                   const Rect_14291ff20* rect, uint8_t flags);
};

extern "C" void* Umbra_BufferAllocator_allocate(AllocContext_14291ff20* context, size_t byteCount, uint32_t flags);

bool AllocContext_14291ff20::Umbra_BufferAllocator_allocateBuffer(Bounds_14291ff20* bounds,
                   const Rect_14291ff20* rect, uint8_t flags)
{
    int32_t area = (rect->bottom - rect->top) * (rect->right - rect->left);

    bounds->left = (uint8_t)rect->left;
    bounds->top = (uint8_t)rect->top;
    bounds->right = (uint8_t)rect->right;
    bounds->bottom = (uint8_t)rect->bottom;

    int64_t scaled = (int64_t)area * 4 + 31;
    size_t byteCount = (uint64_t)scaled >> 5;
    void* buffer = Umbra_BufferAllocator_allocate(this, byteCount, flags);
    bounds->buffer = buffer;

    if (buffer == 0)
    {
        bounds->buffer = this->fallbackBuffer;
        return false;
    }
    return true;
}
}   // namespace f4m_14291ff20

// @f4 0x1429200b0
// ?blit@RasterOps@Umbra@@SAXAEAVBlockRasterBuffer@2@AEBV32@@Z
namespace f4m_1429200c0 {
namespace Umbra
{
class BlockRasterBuffer
{
 public:
    int getWidth() const
    {
        return m_x1 - m_x0;
    }

    unsigned int* getBlockPtr(int bx, int by) const
    {
        return &m_data[getWidth() * (by - m_y0) - m_x0 + bx];
    }

    unsigned char m_x0;
    unsigned char m_y0;
    unsigned char m_x1;
    unsigned char m_y1;
    unsigned int* m_data;
};

class RasterOps
{
 public:
    static void blit(BlockRasterBuffer& dst, const BlockRasterBuffer& src);
};

// src: PDB 1.10.155 0x1429200c0 (Umbra::RasterOps::blit)
void RasterOps::blit(BlockRasterBuffer& dst, const BlockRasterBuffer& src)
{
    int y1 = src.m_y1;
    int y0 = src.m_y0;
    int x0 = src.m_x0;
    int x1 = src.m_x1;
    const unsigned int* s = src.m_data;
    for (int y = y0; y < y1; y++)
    {
        unsigned int* d = dst.getBlockPtr(x0, y);
        int n = x1 - x0;
        do
        {
            *d++ = *s++;
        } while (--n);
    }
}
}
}   // namespace f4m_1429200c0

// @f4 0x142920140
// ?blitOr@RasterOps@Umbra@@SA_NAEAVBlockRasterBuffer@2@AEBV32@@Z
namespace f4m_142920150 {
// src: PDB 1.10.155 0x142920150

namespace Umbra
{
    class BlockRasterBuffer
    {
    public:
        unsigned char minX;
        unsigned char minY;
        unsigned char maxX;
        unsigned char maxY;
        unsigned int* pBits;
    };

    class RasterOps
    {
    public:
        static bool blitOr(BlockRasterBuffer& arDest, const BlockRasterBuffer& arSrc);
    };
}

bool Umbra::RasterOps::blitOr(Umbra::BlockRasterBuffer& arDest, const Umbra::BlockRasterBuffer& arSrc)
{
    unsigned int uiChanged = 0;
    const int iMaxY = (int)arSrc.maxY;
    const int iMinX = (int)arSrc.minX;
    const int iMaxX = (int)arSrc.maxX;
    const unsigned int* pSrc = arSrc.pBits;

    for (int iY = (int)arSrc.minY; iY < iMaxY; ++iY)
    {
        int iCount = iMaxX - iMinX;
        const int iPitch = (int)arDest.maxX - (int)arDest.minX;
        const int iOffset = iPitch * (iY - (int)arDest.minY) - (int)arDest.minX + iMinX;
        unsigned int* pDest = arDest.pBits + iOffset;

        do
        {
            const unsigned int& rSrc = *pSrc++;
            uiChanged |= (rSrc | *pDest) ^ *pDest;
            *pDest = rSrc | *pDest;
            pDest += 1;
        }
        while (--iCount != 0);
    }

    return uiChanged != 0;
}
}   // namespace f4m_142920150

// @f4 0x1429203a0
// ?edgeSetup@RasterizerImpl@Umbra@@QEAAXAEBUVQuad@2@AEBUAxisNormals@2@@Z
namespace f4m_1429203b0 {
struct ProjectedQuad
{
    __m128 x;
    __m128 y;
    __m128 w;
    __m128 clipOffset;
};

struct ClipPlane
{
    __m128 x;
    __m128 y;
    __m128 w;
};

struct RasterEdges
{
    __m128 minimumBounds;
    __m128 maximumBounds;
    __m128 constant;
    __m128 xCoefficient;
    __m128 yCoefficient;
};

extern "C"
{
    extern const __m128i DAT_142c49190;
    extern const __m128 DAT_146733800;
    extern const __m128 DAT_1467337d0;
    extern const __m128 DAT_146733810;
    extern const __m128 DAT_1467337c0;
}

void Umbra_RasterizerImpl_edgeSetup(RasterEdges* __restrict edges, const ProjectedQuad& quad, const ClipPlane& plane)   // output edges do not alias the inputs or the constants
{

    const __m128 clipOffset = quad.clipOffset;
    __m128 x = quad.x;
    __m128 y = quad.y;
    __m128 w = quad.w;
    const int nextVertex = _MM_SHUFFLE(0, 3, 2, 1);
    __m128 nextX = _mm_shuffle_ps(x, x, nextVertex);
    __m128 nextY = _mm_shuffle_ps(y, y, nextVertex);
    __m128 nextW = _mm_shuffle_ps(w, w, nextVertex);

    const __m128 distance = _mm_add_ps(
        _mm_add_ps(_mm_mul_ps(plane.y, y), _mm_mul_ps(plane.w, w)),
        _mm_mul_ps(plane.x, x));
    const __m128 mask = _mm_cmpgt_ps(distance, _mm_setzero_ps());
    const __m128 xOffset = _mm_and_ps(_mm_shuffle_ps(clipOffset, clipOffset, _MM_SHUFFLE(0, 0, 0, 0)), mask);
    const __m128 yOffset = _mm_and_ps(_mm_shuffle_ps(clipOffset, clipOffset, _MM_SHUFFLE(1, 1, 1, 1)), mask);
    const __m128 wOffset = _mm_and_ps(_mm_shuffle_ps(clipOffset, clipOffset, _MM_SHUFFLE(3, 3, 3, 3)), mask);

    x = _mm_add_ps(x, xOffset);
    w = _mm_add_ps(w, wOffset);
    nextW = _mm_add_ps(nextW, wOffset);
    nextX = _mm_add_ps(nextX, xOffset);
    y = _mm_add_ps(y, yOffset);
    nextY = _mm_add_ps(nextY, yOffset);

    __m128 constant = _mm_sub_ps(_mm_mul_ps(nextY, x), _mm_mul_ps(nextX, y));
    const __m128 edgeX = _mm_mul_ps(_mm_sub_ps(_mm_mul_ps(nextW, y), _mm_mul_ps(nextY, w)), DAT_146733800);
    const __m128 edgeY = _mm_mul_ps(_mm_sub_ps(_mm_mul_ps(nextX, w), _mm_mul_ps(nextW, x)), DAT_146733800);
    const __m128 signMask = _mm_castsi128_ps(_mm_load_si128(&DAT_142c49190));
    edges->xCoefficient = edgeX;
    edges->yCoefficient = edgeY;

    const __m128 absoluteY = _mm_andnot_ps(signMask, edgeY);
    const __m128 absoluteX = _mm_andnot_ps(signMask, edgeX);
    const __m128 bias = _mm_max_ps(_mm_add_ps(absoluteY, absoluteX), DAT_146733810);
    const __m128 scaledX = _mm_mul_ps(edgeX, DAT_1467337d0);
    constant = _mm_add_ps(constant, scaledX);
    constant = _mm_add_ps(constant, _mm_mul_ps(edgeY, DAT_1467337d0));
    edges->constant = _mm_add_ps(constant, _mm_mul_ps(bias, DAT_1467337c0));
}
}   // namespace f4m_1429203b0

// @f4 0x142920540
// ?expandBlit@RasterOps@Umbra@@SAXAEAVBlockRasterBuffer@2@AEBV32@@Z
namespace f4m_142920550 {
namespace Umbra
{
// src: Umbra symbols for the type and reasoned field names from the block bounds and storage.
class BlockRasterBuffer
{
public:
    uint8_t minX;
    uint8_t minY;
    uint8_t maxX;
    uint8_t maxY;
    uint32_t* blocks;
};
}

// src: reasoned name CopyRasterWithPadding, which copies blocks and clears the border.
void Umbra_RasterOps_expandBlit(Umbra::BlockRasterBuffer& destination, const Umbra::BlockRasterBuffer& source)
{
    // src: reasoned name for the bounds used in the block calculations.
    struct Bounds
    {
        int minX;
        int minY;
        int maxX;
        int maxY;

    };
    const Bounds destinationBounds = {
        destination.minX, destination.minY, destination.maxX, destination.maxY
    };
    const Bounds sourceBounds = { source.minX, source.minY, source.maxX, source.maxY };

    const int sourceWidth = sourceBounds.maxX - sourceBounds.minX;
    const int sourceHeight = sourceBounds.maxY - sourceBounds.minY;
    const int destinationHeight = destinationBounds.maxY - destinationBounds.minY;
    const int rowOffset = sourceBounds.minY - destinationBounds.minY;
    const int destinationWidth = destinationBounds.maxX - destinationBounds.minX;

    // Q14: Keep the block offsets explicit before forming the pointers.
    const int destinationSize = destinationHeight * destinationWidth;
    const int bottomStart = (sourceHeight + rowOffset) * destinationWidth;

    uint32_t* firstBottomBlock = destination.blocks + bottomStart;
    uint32_t* output = destination.blocks + destinationSize - 1;
    while (output >= firstBottomBlock)
        *output-- = 0;

    if (sourceWidth == destinationWidth)
    {
        if (rowOffset == 0 && destination.blocks == source.blocks)
            return;

        int blocksLeft = sourceWidth * sourceHeight;
        const uint32_t* input = source.blocks + blocksLeft - 1;
        while (blocksLeft != 0)
        {
            *output-- = *input--;
            --blocksLeft;
        }
    }
    else
    {
        const int rightPadding = destinationBounds.maxX - sourceBounds.maxX;
        const int leftPadding = sourceBounds.minX - destinationBounds.minX;
        const uint32_t* input = source.blocks + sourceWidth * sourceHeight - 1;
        int rowsLeft = sourceHeight;
        while (rowsLeft != 0)
        {
            --rowsLeft;
            for (int column = 0; column < rightPadding; ++column)
                *output-- = 0;
            for (int column = 0; column < sourceWidth; ++column)
                *output-- = *input--;
            for (int column = 0; column < leftPadding; ++column)
                *output-- = 0;
        }
    }

    uint32_t* firstBlock = destination.blocks;
    while (output >= firstBlock)
        *output-- = 0;
}
}   // namespace f4m_142920550

// @f4 0x1429209a0
// ?findFreeRun@BufferAllocator@Umbra@@AEAAHH@Z
namespace f4m_1429209b0 {
// Target: Umbra_BufferAllocator_findFreeRun (161 bytes)
// Finds the first run of `count` clear bits in a fixed bit array (bit count stored at +0x88).

int Umbra_BufferAllocator_findFreeRun(unsigned int* bits, int count)
{
    int pos = 0;
    int run = 0;
    int nWords = *(int*)((char*)bits + 0x88) >> 5;
    for (int i = 0; i < nWords; ++i) {
        unsigned int w = bits[i];
        if (run >= count)
            return pos;
        if (w == 0) {
            run += 32;
        } else if (w == 0xFFFFFFFF) {
            run = 0;
            pos = (i + 1) * 32;
        } else {
            do {
                unsigned long c;
                _BitScanForward(&c, w);
                run += c;
                if (run >= count)
                    return pos;
                w >>= c;
                pos += run;
                run = 0;
                _BitScanForward(&c, ~w);
                w >>= c;
                pos += c;
            } while (w);
            run = (-pos) & 31;
        }
    }
    return -1;
}
}   // namespace f4m_1429209b0

// @f4 0x142920b80
// ?iterateBlocks@RasterizerImpl@Umbra@@AEAA?AUBlockIterator@12@HHHH@Z
namespace f4m_142920b90 {
extern "C" const __m128 DAT_1467337f0;
typedef struct { unsigned char c0; unsigned char c1; unsigned char c2; unsigned char pad[5]; void* base; } Coord;
typedef struct { Coord* first; Coord* second; char pad[0x10]; __m128 baseVec; __m128 scaleFirst; __m128 scaleSecond; } State;
typedef struct { void* p0; void* p8; __m128 v10; __m128 v20; __m128 v30; __m128 v40; int v50; int v54; int v58; int v5c; int v60; } Result;
// src: reasoned
Result* __restrict Umbra_RasterizerImpl_iterateBlocks(State* __restrict self, Result* __restrict out, int base, int x, int y, int z)
{
    int dy = 0;
    __m128 sf = _mm_mul_ps(self->scaleFirst, DAT_1467337f0);
    __m128 ss = _mm_mul_ps(self->scaleSecond, DAT_1467337f0);
    Coord* first = self->first;
    __m128 bf = _mm_cvtepi32_ps(_mm_set1_epi32(base));
    __m128 val = _mm_add_ps(_mm_mul_ps(bf, sf), self->baseVec);
    __m128 xf = _mm_cvtepi32_ps(_mm_set1_epi32(x));
    val = _mm_add_ps(val, _mm_mul_ps(xf, ss));
    out->v30 = sf;
    out->v40 = ss;
    out->v20 = val;
    out->v10 = val;
    Coord* second = self->second;
    dy = y - base;
    int c = (x - first->c1) * (first->c2 - first->c0) - first->c0; out->p0 = (char*)first->base + (long long)(base + c * 2) * 2;
    int s0 = second->c0;
    c = (x - second->c1) * (second->c2 - s0) - s0; out->p8 = (char*)second->base + (long long)(base + c * 2) * 2;
    out->v58 = (first->c2 - first->c0) * 2 - dy + 1;
    out->v5c = (second->c2 - s0) * 2 - dy + 1;
    out->v60 = (z - x) * dy;
    int d1 = dy - 1; out->v50 = d1;
    out->v54 = d1;
    return out;
}
}   // namespace f4m_142920b90

// @f4 0x142920c90
// ?iterateBlocks@RasterizerImpl@Umbra@@AEAA?AUBlockIterator@12@HHHHT__m128@@00@Z
namespace f4m_142920ca0 {
// Umbra occlusion-culling runtime: span setup for the SIMD block rasterizer (neighbours are
// Umbra::RasterOps::blit/blitOr and Umbra::BlockRasterBuffer::testPixel). Leaf, no callers: the body was inlined
// everywhere and MSVC still emitted this out-of-line copy.
struct ColorRegion {
    uint8_t left;
    uint8_t top;
    uint8_t right;
    uint8_t bottom;
    uint32_t regionFlags;
    uint16_t* table;
};

struct ColorRegionPair {
    ColorRegion* first;
    ColorRegion* second;
};

struct SpanCursor {
    uint16_t* firstPtr;
    uint16_t* secondPtr;
    __m128 initialColor;
    __m128 currentColor;
    __m128 horizontalStep;
    __m128 verticalStep;
    int count;
    int countCopy;
    int spanFirst;
    int spanSecond;
    int total;
};

SpanCursor* Umbra_RasterizerImpl_iterateBlocks_2(ColorRegionPair* pair, SpanCursor* __restrict result, int base, int value, int limit, int extra,
                          const __m128* srcA, const __m128* srcB, const __m128* srcC)
{
    ColorRegion* first = pair->first;
    ColorRegion* second = pair->second;

    __m128 c = *srcC;
    result->currentColor = c;
    result->initialColor = c;

    __m128 a = *srcA;
    result->horizontalStep = a;

    __m128 b = *srcB;
    result->verticalStep = b;

    int span = limit - base;

    // Q14: each width is declared right before its first use (declared together up front the allocator keeps
    // them in other registers, w0 in r8d and w1 in r9d, and the size grows to 248). The output span is
    // __restrict (it does not alias the two input regions): that is what lets the region field loads be
    // issued ahead of the vector stores, as in the original.
    int w0 = first->right - first->left;
    result->firstPtr = first->table + (base + 2 * ((value - first->top) * w0 - first->left));

    int w1 = second->right - second->left;
    result->secondPtr = second->table + (base + 2 * ((value - second->top) * w1 - second->left));

    result->spanFirst = w0 + w0 - span + 1;
    result->spanSecond = w1 + w1 - span + 1;
    result->total = (extra - value) * span;
    result->count = span - 1;
    result->countCopy = span - 1;

    return result;
}
}   // namespace f4m_142920ca0

// @f4 0x142920d90
// ?iterateTiles@RasterizerImpl@Umbra@@AEAA?AUTileIterator@12@HHHH@Z
namespace f4m_142920da0 {
// src: 0x142b50400 and 0x142b50420 initialize the block and tile scales to 4 and 16.
extern "C" const __m128 DAT_1467337f0;
extern "C" const __m128 DAT_1467337e0;

namespace Umbra
{
    struct TileIterator
    {
        __m128 rowStart;
        __m128 position;
        __m128 subTileOffset;
        __m128 tileStepX;
        __m128 tileStepY;
        __m128 blockStepX;
        __m128 blockStepY;
        __m128 subStepX;
        __m128 subStepY;
        int startX;
        int endX;
        int x;
        int y;
        int tilesLeft;

        // src: 0x14291fc10 (standalone iterator constructor)
        __forceinline TileIterator(int x0, int y0, int x1, int y1, __m128 origin, __m128 dx, __m128 dy)
        {
            const int firstX = x0 >> 2;
            const int firstY = y0 >> 2;
            const int pastX = (x1 + 3) >> 2;
            const int pastY = (y1 + 3) >> 2;

            tileStepX = _mm_mul_ps(dx, DAT_1467337e0);
            tileStepY = _mm_mul_ps(dy, DAT_1467337e0);
            blockStepX = _mm_mul_ps(dx, DAT_1467337f0);
            blockStepY = _mm_mul_ps(dy, DAT_1467337f0);
            subStepX = _mm_mul_ps(_mm_set1_ps(float(x0 & 3)), blockStepX);
            subStepY = _mm_mul_ps(_mm_set1_ps(float(y0 & 3)), blockStepY);

            const __m128 ix = _mm_cvtepi32_ps(_mm_set1_epi32(firstX));
            const __m128 iy = _mm_cvtepi32_ps(_mm_set1_epi32(firstY));
            position = _mm_add_ps(_mm_add_ps(_mm_mul_ps(ix, tileStepX), origin), _mm_mul_ps(iy, tileStepY));
            rowStart = position;

            startX = firstX;
            endX = pastX - 1;
            x = firstX;
            y = firstY;
            tilesLeft = (pastY - firstY) * (pastX - firstX);
            subTileOffset = _mm_add_ps(subStepY, subStepX);
        }
    };

    struct RasterizerImpl
    {
        __m128 m_unk00;
        __m128 m_unk10;
        __m128 m_origin;
        __m128 m_dx;
        __m128 m_dy;

        TileIterator Umbra_RasterizerImpl_iterateTiles(int x0, int y0, int x1, int y1) const;
    };
}

Umbra::TileIterator Umbra::RasterizerImpl::Umbra_RasterizerImpl_iterateTiles(int x0, int y0, int x1, int y1) const
{
    return TileIterator(x0, y0, x1, y1, m_origin, m_dx, m_dy);
}
}   // namespace f4m_142920da0

// @f4 0x142921ba0
// ?processRasterBlocksSimple@RasterizerImpl@Umbra@@AEAAIHHHH@Z
namespace f4m_142921bb0 {
extern const __m128 DAT_1467337f0;
extern const __m128 DAT_146733820;

struct RasterCoverageBuffer
{
    unsigned char firstX, firstY, endX, endY;
    unsigned short *masks;

    int width() const { return endX - firstX; }

    unsigned short *at(int x, int y) const
    {
        return masks + (x + 2 * ((y - firstY) * width() - firstX));
    }
};

struct RasterCursor
{
    unsigned short *dst;
    const unsigned short *src;
    __m128 edges, rowEdges, stepX, stepY;
    int last, across, dstSkip, srcSkip, count;

    RasterCursor(int left, int top, int right, int bottom, const __m128 &start, const __m128 &xStep,
                 const __m128 &yStep, const RasterCoverageBuffer &dest,
                 const RasterCoverageBuffer &incoming)
    {
        rowEdges = start;
        edges = start;
        stepX = xStep;
        stepY = yStep;
        last = right - left;
        dst = dest.at(left, top);
        src = incoming.at(left, top);
        dstSkip = dest.width() * 2 - last + 1;
        srcSkip = incoming.width() * 2 - last + 1;
        count = (bottom - top) * last;
        --last;
        across = last;
    }

    void advance()
    {
        if (across == 0)
        {
            across = last;
            dst += dstSkip;
            src += srcSkip;
            rowEdges = _mm_add_ps(stepY, rowEdges);
            edges = rowEdges;
        }
        else
        {
            --across;
            ++dst;
            ++src;
            edges = _mm_add_ps(stepX, edges);
        }
    }
};

struct EdgeRasterizer
{
    RasterCoverageBuffer *destination;
    const RasterCoverageBuffer *source;
    __m128 parameters10, base, dx, dy;
};

inline unsigned coveredRow(__m128 a, __m128 b, __m128 c, __m128 d)
{
    return _mm_movemask_ps(_mm_and_ps(_mm_and_ps(_mm_and_ps(a, b), c), d));
}

unsigned Umbra_RasterizerImpl_processRasterBlocksSimple(const EdgeRasterizer &raster, int left, int top, int right, int bottom)
{

    const __m128 rowEdges = _mm_add_ps(
        _mm_add_ps(raster.base, _mm_mul_ps(_mm_cvtepi32_ps(_mm_set1_epi32(left)),
                                           _mm_mul_ps(raster.dx, DAT_1467337f0))),
        _mm_mul_ps(_mm_cvtepi32_ps(_mm_set1_epi32(top)), _mm_mul_ps(raster.dy, DAT_1467337f0)));
    RasterCursor cursor(left, top, right, bottom, rowEdges, _mm_mul_ps(raster.dx, DAT_1467337f0),
                        _mm_mul_ps(raster.dy, DAT_1467337f0), *raster.destination, *raster.source);
    unsigned changed = 0;
    // Sample four pixel rows against all four edges of the first tile.
    unsigned mask;
    {
        const __m128 position = cursor.edges;
        const __m128 slopeX = raster.dx;
        const __m128 slopeY = raster.dy;
        const __m128 aBase = _mm_shuffle_ps(position, position, 0x00);
        const __m128 aX = _mm_shuffle_ps(slopeX, slopeX, 0x00);
        const __m128 aY = _mm_shuffle_ps(slopeY, slopeY, 0x00);
        const __m128 a = _mm_add_ps(_mm_mul_ps(aX, DAT_146733820), aBase);
        const __m128 a1 = _mm_add_ps(a, aY);
        const __m128 a2 = _mm_add_ps(a1, aY);
        const __m128 a3 = _mm_add_ps(a2, aY);
        const __m128 bBase = _mm_shuffle_ps(position, position, 0x55);
        const __m128 bX = _mm_shuffle_ps(slopeX, slopeX, 0x55);
        const __m128 bY = _mm_shuffle_ps(slopeY, slopeY, 0x55);
        const __m128 b = _mm_add_ps(_mm_mul_ps(bX, DAT_146733820), bBase);
        const __m128 b1 = _mm_add_ps(b, bY);
        const __m128 b2 = _mm_add_ps(b1, bY);
        const __m128 b3 = _mm_add_ps(b2, bY);
        const __m128 cBase = _mm_shuffle_ps(position, position, 0xaa);
        const __m128 cX = _mm_shuffle_ps(slopeX, slopeX, 0xaa);
        const __m128 cY = _mm_shuffle_ps(slopeY, slopeY, 0xaa);
        const __m128 c = _mm_add_ps(_mm_mul_ps(cX, DAT_146733820), cBase);
        const __m128 c1 = _mm_add_ps(c, cY);
        const __m128 c2 = _mm_add_ps(c1, cY);
        const __m128 c3 = _mm_add_ps(c2, cY);
        const __m128 dBase = _mm_shuffle_ps(position, position, 0xff);
        const __m128 dX = _mm_shuffle_ps(slopeX, slopeX, 0xff);
        const __m128 dY = _mm_shuffle_ps(slopeY, slopeY, 0xff);
        const __m128 d = _mm_add_ps(_mm_mul_ps(dX, DAT_146733820), dBase);
        const __m128 d1 = _mm_add_ps(d, dY);
        const __m128 d2 = _mm_add_ps(d1, dY);
        const __m128 d3 = _mm_add_ps(d2, dY);
        const unsigned row0 = coveredRow(a, b, c, d);
        const unsigned row1 = coveredRow(a1, b1, c1, d1);
        const unsigned row2 = coveredRow(a2, b2, c2, d2);
        const unsigned row3 = coveredRow(a3, b3, c3, d3);
        mask = ((((((row3 << 4) | row2) << 4) | row1) << 4) | row0);
    }
    if (--cursor.count)
    {
        do
        {
            --cursor.count;
            const unsigned incoming = *cursor.src;
            const unsigned coverage = mask;
            unsigned short *prior = cursor.dst;
            // Prepare the next tile before merging the saved source and coverage.
            cursor.advance();
            const __m128 aBase = _mm_shuffle_ps(cursor.edges, cursor.edges, 0x00);
            const __m128 aX = _mm_shuffle_ps(raster.dx, raster.dx, 0x00);
            const __m128 aY = _mm_shuffle_ps(raster.dy, raster.dy, 0x00);
            const __m128 a = _mm_add_ps(_mm_mul_ps(aX, DAT_146733820), aBase);
            const __m128 a1 = _mm_add_ps(a, aY);
            const __m128 a2 = _mm_add_ps(a1, aY);
            const __m128 a3 = _mm_add_ps(a2, aY);
            const __m128 bBase = _mm_shuffle_ps(cursor.edges, cursor.edges, 0x55);
            const __m128 bX = _mm_shuffle_ps(raster.dx, raster.dx, 0x55);
            const __m128 bY = _mm_shuffle_ps(raster.dy, raster.dy, 0x55);
            const __m128 b = _mm_add_ps(_mm_mul_ps(bX, DAT_146733820), bBase);
            const __m128 b1 = _mm_add_ps(b, bY);
            const __m128 b2 = _mm_add_ps(b1, bY);
            const __m128 b3 = _mm_add_ps(b2, bY);
            const __m128 cBase = _mm_shuffle_ps(cursor.edges, cursor.edges, 0xaa);
            const __m128 cX = _mm_shuffle_ps(raster.dx, raster.dx, 0xaa);
            const __m128 cY = _mm_shuffle_ps(raster.dy, raster.dy, 0xaa);
            const __m128 c = _mm_add_ps(_mm_mul_ps(cX, DAT_146733820), cBase);
            const __m128 c1 = _mm_add_ps(c, cY);
            const __m128 c2 = _mm_add_ps(c1, cY);
            const __m128 c3 = _mm_add_ps(c2, cY);
            const __m128 dBase = _mm_shuffle_ps(cursor.edges, cursor.edges, 0xff);
            const __m128 dX = _mm_shuffle_ps(raster.dx, raster.dx, 0xff);
            const __m128 dY = _mm_shuffle_ps(raster.dy, raster.dy, 0xff);
            const __m128 d = _mm_add_ps(_mm_mul_ps(dX, DAT_146733820), dBase);
            const __m128 d1 = _mm_add_ps(d, dY);
            const __m128 d2 = _mm_add_ps(d1, dY);
            const __m128 d3 = _mm_add_ps(d2, dY);
            const unsigned row0 = coveredRow(a, b, c, d);
            const unsigned row1 = coveredRow(a1, b1, c1, d1);
            const unsigned row2 = coveredRow(a2, b2, c2, d2);
            const unsigned row3 = coveredRow(a3, b3, c3, d3);
            mask = ((((((row3 << 4) | row2) << 4) | row1) << 4) | row0);
            const unsigned previous = *prior;
            const unsigned covered = coverage & incoming;
            const unsigned combined = covered | previous;
            *prior = static_cast<unsigned short>(combined);
            changed |= combined ^ previous;
        } while (cursor.count);
    }
    const unsigned incoming = *cursor.src;
    unsigned short *prior = cursor.dst;
    const unsigned coverage = mask;
    const unsigned previous = *prior;
    const unsigned covered = coverage & incoming;
    const unsigned combined = covered | previous;
    *prior = static_cast<unsigned short>(combined);
    changed |= combined ^ previous;
    return changed;
}
}   // namespace f4m_142921bb0

// @f4 0x142922030
// ?processTileBlocks@RasterizerImpl@Umbra@@AEAAIHHHH@Z
#pragma push_macro("COMPUTE_PLANE_MASKS")
#pragma push_macro("SIMDAdd")
#pragma push_macro("SIMDBitwiseAnd")
#pragma push_macro("SIMDBitwiseAndNot")
#pragma push_macro("SIMDCompareGT")
#pragma push_macro("SIMDExtract16Signs")
#pragma push_macro("SIMDIntToFloat")
#pragma push_macro("SIMDLoad32")
#pragma push_macro("SIMDMultiply")
#pragma push_macro("SIMDMultiplyAdd")
#pragma push_macro("SIMDReplicate")
#pragma push_macro("SIMDSub")
#pragma push_macro("SIMDZero")
#pragma push_macro("UMBRA_FORCE_INLINE")
namespace f4m_142922040 {
#define UMBRA_FORCE_INLINE __forceinline

// src: Umbra 3 SDK (runtime portal rasterizer: umbraPortalRaster.cpp/.hpp, umbraRasterDefs.hpp,
// umbraSIMD.hpp, umbraSIMD_SSE.hpp, standard/Util.hpp). RasterizerImpl::processTileBlocks.

namespace Umbra
{

typedef int32_t INT32;
typedef uint32_t UINT32;
typedef uint16_t UINT16;
typedef uint8_t UINT8;

template <class T> static inline const T& min2 (const T& a, const T& b) { return a<=b ? a : b; }
template <class T> static inline const T& max2 (const T& a, const T& b) { return a>=b ? a : b; }

class Vector4i
{
public:
    int32_t i,j,k,l;
    Vector4i(void) : i(0),j(0),k(0),l(0) {}
    Vector4i(const Vector4i& s) : i(s.i),j(s.j),k(s.k),l(s.l) {}
    Vector4i(int ci, int cj, int ck, int cl) : i(ci),j(cj),k(ck),l(cl) {}
};

typedef __m128 SIMDRegister;
typedef __m128i SIMDRegister32;

#define SIMDZero()                  _mm_setzero_ps()
#define SIMDAdd(a,b)                _mm_add_ps(a,b)
#define SIMDSub(a,b)                _mm_sub_ps(a,b)
#define SIMDMultiply(a,b)           _mm_mul_ps(a,b)
#define SIMDCompareGT(a,b)          _mm_cmpgt_ps(a,b)
#define SIMDBitwiseAnd(a,b)         _mm_and_ps(a,b)
#define SIMDBitwiseAndNot(a,b)      _mm_andnot_ps(b,a)
#define SIMDReplicate(v, i)         _mm_shuffle_ps(v,v, _MM_SHUFFLE(i,i,i,i))
#define SIMDMultiplyAdd(a,b,c)      _mm_add_ps(_mm_mul_ps(a,b),c)
#define SIMDIntToFloat(v)           _mm_cvtepi32_ps(v)
#define SIMDLoad32(a)               _mm_set1_epi32(a)

UMBRA_FORCE_INLINE SIMDRegister SIMDLoad(float f) { return _mm_set1_ps(f); }
UMBRA_FORCE_INLINE SIMDRegister SIMDLoad(float x, float y, float z, float w) { return _mm_setr_ps(x,y,z,w); }

UMBRA_FORCE_INLINE int SIMDExtractSignBits(const SIMDRegister& a)
{
    return _mm_movemask_ps(a);
}

#define SIMDExtract16Signs(a,b,c,d) ((SIMDExtractSignBits(a) << 0) | (SIMDExtractSignBits(b) << 4) | (SIMDExtractSignBits(c) << 8) | (SIMDExtractSignBits(d) << 12))

enum
{
    FullNegativeMask = 0xF
};

UMBRA_FORCE_INLINE void SIMDWriteNegativeMask(int& result, const SIMDRegister& a)
{
    result = _mm_movemask_ps(a);
}

UMBRA_FORCE_INLINE void SIMDWriteNegativeMask2(int& result1, int& result2, SIMDRegister a, SIMDRegister b)
{
    SIMDWriteNegativeMask(result1, a);
    SIMDWriteNegativeMask(result2, b);
}

// Runtime-initialised constants in the game image.
static const SIMDRegister DAT_1467337e0 = SIMDLoad(16.f);
static const SIMDRegister DAT_1467337f0 = SIMDLoad(4.f);
static const SIMDRegister DAT_146733820 = SIMDLoad(0.f, 1.f, 2.f, 3.f);

struct PackedScreenBounds
{
    PackedScreenBounds (void) : minX(0), minY(0), maxX(0), maxY(0) {}
    PackedScreenBounds (const Vector4i& v) : minX((UINT8)v.i), minY((UINT8)v.j), maxX((UINT8)v.k), maxY((UINT8)v.l) {}

    void set(const Vector4i& v) { minX = (UINT8)v.i; minY = (UINT8)v.j; maxX = (UINT8)v.k; maxY = (UINT8)v.l; }
    Vector4i getVector4i(void) const { return Vector4i(minX, minY, maxX, maxY); }
    int getArea(void) const { return ((int)maxX - (int)minX) * ((int)maxY - (int)minY); }
    bool operator==(const PackedScreenBounds& o) { return *(UINT32*)this == *(UINT32*)&o; }

    UINT8   minX;
    UINT8   minY;
    UINT8   maxX;
    UINT8   maxY;
};

class BlockRasterBuffer
{
public:
    enum
    {
        RectBlockWidthLog2      = 3,
        RectBlockHeightLog2     = 2,
        RectBlockWidth          = (1 << RectBlockWidthLog2),
        RectBlockHeight         = (1 << RectBlockHeightLog2),

        RasterBlockSizeLog2     = 2,
        RasterBlockSize         = 4,
        RasterBlocksTotalPerDim = 64 / RasterBlockSize,
        RasterBlocksTotal       = RasterBlocksTotalPerDim * RasterBlocksTotalPerDim,

        TileSizeLog2            = 4,
        TileSize                = (1 << TileSizeLog2),
        RasterBlocksPerTile     = TileSize / RasterBlockSize
    };

    BlockRasterBuffer(void) : m_blocks(NULL) {}

    UINT32* getBufferPtr(void) { return m_blocks; }
    bool isEmpty(void) const { return m_blocks == NULL; }
    Vector4i getBlockRect(void) const { return m_blockRect.getVector4i(); }
    int getNumRectBlocks(void) const { return m_blockRect.getArea(); }

    Vector4i getBounds(void) const
    {
        return Vector4i(
            m_blockRect.minX << RectBlockWidthLog2,
            m_blockRect.minY << RectBlockHeightLog2,
            m_blockRect.maxX << RectBlockWidthLog2,
            m_blockRect.maxY << RectBlockHeightLog2);
    }

    UMBRA_FORCE_INLINE UINT32* getRectBlockPtr(int blockX, int blockY) const
    {
        int     rectBlockStride = getRectBlockStride();
        int     localBlockY     = blockY - m_blockRect.minY;
        int     localBlockX     = blockX - m_blockRect.minX;
        return &m_blocks[localBlockY*rectBlockStride + localBlockX];
    }

    UMBRA_FORCE_INLINE UINT16* getRasterBlockPtr(int blockX, int blockY) const
    {
        UINT16* ptr                 = (UINT16*)m_blocks;
        int     rasterBlockStride   = getRasterBlockStride();
        int     localBlockY         = blockY - m_blockRect.minY;
        int     localBlockX         = blockX - 2*m_blockRect.minX;
        return &ptr[localBlockY*rasterBlockStride + localBlockX];
    }

    int getRectBlockStride(void) const { return (m_blockRect.maxX - m_blockRect.minX); }
    int getRasterBlockStride(void) const { return getRectBlockStride() * 2; }

private:
    PackedScreenBounds  m_blockRect;
    UINT32*             m_blocks;
};

template <int NumActivePlanes>
static UMBRA_FORCE_INLINE UINT32 rasterizePortalBlock(const SIMDRegister& blockC, const SIMDRegister& cxStep, const SIMDRegister& cyStep)
{
    // Is outside masks.
    SIMDRegister scan0Mask;
    SIMDRegister scan1Mask;
    SIMDRegister scan2Mask;
    SIMDRegister scan3Mask;

    // Apply plane tests to each scanline outside mask.
#define COMPUTE_PLANE_MASKS(PLANE_NDX) do { SIMDRegister scanC = SIMDReplicate(blockC, PLANE_NDX); SIMDRegister scanCYStep = SIMDReplicate(cyStep, PLANE_NDX); SIMDRegister cxOffsets = SIMDReplicate(cxStep, PLANE_NDX); SIMDRegister scan0C = SIMDMultiplyAdd(cxOffsets, DAT_146733820, scanC); SIMDRegister scan1C = SIMDAdd(scan0C, scanCYStep); SIMDRegister scan2C = SIMDAdd(scan1C, scanCYStep); SIMDRegister scan3C = SIMDAdd(scan2C, scanCYStep); if (PLANE_NDX == 0) { scan0Mask = scan0C; scan1Mask = scan1C; scan2Mask = scan2C; scan3Mask = scan3C; } else { scan0Mask = SIMDBitwiseAnd(scan0Mask, scan0C); scan1Mask = SIMDBitwiseAnd(scan1Mask, scan1C); scan2Mask = SIMDBitwiseAnd(scan2Mask, scan2C); scan3Mask = SIMDBitwiseAnd(scan3Mask, scan3C); } } while (0)

    COMPUTE_PLANE_MASKS(0);
    if (NumActivePlanes >= 2) COMPUTE_PLANE_MASKS(1);
    if (NumActivePlanes >= 3) COMPUTE_PLANE_MASKS(2);
    if (NumActivePlanes >= 4) COMPUTE_PLANE_MASKS(3);

#undef COMPUTE_PLANE_MASKS

    return SIMDExtract16Signs(scan0Mask, scan1Mask, scan2Mask, scan3Mask);
}

class RasterizerImpl
{
private:
    BlockRasterBuffer& buf;
    const BlockRasterBuffer& mask;
    Vector4i bounds;
    SIMDRegister cBase;
    SIMDRegister cxStep;
    SIMDRegister cyStep;

public:
    UMBRA_FORCE_INLINE RasterizerImpl(
        BlockRasterBuffer& buf,
        const BlockRasterBuffer& mask,
        const Vector4i& bounds)
        : buf(buf), mask(mask), bounds(bounds)
    {
    }

    UINT32 Umbra_RasterizerImpl_processTileBlocks(int blockXMin, int blockYMin, int blockXMax, int blockYMax);

private:
    RasterizerImpl(const RasterizerImpl&);
    RasterizerImpl& operator=(const RasterizerImpl&);

    struct BlockIterator
    {
        UMBRA_FORCE_INLINE BlockIterator(
            int x0, int y0, int x1, int y1,
            SIMDRegister cornerC, SIMDRegister blockXStep, SIMDRegister blockYStep,
            BlockRasterBuffer& dst, const BlockRasterBuffer& mask)
        {
            scanlineC = cornerC;
            currentC = cornerC;
            xStep = blockXStep;
            yStep = blockYStep;
            rowLen = x1 - x0;
            dstPtr = dst.getRasterBlockPtr(x0, y0);
            maskPtr = mask.getRasterBlockPtr(x0, y0);
            dstSkip = dst.getRasterBlockStride() - rowLen + 1;
            maskSkip = mask.getRasterBlockStride() - rowLen + 1;
            count = rowLen * (y1 - y0);
            leftInRow = --rowLen;
        }

        UMBRA_FORCE_INLINE void next()
        {
            if (!leftInRow)
            {
                leftInRow = rowLen;
                scanlineC = SIMDAdd(scanlineC, yStep);
                currentC = scanlineC;
                dstPtr += dstSkip;
                maskPtr += maskSkip;
            }
            else
            {
                --leftInRow;
                currentC = SIMDAdd(currentC, xStep);
                dstPtr++;
                maskPtr++;
            }
        }

        UINT16* dstPtr;
        const UINT16* maskPtr;
        SIMDRegister currentC;
        SIMDRegister scanlineC;
        SIMDRegister xStep;
        SIMDRegister yStep;
        int rowLen;
        int leftInRow;
        int dstSkip;
        int maskSkip;
        int count;
    };

    struct TileIterator
    {
        UMBRA_FORCE_INLINE TileIterator(
            int x0, int y0, int x1, int y1,
            SIMDRegister cBase, SIMDRegister cxStep, SIMDRegister cyStep)
        {
            int blockToTile = BlockRasterBuffer::TileSizeLog2 - BlockRasterBuffer::RasterBlockSizeLog2;
            int tileXMin = x0 >> blockToTile;
            int tileXMax = (x1 + BlockRasterBuffer::RasterBlocksPerTile-1) >> blockToTile;
            int tileYMin = y0 >> blockToTile;
            int tileYMax = (y1 + BlockRasterBuffer::RasterBlocksPerTile-1) >> blockToTile;
            SIMDRegister xOfs = SIMDIntToFloat(SIMDLoad32(tileXMin));
            SIMDRegister yOfs = SIMDIntToFloat(SIMDLoad32(tileYMin));
            xStep = SIMDMultiply(cxStep, DAT_1467337e0);
            yStep = SIMDMultiply(cyStep, DAT_1467337e0);
            blockXStep = SIMDMultiply(cxStep, DAT_1467337f0);
            blockYStep = SIMDMultiply(cyStep, DAT_1467337f0);
            int xBlockOfs = x0 & (BlockRasterBuffer::RasterBlocksPerTile - 1);
            int yBlockOfs = y0 & (BlockRasterBuffer::RasterBlocksPerTile - 1);
            blockXStartOfs = SIMDMultiply(blockXStep, SIMDLoad((float)xBlockOfs));
            blockYStartOfs = SIMDMultiply(blockYStep, SIMDLoad((float)yBlockOfs));
            scanlineC = SIMDMultiplyAdd(yStep, yOfs, SIMDMultiplyAdd(xStep, xOfs, cBase));
            currentC = scanlineC;
            rowStart = tileXMin;
            rowEnd = tileXMax - 1;
            x = rowStart;
            y = tileYMin;
            count = (tileXMax - tileXMin) * (tileYMax - tileYMin);
            blockOfs = SIMDAdd(blockXStartOfs, blockYStartOfs);
        }

        UMBRA_FORCE_INLINE void next()
        {
            if (x == rowEnd)
            {
                scanlineC = SIMDAdd(scanlineC, yStep);
                currentC = scanlineC;
                blockOfs = blockXStartOfs;
                blockYStartOfs = SIMDZero();
                x = rowStart;
                y++;
            }
            else
            {
                currentC = SIMDAdd(currentC, xStep);
                blockOfs = blockYStartOfs;
                x++;
            }
        }

        SIMDRegister currentC;
        SIMDRegister scanlineC;
        SIMDRegister blockOfs;
        SIMDRegister xStep;
        SIMDRegister yStep;
        SIMDRegister blockXStep;
        SIMDRegister blockYStep;
        SIMDRegister blockXStartOfs;
        SIMDRegister blockYStartOfs;
        int rowStart;
        int rowEnd;
        int x;
        int y;
        int count;
    };

    UMBRA_FORCE_INLINE BlockIterator iterateBlocks(int x0, int y0, int x1, int y1,
        SIMDRegister xStep, SIMDRegister yStep, SIMDRegister cornerC)
    {
        return BlockIterator(x0, y0, x1, y1, cornerC, xStep, yStep, buf, mask);
    }

    UMBRA_FORCE_INLINE BlockIterator iterateBlocks(int x0, int y0, int x1, int y1)
    {
        SIMDRegister xOfs = SIMDIntToFloat(SIMDLoad32(x0));
        SIMDRegister yOfs = SIMDIntToFloat(SIMDLoad32(y0));
        SIMDRegister blockXStep = SIMDMultiply(cxStep, DAT_1467337f0);
        SIMDRegister blockYStep = SIMDMultiply(cyStep, DAT_1467337f0);
        SIMDRegister cornerC = SIMDMultiplyAdd(blockYStep, yOfs, SIMDMultiplyAdd(blockXStep, xOfs, cBase));
        return iterateBlocks(x0, y0, x1, y1, blockXStep, blockYStep, cornerC);
    }

    UMBRA_FORCE_INLINE TileIterator iterateTiles(int x0, int y0, int x1, int y1)
    {
        return TileIterator(x0, y0, x1, y1, cBase, cxStep, cyStep);
    }

    UMBRA_FORCE_INLINE UINT32 updateBlock(UINT16* dst, UINT32 mask, UINT32 portal)
    {
        UINT32 cur = *dst;
        UINT32 res = cur | (mask & portal);
        *dst = (UINT16)res;
        return res ^ cur;
    }

    UMBRA_FORCE_INLINE void computeNearFarOffsets(SIMDRegister& near_offset, SIMDRegister& far_offset, const SIMDRegister& blockXStep, const SIMDRegister& blockYStep)
    {
        SIMDRegister blockX = SIMDSub(blockXStep, cxStep);
        SIMDRegister blockY = SIMDSub(blockYStep, cyStep);
        SIMDRegister xNeg = SIMDCompareGT(SIMDZero(), cxStep);
        SIMDRegister yNeg = SIMDCompareGT(SIMDZero(), cyStep);
        near_offset = SIMDAdd(SIMDBitwiseAnd(blockX, xNeg), SIMDBitwiseAnd(blockY, yNeg));
        far_offset = SIMDAdd(SIMDBitwiseAndNot(blockX, xNeg), SIMDBitwiseAndNot(blockY, yNeg));
    }

    UMBRA_FORCE_INLINE UINT32 processRasterBlocks(BlockIterator& iter, const SIMDRegister& nearCornerOfs, const SIMDRegister& farCornerOfs)
    {
        UINT32 changedMask = 0;
        UINT32 srcMask = 0;
        // Dirty trick to avoid having to branch inside loop: we write the first UINT16 twice
        UINT16* dstPtr = iter.dstPtr;
        UINT32 portalMask = 0;
        int nearMask;
        int farMask;

        SIMDWriteNegativeMask2(nearMask, farMask,
            SIMDAdd(iter.currentC, nearCornerOfs), SIMDAdd(iter.currentC, farCornerOfs));

        while (iter.count--)
        {
            UINT32 prevSrc = srcMask;
            UINT16* prevDst = dstPtr;
            UINT32 prevPortal = portalMask;
            srcMask = *iter.maskPtr;
            dstPtr = iter.dstPtr;

            bool isFullyOutside = (nearMask != FullNegativeMask);
            bool isFullyInside = (farMask == FullNegativeMask);
            SIMDRegister blockC = iter.currentC;

            // get negative masks for next block
            iter.next();
            SIMDWriteNegativeMask2(nearMask, farMask,
                SIMDAdd(iter.currentC, nearCornerOfs), SIMDAdd(iter.currentC, farCornerOfs));

            // retrieve portalMask for current block
            if (isFullyOutside || !srcMask)
                portalMask = 0;
            else if (isFullyInside)
                portalMask = 0xFFFF;
            else
                portalMask = rasterizePortalBlock<4>(blockC, cxStep, cyStep);

            changedMask |= updateBlock(prevDst, prevSrc, prevPortal);
        }

        // loop footer
        changedMask |= updateBlock(dstPtr, srcMask, portalMask);
        return changedMask;
    }

    UMBRA_FORCE_INLINE UINT32 processTileBlocks(int blockXMin, int blockYMin, int blockXMax, int blockYMax)
    {
        TileIterator iter = iterateTiles(blockXMin, blockYMin, blockXMax, blockYMax);

        SIMDRegister nearCornerOfs, farCornerOfs;
        SIMDRegister nearCornerOfsBlock, farCornerOfsBlock;
        computeNearFarOffsets(nearCornerOfs, farCornerOfs, iter.xStep, iter.yStep);
        computeNearFarOffsets(nearCornerOfsBlock, farCornerOfsBlock, iter.blockXStep, iter.blockYStep);

        int nearMask, farMask;
        SIMDWriteNegativeMask2(nearMask, farMask,
            SIMDAdd(iter.currentC, nearCornerOfs), SIMDAdd(iter.currentC, farCornerOfs));

        UINT32 changedMask = 0;
        while (iter.count--)
        {
            bool isFullyOutside = (nearMask != FullNegativeMask);
            bool isFullyInside = (farMask == FullNegativeMask);
            int xOfs = iter.x << (BlockRasterBuffer::TileSizeLog2 - BlockRasterBuffer::RasterBlockSizeLog2);
            int yOfs = iter.y << (BlockRasterBuffer::TileSizeLog2 - BlockRasterBuffer::RasterBlockSizeLog2);
            SIMDRegister blockC = SIMDAdd(iter.currentC, iter.blockOfs);

            iter.next();
            SIMDWriteNegativeMask2(nearMask, farMask,
                SIMDAdd(iter.currentC, nearCornerOfs), SIMDAdd(iter.currentC, farCornerOfs));

            if (isFullyOutside)
                continue;

            int x0 = max2(blockXMin, xOfs);
            int y0 = max2(blockYMin, yOfs);
            int x1 = min2(blockXMax, xOfs + BlockRasterBuffer::RasterBlocksPerTile);
            int y1 = min2(blockYMax, yOfs + BlockRasterBuffer::RasterBlocksPerTile);

            if (isFullyInside)
            {
                x0 = x0 >> 1;
                x1 = (x1 + 1) >> 1;
                int rowLen = x1 - x0;
                int numRows = y1 - y0;
                UINT32* dstPtr = buf.getRectBlockPtr(x0, y0);
                const UINT32* maskPtr = mask.getRectBlockPtr(x0, y0);
                int dstSkip = buf.getRectBlockStride() - rowLen;
                int maskSkip = mask.getRectBlockStride() - rowLen;
                while (numRows--)
                {
                    int x = rowLen;
                    while (x--)
                    {
                        UINT32 dst = *dstPtr;
                        UINT32 res = dst | *maskPtr++;
                        changedMask |= (res ^ dst);
                        *dstPtr++ = res;
                    }
                    dstPtr += dstSkip;
                    maskPtr += maskSkip;
                }
            }
            else
            {
                BlockIterator blockIter = iterateBlocks(x0, y0, x1, y1, iter.blockXStep, iter.blockYStep, blockC);
                changedMask |= processRasterBlocks(blockIter, nearCornerOfsBlock, farCornerOfsBlock);
            }
        }

        return changedMask;
    }
};

UINT32 RasterizerImpl::Umbra_RasterizerImpl_processTileBlocks(int blockXMin, int blockYMin, int blockXMax, int blockYMax)
{
    TileIterator iter = iterateTiles(blockXMin, blockYMin, blockXMax, blockYMax);

    SIMDRegister nearCornerOfs, farCornerOfs;
    SIMDRegister nearCornerOfsBlock, farCornerOfsBlock;
    computeNearFarOffsets(nearCornerOfs, farCornerOfs, iter.xStep, iter.yStep);
    computeNearFarOffsets(nearCornerOfsBlock, farCornerOfsBlock, iter.blockXStep, iter.blockYStep);

    int nearMask, farMask;
    SIMDWriteNegativeMask2(nearMask, farMask,
        SIMDAdd(iter.currentC, nearCornerOfs), SIMDAdd(iter.currentC, farCornerOfs));

    UINT32 changedMask = 0;
    while (iter.count--)
    {
        bool isFullyOutside = (nearMask != FullNegativeMask);
        bool isFullyInside = (farMask == FullNegativeMask);
        int xOfs = iter.x << (BlockRasterBuffer::TileSizeLog2 - BlockRasterBuffer::RasterBlockSizeLog2);
        int yOfs = iter.y << (BlockRasterBuffer::TileSizeLog2 - BlockRasterBuffer::RasterBlockSizeLog2);
        SIMDRegister blockC = SIMDAdd(iter.currentC, iter.blockOfs);

        iter.next();
        SIMDWriteNegativeMask2(nearMask, farMask,
            SIMDAdd(iter.currentC, nearCornerOfs), SIMDAdd(iter.currentC, farCornerOfs));

        if (isFullyOutside)
            continue;

        int x0 = max2(blockXMin, xOfs);
        int y0 = max2(blockYMin, yOfs);
        int x1 = min2(blockXMax, xOfs + BlockRasterBuffer::RasterBlocksPerTile);
        int y1 = min2(blockYMax, yOfs + BlockRasterBuffer::RasterBlocksPerTile);

        if (isFullyInside)
        {
            x0 = x0 >> 1;
            x1 = (x1 + 1) >> 1;
            int rowLen = x1 - x0;
            int numRows = y1 - y0;
            UINT32* dstPtr = buf.getRectBlockPtr(x0, y0);
            const UINT32* maskPtr = mask.getRectBlockPtr(x0, y0);
            int dstSkip = buf.getRectBlockStride() - rowLen;
            int maskSkip = mask.getRectBlockStride() - rowLen;
            while (numRows--)
            {
                int x = rowLen;
                while (x--)
                {
                    UINT32 dst = *dstPtr;
                    UINT32 res = dst | *maskPtr++;
                    changedMask |= (res ^ dst);
                    *dstPtr++ = res;
                }
                dstPtr += dstSkip;
                maskPtr += maskSkip;
            }
        }
        else
        {
            BlockIterator blockIter = iterateBlocks(x0, y0, x1, y1, iter.blockXStep, iter.blockYStep, blockC);
            changedMask |= processRasterBlocks(blockIter, nearCornerOfsBlock, farCornerOfsBlock);
        }
    }

    return changedMask;
}

} // namespace Umbra
}   // namespace f4m_142922040
#pragma pop_macro("COMPUTE_PLANE_MASKS")
#pragma pop_macro("SIMDAdd")
#pragma pop_macro("SIMDBitwiseAnd")
#pragma pop_macro("SIMDBitwiseAndNot")
#pragma pop_macro("SIMDCompareGT")
#pragma pop_macro("SIMDExtract16Signs")
#pragma pop_macro("SIMDIntToFloat")
#pragma pop_macro("SIMDLoad32")
#pragma pop_macro("SIMDMultiply")
#pragma pop_macro("SIMDMultiplyAdd")
#pragma pop_macro("SIMDReplicate")
#pragma pop_macro("SIMDSub")
#pragma pop_macro("SIMDZero")
#pragma pop_macro("UMBRA_FORCE_INLINE")

// @f4 0x142922830
// ?rasterize@RasterizerImpl@Umbra@@QEAA_NXZ
namespace f4m_142922840 {
// Q14: Use the startup values for both scales and the sample offsets.
static const __m128 DAT_1467337f0 = _mm_set1_ps(4.0f);                   // pixels per block
static const __m128 DAT_146733820 = _mm_setr_ps(0.0f, 1.0f, 2.0f, 3.0f); // sample offsets inside a block row
static const __m128 DAT_1467337e0 = _mm_set1_ps(16.0f);                  // pixels per tile

// PDB 1.10.155 names Umbra::RasterizerImpl::rasterize, BlockRasterBuffer, BlockIterator, TileIterator and
// processRasterBlocks. The other helper names, the field names and the layouts are not from the PDB. They are descriptive
// names, most of them carried over from the shared draft on the site that this version builds on.
namespace Umbra
{
    // Q14: Keep the vector operations inline and pass their inputs by reference.
    static __forceinline __m128 simdSub(const __m128& a, const __m128& b)
    {
        return _mm_sub_ps(a, b);
    }

    static __forceinline __m128 simdAndNot(const __m128& a, const __m128& b)
    {
        return _mm_andnot_ps(a, b);
    }

    static __forceinline __m128 simdLess(const __m128& a, const __m128& b)
    {
        return _mm_cmplt_ps(a, b);
    }

    static __forceinline __m128 simdZero()
    {
        return _mm_setzero_ps();
    }

    // Q14: Return the selected coordinate by reference, keeping the first on ties.
    template <class T> inline const T& max2(const T& a, const T& b) { return (a >= b) ? a : b; }
    template <class T> inline const T& min2(const T& a, const T& b) { return (a <= b) ? a : b; }

    struct BlockRasterBuffer
    {
        uint8_t m_minX;
        uint8_t m_minY;
        uint8_t m_maxX;
        uint8_t m_maxY;
        uint32_t m_unk04;
        uint16_t* m_blocks;

        int getWidth() const { return m_maxX - m_minX; }
        uint32_t* getBlockPair(int x, int y) const { return (uint32_t*)m_blocks + ((y - m_minY) * getWidth() - m_minX + x); }
        uint16_t* getBlock(int x, int y) const { return m_blocks + (x + 2 * ((y - m_minY) * getWidth() - m_minX)); }
    };

    class RasterizerImpl
    {
    public:
        struct BlockIterator
        {
            uint16_t* m_dst;
            const uint16_t* m_src;
            __m128 m_pos;
            __m128 m_rowPos;
            __m128 m_dx;
            __m128 m_dy;
            int m_lastColumn;
            int m_column;
            int m_dstSkip;
            int m_srcSkip;
            int m_count;

            __forceinline void next();
        };

        struct TileIterator
        {
            __m128 m_pos;
            __m128 m_rowPos;
            __m128 m_offset;
            __m128 m_tileDx;
            __m128 m_tileDy;
            __m128 m_blockDx;
            __m128 m_blockDy;
            __m128 m_columnOffset;
            __m128 m_rowOffset;
            int m_firstX;
            int m_lastX;
            int m_x;
            int m_y;
            int m_count;

            // Q14: Take the two gradients by value and the origin by reference.
            __forceinline TileIterator(int x0, int y0, int x1, int y1, const __m128& origin, __m128 dx, __m128 dy);
            __forceinline void next();
        };

        BlockRasterBuffer* m_target;
        BlockRasterBuffer* m_source;
        int m_x0;
        int m_y0;
        int m_x1;
        int m_y1;
        __m128 m_origin;
        __m128 m_dx;
        __m128 m_dy;

        bool rasterize();

    private:
        // Q14: Inline the three scans with four scalar limits and return each iterator by value.
        __forceinline BlockIterator getBlockIterator(int x0, int y0, int x1, int y1);
        __forceinline BlockIterator getBlockIterator(int x0, int y0, int x1, int y1, const __m128& dx, const __m128& dy, const __m128& pos);
        __forceinline TileIterator getTileIterator(int x0, int y0, int x1, int y1);
        // Q14: Keep tile and block bounds separate. Only the tile test replaces the X gradient in place.
        __forceinline void getExtents(__m128& mn, __m128& mx, const __m128& dx, const __m128& dy) const
        {
            __m128 negX = m_dx;
            __m128 farX = simdSub(dx, m_dx);
            __m128 farY = simdSub(dy, m_dy);
            __m128 negY = simdLess(m_dy, simdZero());
            negX = simdLess(negX, simdZero());
            mn = _mm_add_ps(_mm_and_ps(negX, farX), _mm_and_ps(negY, farY));
            mx = _mm_add_ps(simdAndNot(negX, farX), simdAndNot(negY, farY));
        }
        __forceinline void getBlockExtents(__m128& mn, __m128& mx, const __m128& dx, const __m128& dy) const
        {
            __m128 farX = simdSub(dx, m_dx);
            __m128 farY = simdSub(dy, m_dy);
            __m128 negY = simdLess(m_dy, simdZero());
            __m128 negX = simdLess(m_dx, simdZero());
            mn = _mm_add_ps(_mm_and_ps(negX, farX), _mm_and_ps(negY, farY));
            mx = _mm_add_ps(simdAndNot(negX, farX), simdAndNot(negY, farY));
        }
        __forceinline unsigned int getSampleMask(__m128 pos) const;
        struct Corners { __m128 mn, mx; };
        __forceinline unsigned int processRasterBlocks(BlockIterator& it, const __m128& start, const Corners& limits);
        __forceinline unsigned int processRasterBlocksExact(BlockIterator& it);
        __forceinline unsigned int rasterizeBlocks(int x0, int y0, int x1, int y1);
        __forceinline unsigned int rasterizeBlocksExact(int x0, int y0, int x1, int y1);
        __forceinline unsigned int rasterizeTiles(int x0, int y0, int x1, int y1);
    };

    static __forceinline __m128 splat(int i)
    {
        return _mm_cvtepi32_ps(_mm_set1_epi32(i));
    }

    void RasterizerImpl::BlockIterator::next()
    {
        if (m_column == 0)
        {
            m_column = m_lastColumn;
            m_rowPos = _mm_add_ps(m_rowPos, m_dy);
            m_dst += m_dstSkip;
            m_src += m_srcSkip;
            m_pos = m_rowPos;
        }
        else
        {
            m_column--;
            m_dst++;
            m_src++;
            m_pos = _mm_add_ps(m_pos, m_dx);
        }
    }

    // Q14: Update the position before resetting or advancing the column.
    void RasterizerImpl::TileIterator::next()
    {
        if (m_x == m_lastX)
        {
            m_y++;
            m_rowPos = _mm_add_ps(m_rowPos, m_tileDy);
            m_pos = m_rowPos;
            m_x = m_firstX;
            m_offset = m_columnOffset;
            m_rowOffset = simdZero();
        }
        else
        {
            m_pos = _mm_add_ps(m_pos, m_tileDx);
            m_x++;
            m_offset = m_rowOffset;
        }
    }

    RasterizerImpl::TileIterator::TileIterator(int x0, int y0, int x1, int y1, const __m128& origin, __m128 dx, __m128 dy)
    {
        int tx0 = x0 >> 2;
        int ty0 = y0 >> 2;
        int tx1 = (x1 + 3) >> 2;
        int ty1 = (y1 + 3) >> 2;
        // Q14: Broadcast both offsets first. Add the row and column offsets before saving them separately.
        __m128 subX = _mm_set1_ps((float)(x0 & 3));
        __m128 subY = _mm_set1_ps((float)(y0 & 3));
        m_tileDx = _mm_mul_ps(dx, DAT_1467337e0);
        m_tileDy = _mm_mul_ps(dy, DAT_1467337e0);
        m_blockDx = _mm_mul_ps(dx, DAT_1467337f0);
        m_blockDy = _mm_mul_ps(dy, DAT_1467337f0);
        const __m128 column = _mm_mul_ps(subX, m_blockDx);
        const __m128 row = _mm_mul_ps(subY, m_blockDy);
        m_rowPos = _mm_add_ps(_mm_add_ps(_mm_mul_ps(splat(tx0), m_tileDx), origin), _mm_mul_ps(splat(ty0), m_tileDy));
        m_pos = m_rowPos;
        m_offset = _mm_add_ps(row, column);
        m_columnOffset = column;
        m_rowOffset = row;
        m_firstX = tx0;
        m_lastX = tx1 - 1;
        m_x = tx0;
        m_y = ty0;
        m_count = (ty1 - ty0) * (tx1 - tx0);
    }

    RasterizerImpl::TileIterator RasterizerImpl::getTileIterator(int x0, int y0, int x1, int y1)
    {
        return TileIterator(x0, y0, x1, y1, m_origin, m_dx, m_dy);
    }

    RasterizerImpl::BlockIterator RasterizerImpl::getBlockIterator(int x0, int y0, int x1, int y1)
    {
        __m128 dx = _mm_mul_ps(m_dx, DAT_1467337f0);
        __m128 dy = _mm_mul_ps(m_dy, DAT_1467337f0);
        __m128 pos = _mm_add_ps(_mm_add_ps(_mm_mul_ps(splat(x0), dx), m_origin), _mm_mul_ps(splat(y0), dy));
        return getBlockIterator(x0, y0, x1, y1, dx, dy, pos);
    }

    RasterizerImpl::BlockIterator RasterizerImpl::getBlockIterator(int x0, int y0, int x1, int y1, const __m128& dx, const __m128& dy, const __m128& pos)
    {
        BlockIterator it;
        const BlockRasterBuffer* target = m_target;
        const BlockRasterBuffer* source = m_source;
        int width = x1 - x0;
        it.m_rowPos = pos;
        it.m_pos = pos;
        it.m_dx = dx;
        it.m_dy = dy;
        it.m_dst = target->getBlock(x0, y0);
        it.m_src = source->getBlock(x0, y0);
        // Q14: Read each pitch at its skip calculation and decrement the width after the area calculation.
        it.m_dstSkip = target->getWidth() * 2 - width + 1;
        it.m_srcSkip = source->getWidth() * 2 - width + 1;
        it.m_count = (y1 - y0) * width;
        --width;
        it.m_lastColumn = width;
        it.m_column = width;
        return it;
    }

    // Q14: Compute the first row in a lane helper, then advance each edge through the other three rows.
    template<int lane> static __forceinline __m128 firstRow(const __m128& pos, const __m128& dx)
    {
        __m128 across = _mm_shuffle_ps(dx, dx, lane);
        __m128 start = _mm_shuffle_ps(pos, pos, lane);
        return _mm_add_ps(_mm_mul_ps(across, DAT_146733820), start);
    }

    unsigned int RasterizerImpl::getSampleMask(__m128 pos) const
    {
        // Q14: Load both gradient pairs together. Reuse each vector for the second edge of its pair.
        __m128 ab = m_dy;
        __m128 cd = m_dy;
        const __m128 aStep = _mm_shuffle_ps(ab, ab, 0x00);
        const __m128 a0 = firstRow<0x00>(pos, m_dx);
        const __m128 a1 = _mm_add_ps(a0, aStep);
        const __m128 a2 = _mm_add_ps(a1, aStep);
        const __m128 a3 = _mm_add_ps(a2, aStep);
        ab = _mm_shuffle_ps(ab, ab, 0x55);
        const __m128 b0 = firstRow<0x55>(pos, m_dx);
        const __m128 b1 = _mm_add_ps(b0, ab);
        const __m128 b2 = _mm_add_ps(b1, ab);
        const __m128 b3 = _mm_add_ps(b2, ab);
        const __m128 cStep = _mm_shuffle_ps(cd, cd, 0xaa);
        const __m128 c0 = firstRow<0xaa>(pos, m_dx);
        const __m128 c1 = _mm_add_ps(c0, cStep);
        const __m128 c2 = _mm_add_ps(c1, cStep);
        const __m128 c3 = _mm_add_ps(c2, cStep);
        cd = _mm_shuffle_ps(cd, cd, 0xff);
        const __m128 d0 = firstRow<0xff>(pos, m_dx);
        const __m128 d1 = _mm_add_ps(d0, cd);
        const __m128 d2 = _mm_add_ps(d1, cd);
        const __m128 d3 = _mm_add_ps(d2, cd);
        // Q14: Intersect the four edges from left to right and pack the high row first.
        unsigned int row0 = _mm_movemask_ps(_mm_and_ps(_mm_and_ps(_mm_and_ps(a0, b0), c0), d0));
        unsigned int row1 = _mm_movemask_ps(_mm_and_ps(_mm_and_ps(_mm_and_ps(a1, b1), c1), d1));
        unsigned int row2 = _mm_movemask_ps(_mm_and_ps(_mm_and_ps(_mm_and_ps(a2, b2), c2), d2));
        unsigned int row3 = _mm_movemask_ps(_mm_and_ps(_mm_and_ps(_mm_and_ps(a3, b3), c3), d3));
        return (((row3 << 4 | row2) << 4 | row1) << 4) | row0;
    }

    // Q14: Pass the first position separately from the two bounds. Initialize source bits before the mask.
    unsigned int RasterizerImpl::processRasterBlocks(BlockIterator& it, const __m128& start, const Corners& limits)
    {
        unsigned int changed = 0;
        unsigned int bits = 0;
        unsigned int mask = 0;
        uint16_t* dst = it.m_dst;
        int minBits = _mm_movemask_ps(_mm_add_ps(start, limits.mn));
        int maxBits = _mm_movemask_ps(_mm_add_ps(start, limits.mx));
        while (it.m_count--)
        {
            unsigned int prevBits = bits;
            unsigned int prevMask = mask;
            uint16_t* prevDst = dst;
            dst = it.m_dst;
            bits = *it.m_src;
            __m128 pos = it.m_pos;
            bool rejected = minBits != 0xf;
            bool accepted = maxBits == 0xf;
            it.next();
            minBits = _mm_movemask_ps(_mm_add_ps(it.m_pos, limits.mn));
            maxBits = _mm_movemask_ps(_mm_add_ps(it.m_pos, limits.mx));
            if (rejected || !bits)
                mask = 0;
            else if (accepted)
                mask = 0xffff;
            else
                mask = getSampleMask(pos);
            unsigned int old = *prevDst;
            unsigned int merged = (prevMask & prevBits) | old;
            *prevDst = (uint16_t)merged;
            changed |= merged ^ old;
        }
        unsigned int old = *dst;
        unsigned int merged = (mask & bits) | old;
        *dst = (uint16_t)merged;
        return changed | (merged ^ old);
    }

    unsigned int RasterizerImpl::processRasterBlocksExact(BlockIterator& it)
    {
        __m128 pos = it.m_pos;
        unsigned int changed = 0;
        unsigned int mask = getSampleMask(pos);
        --it.m_count;
        while (it.m_count--)
        {
            unsigned int bits = *it.m_src;
            unsigned int prevMask = mask;
            uint16_t* dst = it.m_dst;
            it.next();
            mask = getSampleMask(it.m_pos);
            unsigned int old = *dst;
            unsigned int merged = (prevMask & bits) | old;
            *dst = (uint16_t)merged;
            changed |= merged ^ old;
        }
        unsigned int old = *it.m_dst;
        unsigned int merged = (*it.m_src & mask) | old;
        *it.m_dst = (uint16_t)merged;
        return changed | (merged ^ old);
    }

    unsigned int RasterizerImpl::rasterizeBlocksExact(int x0, int y0, int x1, int y1)
    {
        BlockIterator it = getBlockIterator(x0, y0, x1, y1);
        return processRasterBlocksExact(it);
    }

    unsigned int RasterizerImpl::rasterizeBlocks(int x0, int y0, int x1, int y1)
    {
        BlockIterator it = getBlockIterator(x0, y0, x1, y1);
        // Q14: Save the starting position before computing the spans. Finish both Y contributions before testing X.
        const __m128 first = it.m_pos;
        __m128 farX = simdSub(it.m_dx, m_dx);
        __m128 farY = simdSub(it.m_dy, m_dy);
        __m128 negY = simdLess(m_dy, simdZero());
        const __m128 minY = _mm_and_ps(negY, farY);
        const __m128 maxY = simdAndNot(negY, farY);
        __m128 negX = simdLess(m_dx, simdZero());
        Corners limits;
        limits.mn = _mm_add_ps(_mm_and_ps(negX, farX), minY);
        limits.mx = _mm_add_ps(simdAndNot(negX, farX), maxY);
        return processRasterBlocks(it, first, limits);
    }

    unsigned int RasterizerImpl::rasterizeTiles(int x0, int y0, int x1, int y1)
    {
        TileIterator tiles = getTileIterator(x0, y0, x1, y1);
        __m128 tileMin;
        __m128 tileMax;
        getExtents(tileMin, tileMax, tiles.m_tileDx, tiles.m_tileDy);
        __m128 blockMin, blockMax;
        getBlockExtents(blockMin, blockMax, tiles.m_blockDx, tiles.m_blockDy);
        // Q14: Group the block bounds after computing them in separate vectors.
        const Corners blocks = { blockMin, blockMax };
        int minBits = _mm_movemask_ps(_mm_add_ps(tiles.m_pos, tileMin));
        int maxBits = _mm_movemask_ps(_mm_add_ps(tiles.m_pos, tileMax));
        unsigned int changed = 0;
        while (tiles.m_count--)
        {
            bool rejected = minBits != 0xf;
            // Q14: Bind both coordinate products to temporary references before moving the iterator.
            const int& tx = tiles.m_x * 4;
            bool accepted = maxBits == 0xf;
            __m128 pos = _mm_add_ps(tiles.m_pos, tiles.m_offset);
            const int& ty = tiles.m_y * 4;
            tiles.next();
            minBits = _mm_movemask_ps(_mm_add_ps(tiles.m_pos, tileMin));
            maxBits = _mm_movemask_ps(_mm_add_ps(tiles.m_pos, tileMax));
            if (rejected)
                continue;
            int bx0 = max2(x0, tx);
            int by0 = max2(y0, ty);
            int bx1 = min2(x1, tx + 4);
            int by1 = min2(y1, ty + 4);
            if (accepted)
            {
                int px0 = bx0 >> 1;
                int width = ((bx1 + 1) >> 1) - px0;
                int height = by1 - by0;
                uint32_t* dst = m_target->getBlockPair(px0, by0);
                const uint32_t* src = m_source->getBlockPair(px0, by0);
                int dstSkip = m_target->getWidth() - width;
                int srcSkip = m_source->getWidth() - width;
                while (height--)
                {
                    for (int i = width; i; i--)
                    {
                        // Q14: Save the source word and read the destination directly for both operations.
                        uint32_t bits = *src++;
                        uint32_t merged = bits | *dst;
                        changed |= merged ^ *dst;
                        *dst++ = merged;
                    }
                    dst += dstSkip;
                    src += srcSkip;
                }
            }
            else
            {
                BlockIterator it = getBlockIterator(bx0, by0, bx1, by1, tiles.m_blockDx, tiles.m_blockDy, pos);
                changed |= processRasterBlocks(it, pos, blocks);
            }
        }
        return changed;
    }

    // src: PDB 1.10.155 0x142922840
    bool RasterizerImpl::rasterize()
    {
        int x0 = m_x0 >> 2;
        int y0 = m_y0 >> 2;
        int x1 = (m_x1 + 3) >> 2;
        int y1 = (m_y1 + 3) >> 2;
        int width = x1 - x0;
        int height = y1 - y0;
        int blocks = width * height;
        unsigned int changed;
        if (blocks > 10 && width != 1 && height != 1)
        {
            if (blocks <= 40)
                changed = rasterizeBlocks(x0, y0, x1, y1);
            else
                changed = rasterizeTiles(x0, y0, x1, y1);
        }
        else
            changed = rasterizeBlocksExact(x0, y0, x1, y1);
        return changed != 0;
    }
}
}   // namespace f4m_142922840

// @f4 0x142923860
// ?rasterizePortal@RasterOps@Umbra@@SA_NAEAVBlockRasterBuffer@2@AEBVVector4i@2@AEBUVQuad@2@AEBUAxisNormals@2@AEBV32@@Z
namespace f4m_142923870 {
extern const __m128 DAT_146733800, DAT_1467337d0, DAT_146733810, DAT_1467337c0;
extern const __m128 DAT_1467337f0, DAT_1467337e0;
// Q14: Give the four column offsets their startup values here so mask writes cannot alias the vector.
static const __m128 DAT_146733820 = _mm_setr_ps(0.0f, 1.0f, 2.0f, 3.0f);
extern const __m128i DAT_142c49190;

// The game symbols identify the method and its argument types. The field, helper, parameter and local names are ours.
namespace Umbra {
class BlockRasterBuffer {
public:
    unsigned char firstX, firstY, endX, endY;
    unsigned short *masks;

    int width() const { return endX - firstX; }

    unsigned int *wordAt(int x, int y) const {
        return reinterpret_cast<unsigned int *>(masks) + ((y - firstY) * width() - firstX + x);
    }

    unsigned short *at(int x, int y) const { return masks + (x + 2 * ((y - firstY) * width() - firstX)); }
};

struct RasterCursor {
    unsigned short *dst;
    const unsigned short *src;
    __m128 edges, rowEdges, stepX, stepY;
    int last, across, dstSkip, srcSkip, count;

    RasterCursor(int left, int top, int right, int bottom, const __m128 &start, const __m128 &xStep,
                 const __m128 &yStep, const BlockRasterBuffer &dest, const BlockRasterBuffer &incoming) {
        rowEdges = start;
        edges = start;
        stepX = xStep;
        stepY = yStep;
        last = right - left;
        dst = dest.at(left, top);
        src = incoming.at(left, top);
        dstSkip = dest.width() * 2 - last + 1;
        srcSkip = incoming.width() * 2 - last + 1;
        count = (bottom - top) * last;
        --last;
        across = last;
    }

    // Q14: Read samples through this reference. The medium scan also uses it for the corner tests.
    const __m128 &position() const { return edges; }

    void advance() {
        if (across == 0) {
            across = last;
            dst += dstSkip;
            src += srcSkip;
            rowEdges = _mm_add_ps(stepY, rowEdges);
            edges = rowEdges;
        } else {
            --across;
            ++dst;
            ++src;
            edges = _mm_add_ps(stepX, edges);
        }
    }
};

class Vector4i {
public:
    int left, top, right, bottom;
};

struct VQuad {
    __m128 x, y, w, extrusion;
};
struct AxisNormals {
    __m128 x, y, w;
};

// Q14: Keep lane selection, row coverage and corner tests inline. Their boundaries affect cursor count operands.
template <int Lane> inline __m128 laneOf(__m128 value) {
    return _mm_shuffle_ps(value, value, Lane * 85);
}

struct BlockCursor {
    __m128 edges, rowEdges, offset, stepX, stepY, tileX, tileY, xOffset, yOffset;
    int firstX, lastX, x, y, count;

    BlockCursor(int left, int top, int right, int bottom, const __m128 &base, __m128 dx, __m128 dy) {
        stepX = _mm_mul_ps(dx, DAT_1467337e0);
        stepY = _mm_mul_ps(dy, DAT_1467337e0);
        tileX = _mm_mul_ps(dx, DAT_1467337f0);
        tileY = _mm_mul_ps(dy, DAT_1467337f0);
        // Q14: Set y directly and keep the bottom limit and both offset broadcasts in their expressions.
        int blockLeft = left >> 2;
        y = top >> 2;
        int blockRight = (right + 3) >> 2;
        xOffset = _mm_mul_ps(_mm_set1_ps(float(left & 3)), tileX);
        yOffset = _mm_mul_ps(_mm_set1_ps(float(top & 3)), tileY);
        offset = _mm_add_ps(yOffset, xOffset);
        firstX = blockLeft;
        lastX = blockRight - 1;
        x = blockLeft;
        count = (((bottom + 3) >> 2) - y) * (blockRight - firstX);
        edges = rowEdges = _mm_add_ps(_mm_add_ps(base, _mm_mul_ps(_mm_cvtepi32_ps(_mm_set1_epi32(x)), stepX)),
                                      _mm_mul_ps(_mm_cvtepi32_ps(_mm_set1_epi32(y)), stepY));
    }

    void advance() {
        if (x == lastX) {
            x = firstX;
            ++y;
            rowEdges = _mm_add_ps(stepY, rowEdges);
            edges = rowEdges;
            offset = xOffset;
            yOffset = _mm_setzero_ps();
        } else {
            ++x;
            edges = _mm_add_ps(stepX, edges);
            offset = yOffset;
        }
    }
};

struct EdgeRasterizer {
    BlockRasterBuffer *destination;
    const BlockRasterBuffer *source;
    Vector4i pixels;
    __m128 base, dx, dy;
    // Q14: Inline the two larger scans with four scalar limits each to preserve the stack layout.
    __forceinline unsigned scanMedium(int left, int top, int right, int bottom) const;
    __forceinline unsigned scanLarge(int left, int top, int right, int bottom) const;
    // Q14: Keep the three corner calculations separate for operand order. The medium scan binds sign masks by
    // reference, the tile scan uses values, and the block scan tests Y first and updates X in place.
    void bounds(__m128 &nearest, __m128 &farthest, const __m128 &stepX, const __m128 &stepY) const {
        __m128 spanX = _mm_sub_ps(stepX, dx);
        __m128 spanY = _mm_sub_ps(stepY, dy);
        const __m128 &negX = _mm_cmplt_ps(dx, _mm_setzero_ps());
        const __m128 &negY = _mm_cmplt_ps(dy, _mm_setzero_ps());
        nearest = _mm_add_ps(_mm_and_ps(negY, spanY), _mm_and_ps(negX, spanX));
        farthest = _mm_add_ps(_mm_andnot_ps(negY, spanY), _mm_andnot_ps(negX, spanX));
    }
    void tileBounds(__m128 &nearest, __m128 &farthest, const BlockCursor &block) const {
        __m128 spanX = _mm_sub_ps(block.tileX, dx);
        __m128 spanY = _mm_sub_ps(block.tileY, dy);
        const __m128 negX = _mm_cmplt_ps(dx, _mm_setzero_ps());
        const __m128 negY = _mm_cmplt_ps(dy, _mm_setzero_ps());
        nearest = _mm_add_ps(_mm_and_ps(negY, spanY), _mm_and_ps(negX, spanX));
        farthest = _mm_add_ps(_mm_andnot_ps(negY, spanY), _mm_andnot_ps(negX, spanX));
    }
    void blockBounds(__m128 &nearest, __m128 &farthest, const BlockCursor &block) const {
        const __m128 negY = _mm_cmplt_ps(dy, _mm_setzero_ps());
        __m128 negX = dx;
        __m128 spanX = _mm_sub_ps(block.stepX, dx);
        __m128 spanY = _mm_sub_ps(block.stepY, dy);
        negX = _mm_cmplt_ps(negX, _mm_setzero_ps());
        nearest = _mm_add_ps(_mm_and_ps(negY, spanY), _mm_and_ps(negX, spanX));
        farthest = _mm_add_ps(_mm_andnot_ps(negY, spanY), _mm_andnot_ps(negX, spanX));
    }
};

static inline const int &larger(const int &a, const int &b) {
    return a >= b ? a : b;
}
static inline const int &smaller(const int &a, const int &b) {
    return a <= b ? a : b;
}

inline unsigned coveredRow(__m128 a, __m128 b, __m128 c, __m128 d) {
    return _mm_movemask_ps(_mm_and_ps(_mm_and_ps(_mm_and_ps(a, b), c), d));
}

inline int cornerMask(const __m128 &edge, const __m128 &offset) {
    return _mm_movemask_ps(_mm_add_ps(edge, offset));
}

__forceinline unsigned EdgeRasterizer::scanLarge(int left, int top, int right, int bottom) const {
    BlockCursor block(left, top, right, bottom, base, dx, dy);
    __m128 blockMin, blockMax, tileMin, tileMax;
    blockBounds(blockMin, blockMax, block);
    tileBounds(tileMin, tileMax, block);
    unsigned changes = 0;
    int blockNear, blockFar;
    blockNear = cornerMask(block.edges, blockMin);
    blockFar = cornerMask(block.edges, blockMax);
    while (block.count) {
        --block.count;
        bool outside = blockNear != 15, inside = blockFar == 15;
        // Q14: Bind the two products to temporaries before moving to the next block.
        const int &tileLeft = block.x * 4, &tileTop = block.y * 4;
        __m128 at = _mm_add_ps(block.offset, block.edges);
        block.advance();
        blockNear = cornerMask(block.edges, blockMin);
        blockFar = cornerMask(block.edges, blockMax);
        if (outside)
            continue;
        int x0 = larger(left, tileLeft), y0 = larger(top, tileTop);
        int x1 = smaller(right, tileLeft + 4), y1 = smaller(bottom, tileTop + 4);
        if (inside) {
            // Fully covered blocks merge pairs of adjacent masks as words.
            int first = x0 >> 1, width = ((x1 + 1) >> 1) - first;
            int rows = y1 - y0;
            unsigned int *dst = destination->wordAt(first, y0);
            const unsigned int *src = source->wordAt(first, y0);
            int dstSkip = destination->width() - width, srcSkip = source->width() - width;
            while (rows--) {
                // Q14: The post-decrement test keeps the word count separate from the change bits.
                int n = width;
                while (n--) {
                    unsigned int old = *dst;
                    unsigned int value = *src++ | old;
                    changes |= value ^ old;
                    *dst++ = value;
                }
                dst += dstSkip;
                src += srcSkip;
            }
        } else {
            RasterCursor cursor(x0, y0, x1, y1, at, block.tileX, block.tileY, *destination, *source);
            // Q14: Start coverage before the mask here. The medium scan needs the opposite register order.
            unsigned coverage = 0, partial = 0, mask = 0;
            unsigned short *previous = cursor.dst;
            int nearMask, farMask;
            nearMask = cornerMask(cursor.edges, tileMin);
            farMask = cornerMask(cursor.edges, tileMax);
            while (cursor.count) {
                --cursor.count;
                // Advance the cursor before committing the previous tile.
                unsigned oldCoverage = coverage, oldMask = mask;
                coverage = *cursor.src;
                unsigned short *output = previous;
                previous = cursor.dst;
                __m128 sample = cursor.position();
                bool empty = nearMask != 15, full = farMask == 15;
                cursor.advance();
                nearMask = cornerMask(cursor.edges, tileMin);
                farMask = cornerMask(cursor.edges, tileMax);
                if (empty || !coverage) {
                    mask = 0;
                } else if (full) {
                    mask = 0xffff;
                } else {
                    // Q14: Expand all four edges in both partial-tile paths and pack the rows from high to low.
                    const __m128 adx = laneOf<0>(dx);
                    const __m128 aOrigin = laneOf<0>(sample);
                    const __m128 ady = laneOf<0>(dy);
                    const __m128 a0 = _mm_add_ps(_mm_mul_ps(adx, DAT_146733820), aOrigin);
                    const __m128 a1 = _mm_add_ps(a0, ady);
                    const __m128 a2 = _mm_add_ps(a1, ady);
                    const __m128 a3 = _mm_add_ps(a2, ady);
                    const __m128 bdx = laneOf<1>(dx);
                    const __m128 bOrigin = laneOf<1>(sample);
                    const __m128 bdy = laneOf<1>(dy);
                    const __m128 b0 = _mm_add_ps(_mm_mul_ps(bdx, DAT_146733820), bOrigin);
                    const __m128 b1 = _mm_add_ps(b0, bdy);
                    const __m128 b2 = _mm_add_ps(b1, bdy);
                    const __m128 b3 = _mm_add_ps(b2, bdy);
                    const __m128 cdx = laneOf<2>(dx);
                    const __m128 cOrigin = laneOf<2>(sample);
                    const __m128 cdy = laneOf<2>(dy);
                    const __m128 c0 = _mm_add_ps(_mm_mul_ps(cdx, DAT_146733820), cOrigin);
                    const __m128 c1 = _mm_add_ps(c0, cdy);
                    const __m128 c2 = _mm_add_ps(c1, cdy);
                    const __m128 c3 = _mm_add_ps(c2, cdy);
                    const __m128 ddx = laneOf<3>(dx);
                    const __m128 dOrigin = laneOf<3>(sample);
                    const __m128 ddy = laneOf<3>(dy);
                    const __m128 d0 = _mm_add_ps(_mm_mul_ps(ddx, DAT_146733820), dOrigin);
                    const __m128 d1 = _mm_add_ps(d0, ddy);
                    const __m128 d2 = _mm_add_ps(d1, ddy);
                    const __m128 d3 = _mm_add_ps(d2, ddy);
                    unsigned row0 = coveredRow(a0, b0, c0, d0);
                    unsigned row1 = coveredRow(a1, b1, c1, d1);
                    unsigned row2 = coveredRow(a2, b2, c2, d2);
                    unsigned row3 = coveredRow(a3, b3, c3, d3);
                    mask = (((row3 << 4 | row2) << 4 | row1) << 4) | row0;
                }
                unsigned int old = *output, value = old | (oldMask & oldCoverage);
                *output = static_cast<unsigned short>(value);
                partial |= old ^ value;
            }
            unsigned int old = *previous, value = old | (coverage & mask);
            *previous = static_cast<unsigned short>(value);
            changes |= partial | (value ^ old);
        }
    }
    return changes;
}

__forceinline unsigned EdgeRasterizer::scanMedium(int left, int top, int right, int bottom) const {
    // Q14: Reuse the two step vectors for the corner bounds after the cursor copies them.
    // Broadcast both tile indices before forming the row origin.
    __m128 tileMin = _mm_mul_ps(dx, DAT_1467337f0);
    __m128 tileMax = _mm_mul_ps(dy, DAT_1467337f0);
    const __m128 x = _mm_cvtepi32_ps(_mm_set1_epi32(left));
    const __m128 y = _mm_cvtepi32_ps(_mm_set1_epi32(top));
    const __m128 rowEdges = _mm_add_ps(_mm_add_ps(base, _mm_mul_ps(x, tileMin)), _mm_mul_ps(y, tileMax));
    RasterCursor cursor(left, top, right, bottom, rowEdges, tileMin, tileMax, *destination, *source);
    bounds(tileMin, tileMax, cursor.stepX, cursor.stepY);
    // Q14: Save the output pointer first and initialize the mask before coverage.
    unsigned short *previous = cursor.dst;
    unsigned mask = 0, partial = 0, coverage = 0;
    int nearMask, farMask;
    nearMask = cornerMask(cursor.position(), tileMin);
    farMask = cornerMask(cursor.position(), tileMax);
    while (cursor.count) {
        --cursor.count;
        // Advance the cursor before committing the previous tile.
        unsigned oldCoverage = coverage, oldMask = mask;
        coverage = *cursor.src;
        unsigned short *output = previous;
        previous = cursor.dst;
        __m128 sample = cursor.position();
        bool empty = nearMask != 15, full = farMask == 15;
        cursor.advance();
        nearMask = cornerMask(cursor.position(), tileMin);
        farMask = cornerMask(cursor.position(), tileMax);
        if (empty || !coverage) {
            mask = 0;
        } else if (full) {
            mask = 0xffff;
        } else {
            const __m128 adx = laneOf<0>(dx);
            const __m128 aOrigin = laneOf<0>(sample);
            const __m128 ady = laneOf<0>(dy);
            const __m128 a0 = _mm_add_ps(_mm_mul_ps(adx, DAT_146733820), aOrigin);
            const __m128 a1 = _mm_add_ps(a0, ady);
            const __m128 a2 = _mm_add_ps(a1, ady);
            const __m128 a3 = _mm_add_ps(a2, ady);
            const __m128 bdx = laneOf<1>(dx);
            const __m128 bOrigin = laneOf<1>(sample);
            const __m128 bdy = laneOf<1>(dy);
            const __m128 b0 = _mm_add_ps(_mm_mul_ps(bdx, DAT_146733820), bOrigin);
            const __m128 b1 = _mm_add_ps(b0, bdy);
            const __m128 b2 = _mm_add_ps(b1, bdy);
            const __m128 b3 = _mm_add_ps(b2, bdy);
            const __m128 cdx = laneOf<2>(dx);
            const __m128 cOrigin = laneOf<2>(sample);
            const __m128 cdy = laneOf<2>(dy);
            const __m128 c0 = _mm_add_ps(_mm_mul_ps(cdx, DAT_146733820), cOrigin);
            const __m128 c1 = _mm_add_ps(c0, cdy);
            const __m128 c2 = _mm_add_ps(c1, cdy);
            const __m128 c3 = _mm_add_ps(c2, cdy);
            const __m128 ddx = laneOf<3>(dx);
            const __m128 dOrigin = laneOf<3>(sample);
            const __m128 ddy = laneOf<3>(dy);
            const __m128 d0 = _mm_add_ps(_mm_mul_ps(ddx, DAT_146733820), dOrigin);
            const __m128 d1 = _mm_add_ps(d0, ddy);
            const __m128 d2 = _mm_add_ps(d1, ddy);
            const __m128 d3 = _mm_add_ps(d2, ddy);
            unsigned row0 = coveredRow(a0, b0, c0, d0);
            unsigned row1 = coveredRow(a1, b1, c1, d1);
            unsigned row2 = coveredRow(a2, b2, c2, d2);
            unsigned row3 = coveredRow(a3, b3, c3, d3);
            mask = (((row3 << 4 | row2) << 4 | row1) << 4) | row0;
        }
        unsigned int old = *output, value = old | (oldMask & oldCoverage);
        *output = static_cast<unsigned short>(value);
        partial |= old ^ value;
    }
    unsigned int old = *previous, value = old | (coverage & mask);
    *previous = static_cast<unsigned short>(value);
    return partial | (value ^ old);
}

class RasterOps {
public:
    static bool rasterizePortal(BlockRasterBuffer &, const Vector4i &, const VQuad &, const AxisNormals &,
                                const BlockRasterBuffer &);
};

// src: PDB 1.10.155 0x142923870
bool RasterOps::rasterizePortal(BlockRasterBuffer &destination, const Vector4i &pixels, const VQuad &vertices,
                                const AxisNormals &planes, const BlockRasterBuffer &source) {
    EdgeRasterizer raster;
    raster.destination = &destination;
    raster.source = &source;
    raster.pixels.left = pixels.left;
    raster.pixels.top = pixels.top;
    raster.pixels.right = pixels.right;
    raster.pixels.bottom = pixels.bottom;
    // Q14: Stage the vertex loads in Y, Z, X order and the planes in Y, X, Z order.
    // Interleave the next-vertex shuffles and the masked translations to keep the same live ranges.
    const __m128 translation = vertices.extrusion;
    __m128 y = vertices.y;
    __m128 z = vertices.w;
    __m128 x = vertices.x;
    const __m128 planeY = planes.y;
    const __m128 planeX = planes.x;
    const __m128 planeZ = planes.w;
    const __m128 dot = _mm_add_ps(_mm_add_ps(_mm_mul_ps(planeZ, z), _mm_mul_ps(planeY, y)), _mm_mul_ps(planeX, x));
    __m128 ny = _mm_shuffle_ps(y, y, 0x39);
    __m128 nx = _mm_shuffle_ps(x, x, 0x39);
    __m128 moveX = laneOf<0>(translation);
    __m128 nz = _mm_shuffle_ps(z, z, 0x39);
    const __m128 facing = _mm_cmpgt_ps(dot, _mm_setzero_ps());
    __m128 moveY = laneOf<1>(translation);
    __m128 moveZ = laneOf<3>(translation);
    moveX = _mm_and_ps(moveX, facing);
    moveY = _mm_and_ps(moveY, facing);
    moveZ = _mm_and_ps(moveZ, facing);
    x = _mm_add_ps(x, moveX);
    nx = _mm_add_ps(nx, moveX);
    ny = _mm_add_ps(ny, moveY);
    y = _mm_add_ps(y, moveY);
    z = _mm_add_ps(z, moveZ);
    nz = _mm_add_ps(nz, moveZ);
    // Q14: Write both gradients before scaling them in place, then apply each origin adjustment separately.
    raster.dx = _mm_sub_ps(_mm_mul_ps(y, nz), _mm_mul_ps(z, ny));
    raster.dy = _mm_sub_ps(_mm_mul_ps(z, nx), _mm_mul_ps(x, nz));
    raster.base = _mm_sub_ps(_mm_mul_ps(x, ny), _mm_mul_ps(y, nx));
    raster.dx = _mm_mul_ps(raster.dx, DAT_146733800);
    raster.dy = _mm_mul_ps(raster.dy, DAT_146733800);
    raster.base = _mm_add_ps(raster.base, _mm_mul_ps(raster.dx, DAT_1467337d0));
    raster.base = _mm_add_ps(raster.base, _mm_mul_ps(raster.dy, DAT_1467337d0));
    const __m128 magnitude = _mm_add_ps(_mm_andnot_ps(_mm_castsi128_ps(DAT_142c49190), raster.dx),
                                        _mm_andnot_ps(_mm_castsi128_ps(DAT_142c49190), raster.dy));
    raster.base = _mm_add_ps(raster.base, _mm_mul_ps(_mm_max_ps(magnitude, DAT_146733810), DAT_1467337c0));

    Vector4i tiles = {raster.pixels.left >> 2, raster.pixels.top >> 2, (raster.pixels.right + 3) >> 2,
                      (raster.pixels.bottom + 3) >> 2};
    const int width = tiles.right - tiles.left, height = tiles.bottom - tiles.top;
    const int area = width * height;
    unsigned changedBits;
    if (area > 10 && width != 1 && height != 1) {
        if (area <= 40) {
            changedBits = raster.scanMedium(tiles.left, tiles.top, tiles.right, tiles.bottom);
        } else {
            changedBits = raster.scanLarge(tiles.left, tiles.top, tiles.right, tiles.bottom);
        }
    } else {
        const int left = tiles.left;
        const int top = tiles.top;
        const int right = tiles.right;
        const int bottom = tiles.bottom;
        // Q14: Bind both steps by reference for the spill reload order. Keep the first tile separate
        // and let the compiler share the lane products with the following tiles.
        const __m128 &stepX = _mm_mul_ps(raster.dx, DAT_1467337f0);
        const __m128 &stepY = _mm_mul_ps(raster.dy, DAT_1467337f0);
        const __m128 rowEdges =
            _mm_add_ps(_mm_add_ps(raster.base, _mm_mul_ps(_mm_cvtepi32_ps(_mm_set1_epi32(left)), stepX)),
                       _mm_mul_ps(_mm_cvtepi32_ps(_mm_set1_epi32(top)), stepY));
        RasterCursor cursor(left, top, right, bottom, rowEdges, stepX, stepY, *raster.destination, *raster.source);
        unsigned changed = 0;
        // Sample four pixel rows against all four edges of the first tile.
        unsigned mask;
        {
            const __m128 position = cursor.edges;
            const __m128 slopeX = raster.dx;
            const __m128 slopeY = raster.dy;
            const __m128 aBase = laneOf<0>(position);
            const __m128 aX = laneOf<0>(slopeX);
            const __m128 aY = laneOf<0>(slopeY);
            const __m128 a = _mm_add_ps(_mm_mul_ps(aX, DAT_146733820), aBase);
            const __m128 a1 = _mm_add_ps(a, aY);
            const __m128 a2 = _mm_add_ps(a1, aY);
            const __m128 a3 = _mm_add_ps(a2, aY);
            const __m128 bBase = laneOf<1>(position);
            const __m128 bX = laneOf<1>(slopeX);
            const __m128 bY = laneOf<1>(slopeY);
            const __m128 b = _mm_add_ps(_mm_mul_ps(bX, DAT_146733820), bBase);
            const __m128 b1 = _mm_add_ps(b, bY);
            const __m128 b2 = _mm_add_ps(b1, bY);
            const __m128 b3 = _mm_add_ps(b2, bY);
            const __m128 cBase = laneOf<2>(position);
            const __m128 cX = laneOf<2>(slopeX);
            const __m128 cY = laneOf<2>(slopeY);
            const __m128 c = _mm_add_ps(_mm_mul_ps(cX, DAT_146733820), cBase);
            const __m128 c1 = _mm_add_ps(c, cY);
            const __m128 c2 = _mm_add_ps(c1, cY);
            const __m128 c3 = _mm_add_ps(c2, cY);
            const __m128 dBase = laneOf<3>(position);
            const __m128 dX = laneOf<3>(slopeX);
            const __m128 dY = laneOf<3>(slopeY);
            const __m128 d = _mm_add_ps(_mm_mul_ps(dX, DAT_146733820), dBase);
            const __m128 d1 = _mm_add_ps(d, dY);
            const __m128 d2 = _mm_add_ps(d1, dY);
            const __m128 d3 = _mm_add_ps(d2, dY);
            const unsigned row0 = coveredRow(a, b, c, d);
            const unsigned row1 = coveredRow(a1, b1, c1, d1);
            const unsigned row2 = coveredRow(a2, b2, c2, d2);
            const unsigned row3 = coveredRow(a3, b3, c3, d3);
            mask = ((((((row3 << 4) | row2) << 4) | row1) << 4) | row0);
        }
        if (--cursor.count) {
            do {
                --cursor.count;
                const unsigned incoming = *cursor.src;
                const unsigned coverage = mask;
                unsigned short *prior = cursor.dst;
                // Prepare the next tile before merging the saved source and coverage.
                cursor.advance();
                const __m128 aBase = laneOf<0>(cursor.edges);
                const __m128 aX = laneOf<0>(raster.dx);
                const __m128 aY = laneOf<0>(raster.dy);
                const __m128 a = _mm_add_ps(_mm_mul_ps(aX, DAT_146733820), aBase);
                const __m128 a1 = _mm_add_ps(a, aY);
                const __m128 a2 = _mm_add_ps(a1, aY);
                const __m128 a3 = _mm_add_ps(a2, aY);
                const __m128 bBase = laneOf<1>(cursor.edges);
                const __m128 bX = laneOf<1>(raster.dx);
                const __m128 bY = laneOf<1>(raster.dy);
                const __m128 b = _mm_add_ps(_mm_mul_ps(bX, DAT_146733820), bBase);
                const __m128 b1 = _mm_add_ps(b, bY);
                const __m128 b2 = _mm_add_ps(b1, bY);
                const __m128 b3 = _mm_add_ps(b2, bY);
                const __m128 cBase = laneOf<2>(cursor.edges);
                const __m128 cX = laneOf<2>(raster.dx);
                const __m128 cY = laneOf<2>(raster.dy);
                const __m128 c = _mm_add_ps(_mm_mul_ps(cX, DAT_146733820), cBase);
                const __m128 c1 = _mm_add_ps(c, cY);
                const __m128 c2 = _mm_add_ps(c1, cY);
                const __m128 c3 = _mm_add_ps(c2, cY);
                const __m128 dBase = laneOf<3>(cursor.edges);
                const __m128 dX = laneOf<3>(raster.dx);
                const __m128 dY = laneOf<3>(raster.dy);
                const __m128 d = _mm_add_ps(_mm_mul_ps(dX, DAT_146733820), dBase);
                const __m128 d1 = _mm_add_ps(d, dY);
                const __m128 d2 = _mm_add_ps(d1, dY);
                const __m128 d3 = _mm_add_ps(d2, dY);
                const unsigned row0 = coveredRow(a, b, c, d);
                const unsigned row1 = coveredRow(a1, b1, c1, d1);
                const unsigned row2 = coveredRow(a2, b2, c2, d2);
                const unsigned row3 = coveredRow(a3, b3, c3, d3);
                mask = ((((((row3 << 4) | row2) << 4) | row1) << 4) | row0);
                const unsigned previous = *prior;
                const unsigned covered = coverage & incoming;
                const unsigned combined = covered | previous;
                *prior = static_cast<unsigned short>(combined);
                changed |= combined ^ previous;
            } while (cursor.count);
        }
        const unsigned incoming = *cursor.src;
        unsigned short *prior = cursor.dst;
        const unsigned coverage = mask;
        const unsigned previous = *prior;
        const unsigned covered = coverage & incoming;
        const unsigned combined = covered | previous;
        *prior = static_cast<unsigned short>(combined);
        changed |= combined ^ previous;
        changedBits = changed;
    }
    return changedBits != 0;
}
}
}   // namespace f4m_142923870

// @f4 0x142924980
// ?rasterizeQuad@RasterOps@Umbra@@SA_NAEAVBlockRasterBuffer@2@AEBVVector4i@2@AEBV32@@Z
namespace f4m_142924990 {
// src: Reasoned names from the packed grid bounds and row addressing.
struct PackedGrid
{
    uint8_t left;
    uint8_t top;
    uint8_t right;
    uint16_t* words;
};

struct GridRect
{
    int left;
    int top;
    int right;
    int bottom;
};

extern "C" const uint32_t DAT_1430a1b30[4];
extern "C" const uint32_t DAT_1430a1b40[4];
extern "C" const uint32_t DAT_1430a1b50[4];
extern "C" const uint32_t DAT_1430a1b60[4];

// src: Reasoned from the masked union of the two grids.
bool Umbra_RasterOps_rasterizeQuad(PackedGrid* destination, const GridRect& rect, const PackedGrid* source)
{
    const int left = rect.left >> 2;
    const int top = rect.top >> 2;
    const int right = (rect.right + 3) >> 2;
    const int bottom = (rect.bottom + 3) >> 2;
    const uint32_t leftMask = DAT_1430a1b30[rect.left & 3];
    const uint32_t rightMask = DAT_1430a1b40[rect.right & 3];
    const uint32_t bottomMask = DAT_1430a1b60[rect.bottom & 3];
    const uint32_t topMask = DAT_1430a1b50[rect.top & 3];

    uint32_t changed = 0;
    for (int row = top; row < bottom; ++row)
    {
        const uint16_t* sourceWord =
            source->words + (left + 2 * ((row - source->top) * (source->right - source->left) - source->left));
        uint16_t* destinationWord =
            destination->words +
            (left + 2 * ((row - destination->top) * (destination->right - destination->left) - destination->left));

        uint32_t rowMask = 0xffff;
        if (row == top)
            rowMask = static_cast<uint16_t>(topMask);
        if (row == bottom - 1)
            rowMask &= bottomMask;

        uint32_t columnMask = rowMask & leftMask;
        int remaining = right - left;
        while (remaining-- != 0)
        {
            const uint32_t oldBits = *destinationWord;
            const uint32_t sourceBits = *sourceWord++;
            const uint32_t endMask = rightMask | (-remaining >> 31);
            const uint32_t newBits = oldBits | (sourceBits & endMask & columnMask);
            changed |= newBits ^ oldBits;
            *destinationWord++ = static_cast<uint16_t>(newBits);
            columnMask = rowMask;
        }
    }
    return changed != 0;
}
}   // namespace f4m_142924990

// @f4 0x142924f40
// ?testPixel@BlockRasterBuffer@Umbra@@QEBA_NHH@Z
namespace f4m_142924f50 {
namespace Umbra
{
class BlockRasterBuffer
{
 public:
    int getWidth() const
    {
        return m_x1 - m_x0;
    }

    bool testPixel(int x, int y) const;

    unsigned int* getBlockPtr(int bx, int by) const
    {
        return &m_data[getWidth() * (by - m_y0) - m_x0 + bx];
    }

    unsigned char m_x0;
    unsigned char m_y0;
    unsigned char m_x1;
    unsigned char m_y1;
    unsigned int* m_data;
};

// src: PDB 1.10.155 0x142924f50 (Umbra::BlockRasterBuffer::testPixel)
bool BlockRasterBuffer::testPixel(int x, int y) const
{
    int bit = (x & 3) + ((y & 3) << 2);
    const unsigned short* block = (const unsigned short*)getBlockPtr(0, y >> 2);
    return (block[x >> 2] & (1 << bit)) != 0;
}
}
}   // namespace f4m_142924f50

// @f4 0x142924fa0
// ?testRectAny@RasterOps@Umbra@@SA_NAEBVBlockRasterBuffer@2@AEBVVector4i@2@@Z
namespace f4m_142924fb0 {
struct GridCellMap
{
    uint8_t minX;
    uint8_t minY;
    uint8_t maxX;
    uint8_t maxY;
    uint32_t reserved;
    uint32_t* cells;
};

struct CellRegion
{
    int32_t minX;
    int32_t minY;
    int32_t maxX;
    int32_t maxY;
};

extern const uint32_t DAT_140000000[];

static inline int32_t GetWidth(const GridCellMap* grid) { return grid->maxX - grid->minX; }

bool Umbra_RasterOps_testRectAny(GridCellMap* grid, const CellRegion* region)
{
    const uint32_t* tables = DAT_140000000;
    int32_t minX = region->minX;
    int32_t maxX = region->maxX;
    int32_t minY = region->minY;
    int32_t maxY = region->maxY;
    int32_t wordMin = minX >> 3;
    int32_t rowMin = minY >> 2;
    int32_t wordMax = (maxX + 7) >> 3;
    int32_t rowMax = (maxY + 3) >> 2;
    uint32_t leftMask = tables[0x30a1a90 / 4 + (minX & 7)];
    uint32_t rightMask = tables[0x30a1ab0 / 4 + (maxX & 7)];
    uint32_t bottomMask = tables[0x30a1ae0 / 4 + (maxY & 3)];

    int32_t width = GetWidth(grid);
    int32_t rowOffset = rowMin - grid->minY;
    uint32_t* ptr = grid->cells + (rowOffset * width + wordMin - grid->minX);
    wordMax -= wordMin;
    rowMax -= rowMin;
    uint32_t topMask = tables[0x30a1ad0 / 4 + (minY & 3)];
    int32_t stride = width - wordMax;

    uint32_t result = 0;
    --rowMax;
    if (rowMax != 0)
    {
        do
        {
            if (result != 0)
                break;
            int32_t count = wordMax - 1;
            uint32_t mask = topMask & leftMask;
            if (count != 0)
            {
                do
                {
                    uint32_t value = *ptr++;
                    result |= value & mask;
                    mask = topMask;
                } while (--count != 0);
            }
            uint32_t value = *ptr;
            result |= value & mask & rightMask;
            topMask = 0xffffffff;
            ptr += stride;
            ++ptr;
        } while (--rowMax != 0);
    }

    topMask &= bottomMask;
    int32_t count = wordMax - 1;
    uint32_t mask = topMask & leftMask;
    if (count != 0)
    {
        do
        {
            uint32_t value = *ptr++;
            result |= value & mask;
            mask = topMask;
        } while (--count != 0);
    }
    uint32_t value = *ptr;
    result |= value & mask & rightMask;
    return result != 0;
}
}   // namespace f4m_142924fb0

// @f4 0x142925100
// ?testRectAny@RasterOps@Umbra@@SA_NAEBVBlockRasterBuffer@2@AEBVVector4i@2@PEAVDepthBuffer@2@M@Z
namespace f4m_142925110 {
struct CoverageBuffer {
    unsigned char firstX, firstY, endX, endY;
    const unsigned short* masks;
};

struct PixelRectangle {
    int left, top, right, bottom;
};

struct DepthTileCursor;

struct DepthBuffer {
    const void* owner;
    const unsigned char* samples;
    DepthTileCursor begin(const PixelRectangle& tiles) const;
};

extern const unsigned DAT_1430a1af0[4], DAT_1430a1b00[4];
extern const unsigned DAT_1430a1b10[4], DAT_1430a1b20[4];

struct DepthTileCursor {
    const unsigned char* row;
    const unsigned char* end;
    const unsigned char* block;
    int xOffset;
    int last;
    int blocksLeft;
    void advance() {
        if (blocksLeft == 0) {
            const unsigned char *next = row + 1024;
            if (next < end) {
                block = next + xOffset;
                blocksLeft = last;
            }
            row = next;
        } else {
            block += 64;
            --blocksLeft;
        }
    }
};

inline DepthTileCursor DepthBuffer::begin(const PixelRectangle& tiles) const {
    DepthTileCursor cursor;
    const unsigned char* firstRow = samples + tiles.top * 1024;
    cursor.row = firstRow;
    cursor.end = firstRow + (tiles.bottom - tiles.top) * 1024;
    cursor.last = (tiles.right - tiles.left) - 1;
    cursor.xOffset = tiles.left * 64;
    cursor.block = firstRow + cursor.xOffset;
    cursor.blocksLeft = cursor.last;
    return cursor;
}

bool Umbra_RasterOps_testRectAny_2(const CoverageBuffer& coverage, const PixelRectangle& rect,
                   const DepthBuffer& depth, float threshold) {
    const int left = rect.left;
    const int right = rect.right;
    const int top = rect.top;
    const int bottom = rect.bottom;
    const __m128 test = _mm_set1_ps(threshold);
    PixelRectangle tiles;
    tiles.left = left >> 2;
    tiles.top = top >> 2;
    tiles.bottom = (bottom + 3) >> 2;
    tiles.right = (right + 3) >> 2;
    const unsigned leftMask = DAT_1430a1af0[left & 3];
    const unsigned rightMask = DAT_1430a1b00[right & 3];
    const unsigned topMask = DAT_1430a1b10[top & 3];
    const unsigned bottomMask = DAT_1430a1b20[bottom & 3];
    DepthTileCursor cursor = depth.begin(tiles);
    for (int y = tiles.top; y < tiles.bottom; ++y) {
        unsigned visible = 0;
        const int maskStride = coverage.endX - coverage.firstX;
        const unsigned short* masks = coverage.masks + (tiles.left +
            2 * ((y - coverage.firstY) * maskStride - coverage.firstX));
        unsigned rowMask = 0xffff;
        if (y == tiles.top)
            rowMask &= topMask;
        if (y == tiles.bottom - 1)
            rowMask &= bottomMask;
        unsigned tileMask = rowMask & leftMask;
        int remaining = (tiles.right - tiles.left);
        while (remaining) {
            --remaining;
            const unsigned pixels = *masks++ & tileMask & (((-remaining) >> 31) | rightMask);
            const __m128* rows = reinterpret_cast<const __m128*>(cursor.block);
            int passing = _mm_movemask_ps(_mm_cmple_ps(test, rows[3]));
            passing = (passing << 4) | _mm_movemask_ps(_mm_cmple_ps(test, rows[2]));
            passing = (passing << 4) | _mm_movemask_ps(_mm_cmple_ps(test, rows[1]));
            passing = (passing << 4) | _mm_movemask_ps(_mm_cmple_ps(test, rows[0]));
            visible |= passing & pixels;
            tileMask = rowMask;
            cursor.advance();
        }
        if (visible)
            return true;
    }
    return false;
}
}   // namespace f4m_142925110

// @f4 0x142925330
// ?testRectAnyReference@RasterOps@Umbra@@SA_NAEBVBlockRasterBuffer@2@AEBVVector4i@2@PEAVDepthBuffer@2@M@Z
namespace f4m_142925340 {
// src: PC_PDB_2019 0x142924f50 (class name)
struct BlockRasterBuffer
{
    uint8_t left;
    uint8_t top;
    uint8_t right;
    uint8_t bottom;
    const uint16_t* blocks;
};

// src: reasoned name from the four clipping coordinates
struct RasterBounds
{
    RasterBounds(int leftEdge, int topEdge, int rightEdge, int bottomEdge)
        : left(leftEdge), top(topEdge), right(rightEdge), bottom(bottomEdge)
    {
    }

    int left;
    int top;
    int right;
    int bottom;
};

// src: reasoned name from the per-pixel depth lookup
struct DepthBuffer
{
    uint64_t storage;
    const float* pixels;
};

// src: reasoned name for a clipped coverage and depth test
bool Umbra_RasterOps_testRectAnyReference(const BlockRasterBuffer& mask, const RasterBounds& bounds, const DepthBuffer* depth, float minDepth)
{
    const int blockLeft = mask.left;
    const int blockTop = mask.top;
    const int blockRight = mask.right;
    const int blockBottom = mask.bottom;
    const RasterBounds& pixelBounds = RasterBounds(
        blockLeft * 8,
        blockTop * 4,
        blockRight * 8,
        blockBottom * 4);
    const int* const boundBottom = &bounds.bottom;
    const int* const boundRight = &bounds.right;

    // Q14: Select edge addresses before copying the clipped coordinates.
    const int left = std::max(pixelBounds.left, bounds.left);
    const int top = std::max(pixelBounds.top, bounds.top);
    const int right = *(pixelBounds.right > *boundRight ? boundRight : &pixelBounds.right);
    const int bottom = *(pixelBounds.bottom > *boundBottom ? boundBottom : &pixelBounds.bottom);

    if (left >= right || top >= bottom)
        return false;

    for (int y = top; y < bottom; ++y)
    {
        const int64_t blockY = static_cast<int64_t>(y) >> 2;
        const int rowBit = (y & 3) << 2;
        const int64_t width = static_cast<int64_t>(mask.right) - mask.left;
        const int64_t row = (blockY - mask.top) * width;
        for (int x = left; x < right; ++x)
        {
            const int64_t blockX = static_cast<int64_t>(x) >> 2;
            const int bit = (x & 3) + rowBit;
            if (mask.blocks[blockX + (row - mask.left) * 2] & (1 << bit))
            {
                if (!depth || depth->pixels[(x & 3) + ((y & 3) + (blockX + blockY * 16) * 4) * 4] >= minDepth)
                    return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_142925340
