#include "f4_common.h"
#include <float.h>
#include <string.h>
#include <new>


// 1.10.163: 0x1428ea2a0
namespace f4m_1428ea2a0 {
// Target: FUN_1428ea2a0 (174 bytes)
struct Entry1428 { unsigned v; unsigned pad; };
struct Aux1428 { unsigned tag : 2; unsigned count : 30; unsigned pad; };

class Tree1428ed5a0 {
public:
    char pad0[0x10];
    Entry1428* nodes;
    char pad18[0x10];
    Aux1428* aux;
    int CountFrom(int) const;
};

struct Node1428 { char pad[0x10]; int index; };

struct Iter1428 {
    Tree1428ed5a0* tree;
    Node1428* node;
    int pos;
};

void FUN_1428ea2a0(Iter1428* it)
{
    Node1428* n = it->node;
    if (!n) return;
    int idx = n->index;
    if (it->pos != idx + 1) return;
    Tree1428ed5a0* t = it->tree;
    int c = t->CountFrom(it->pos);
    Entry1428* e = &t->nodes[idx];
    unsigned v = e->v;
    if ((v & 3) == 1) {
        e->v = v & 0xf;
        it->tree->nodes[it->node->index].v |= c << 4;
        return;
    }
    if ((v & 3) == 0) {
        t->aux[(int)(v >> 2)].count = c;
    }
}
}   // namespace f4m_1428ea2a0

// 1.10.163: 0x1428ea360
namespace f4m_1428ea360 {
// Static helper at 0x1428ea3d0 (ProjectPointToGrid): keeping its internal-linkage definition
// in the same translation unit preserves intra-unit register analysis across the call.
static __int64* FUN_1428ea3d0(__int64* apOut, const float* apFaceRect, const float* apBounds, int aiAxisU, int aiAxisV);

// src: reasoned name (selects the two tangent axes of a box face and quantizes the 2D face rectangle onto the 16-bit grid)
__int64* ProjectFaceRectToGrid(__int64* apOut, const float* apFaceRect, const float* apBounds, int aiFace)
{
    int axis = (aiFace >> 1) & 3;
    FUN_1428ea3d0(apOut, apFaceRect, apBounds, (axis + 1) % 3, (axis + 2) % 3);
    return apOut;
}

static __int64* FUN_1428ea3d0(__int64* apOut, const float* apFaceRect, const float* apBounds, int aiAxisU, int aiAxisV)
{
    float extents[3];
    extents[0] = apBounds[3] - apBounds[0];
    extents[1] = apBounds[4] - apBounds[1];
    extents[2] = apBounds[5] - apBounds[2];

    int gridRect[4];
    gridRect[0] = static_cast<int>(((apFaceRect[0] - apBounds[aiAxisU]) / extents[aiAxisU]) * 65535.0f);
    gridRect[1] = static_cast<int>(((apFaceRect[1] - apBounds[aiAxisV]) / extents[aiAxisV]) * 65535.0f);
    gridRect[2] = static_cast<int>(((apFaceRect[2] - apBounds[aiAxisU]) / extents[aiAxisU]) * 65535.0f);
    gridRect[3] = static_cast<int>(((apFaceRect[3] - apBounds[aiAxisV]) / extents[aiAxisV]) * 65535.0f);
    apOut[0] = reinterpret_cast<const __int64*>(gridRect)[0];
    apOut[1] = reinterpret_cast<const __int64*>(gridRect)[1];
    return apOut;
}
}   // namespace f4m_1428ea360

// 1.10.163: 0x1428ea3d0
namespace f4m_1428ea3d0 {
extern const float DAT_142c4c1a0;

// Maps a point's coordinates into 16-bit integers over the selected bounds range.
// src: reasoned
__int64* ProjectPointToGrid(__int64* result, const float* point, const float* bounds, int axisX, int axisY)
{
    float span[3];
    span[0] = bounds[3] - bounds[0];
    span[1] = bounds[4] - bounds[1];
    span[2] = bounds[5] - bounds[2];

    float originX = bounds[axisX];
    float spanX = span[axisX];
    float firstCoord = point[0];

    __int64 high;
    reinterpret_cast<int*>(&high)[0] = (int)((point[2] - originX) / spanX * DAT_142c4c1a0);

    float originY = bounds[axisY];
    float spanY = span[axisY];
    reinterpret_cast<int*>(&high)[1] = (int)((point[3] - originY) / spanY * DAT_142c4c1a0);

    __int64 low;
    reinterpret_cast<int*>(&low)[0] = (int)((firstCoord - originX) / spanX * DAT_142c4c1a0);
    reinterpret_cast<int*>(&low)[1] = (int)((point[1] - originY) / spanY * DAT_142c4c1a0);

    result[0] = low;
    result[1] = high;
    return result;
}
}   // namespace f4m_1428ea3d0
