#include "f4_common.h"
#include "BSSpinLock.h"
#include <type_traits>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <new>
#include <string.h>
#include <intrin.h>
#include <stdlib.h>

// @f4 0x1428e1d90
// ??$pushChildren@$00@?$KDTraverseStack@UNoUserData@Umbra@@@Umbra@@QEAAXW4KDTraverseEntry@1@M_NUNoUserData@1@2@Z
namespace f4m_1428e1da0 {
struct RankTable {
    const unsigned* counts;
    unsigned layout;
};
extern int Umbra_KDRankLUT_lookup(const RankTable& table, int index);

struct TreePoint {
    float coord[3];
};

struct NodeBounds {
    TreePoint lower;
    int node;
    TreePoint upper;
    unsigned char depth, axis, faceMask, flags;
};
struct TraversalEntry {
    NodeBounds bounds;
    int branch;
    unsigned char payload;
};
struct TreeTraversal {
    unsigned rankLayout;
    const unsigned* nodes;
    const unsigned* counts;
    const void* treeData;
    unsigned splitOffset, splitStride;
    int splitCount, nodeCount;
    int top;
    TraversalEntry stack[40];

    unsigned word(int index) const {
        return nodes[static_cast<__int64>(index * 2) >> 5];
    }
    unsigned char axis(int index) const {
        return static_cast<unsigned char>((word(index) >> ((index & 15) * 2)) & 3);
    }
};

static int leafCount(unsigned pairs) {
    // Leaves have both bits set. Count one low bit for each such pair.
    pairs &= (pairs >> 1) & 0x55555555;
    pairs = (pairs & 0x33333333) + ((pairs >> 2) & 0x33333333);
    pairs = (pairs + (pairs >> 4)) & 0x0f0f0f0f;
    pairs += pairs >> 8;
    return (pairs + (pairs >> 16)) & 255;
}

void Umbra_KDTraverseStack_pushChildren(TreeTraversal& tree, int branches, float split,
                   unsigned char reverse, unsigned char, unsigned char) {
    const int both = branches == 3;
    if (both)
        memcpy(&tree.stack[tree.top + 1].bounds, &tree.stack[tree.top].bounds, 
               sizeof(NodeBounds));
    const int order = both & (reverse != 0);
    RankTable ranks = {tree.counts, tree.rankLayout};
    const NodeBounds& current = tree.stack[tree.top].bounds;
    int index = current.node + 1;
    int within = index & 15;
    unsigned pairs = tree.word(index) & ((1u << (within * 2)) - 1);
    int child = 2 * (Umbra_KDRankLUT_lookup(ranks, index) + (within - leafCount(pairs)));
    const int axis = current.axis;

    if (branches & 2) {
        TraversalEntry& entry = tree.stack[tree.top + (both & (order ^ 1))];
        entry.bounds.node = child;
        entry.bounds.axis = tree.axis(child);
        entry.branch = 2;
        entry.bounds.lower.coord[axis] = split;
        ++entry.bounds.depth;
        entry.bounds.faceMask &= ~(1 << (axis * 2));
    }
    if (branches & 1) {
        TraversalEntry& entry = tree.stack[tree.top + order];
        entry.bounds.node = child - 1;
        entry.bounds.axis = tree.axis(child - 1);
        entry.branch = 1;
        entry.bounds.upper.coord[axis] = split;
        ++entry.bounds.depth;
        entry.bounds.faceMask &= ~(2 << (axis * 2));
    }
    tree.top += both;
}
}   // namespace f4m_1428e1da0

// @f4 0x1428e20a0
// ?buildLut@KDTree@Umbra@@CAXPEAIPEBIH@Z
namespace f4m_1428e20b0 {
struct Options {
  void *object;
  uint32_t value;
};

void Umbra_KDRankLUT_construct(Options *options);

void Umbra_KDTree_buildLut(void *object, void *source, uint32_t value) {
  Options options;
  options.object = object;
  options.value = value;
  Umbra_KDRankLUT_construct(&options);
}
}   // namespace f4m_1428e20b0

// @f4 0x1428e2440
// ?findNode@NodeLocator@Umbra@@QEAA_NAEBVKDTree@2@AEBVAABB@2@AEBVVector3@2@AEAVNode@32@@Z
namespace f4m_1428e2450 {
struct KDTree
{
    struct Node;
};

struct AABB;
struct TreeTraversal;

struct Vector3
{
    float x;
    float y;
    float z;
};

extern "C" void Umbra_KDTraverseStack_init(TreeTraversal*, const KDTree&, const AABB&);
extern "C" bool Umbra_KDTraversal_next(__int64, __int64, __int64);

struct NodeLocator
{
    Vector3 position;
    float pad0;
    float traversal;
    uint8_t pad1[0x688 - 0x14];
    uint8_t finding;

    bool Umbra_NodeLocator_findNode(const KDTree& tree, const AABB& bounds,
                      const Vector3& point, KDTree::Node& node);
};

static __forceinline void setup(float* traversal, const KDTree& tree,
                                const AABB& bounds, __m128 x, __m128 y, __m128 z)
{
    _mm_store_ss(traversal - 4, x);
    _mm_store_ss(traversal - 3, y);
    _mm_store_ss(traversal - 2, z);
    Umbra_KDTraverseStack_init(reinterpret_cast<TreeTraversal*>(traversal), tree, bounds);
}

bool NodeLocator::Umbra_NodeLocator_findNode(const KDTree& tree, const AABB& bounds,
                              const Vector3& point, KDTree::Node& node)
{
    __m128 x = _mm_load_ss(&point.x);
    __m128 y = _mm_load_ss(&point.y);
    __m128 z = _mm_load_ss(&point.z);
    setup(&traversal, tree, bounds, x, y, z);

    __int64 foundNode = reinterpret_cast<__int64>(&node);
    __int64 locator = reinterpret_cast<__int64>(this);
    finding = 1;
    __int64 slotAddress;
    {
        __int64 traversalSlot;
        slotAddress = reinterpret_cast<__int64>(&traversalSlot);
    }
    return Umbra_KDTraversal_next(locator, foundNode, slotAddress);
}
}   // namespace f4m_1428e2450

// @f4 0x1428e2560
// ?getDebugLines@Node@KDTree@Umbra@@QEBAXPEAVVector3@3@@Z
namespace f4m_1428e2570 {
namespace box_geometry {
struct Point {
    float x;
    float y;
    float z;

    Point(float x, float y, float z) : x(x), y(y), z(z) {}
};

struct Extent {
    float x;
    float y;
    float z;
    float w;
};

struct Bounds {
    Extent low;
    Extent high;
};
}

// src: emits both endpoints of all twelve bounds edges, grouped by axis.
void WriteBoxEdgeVertices(const box_geometry::Bounds* bounds, box_geometry::Point* vertices) {
    using box_geometry::Point;
    const box_geometry::Extent& lo = bounds->low;
    const box_geometry::Extent& hi = bounds->high;

    // Edges parallel to X.
    vertices[0] = Point(lo.x, lo.y, lo.z);
    vertices[1] = Point(hi.x, lo.y, lo.z);
    vertices[2] = Point(lo.x, hi.y, lo.z);
    vertices[3] = Point(hi.x, hi.y, lo.z);
    vertices[4] = Point(lo.x, lo.y, hi.z);
    vertices[5] = Point(hi.x, lo.y, hi.z);
    vertices[6] = Point(lo.x, hi.y, hi.z);
    vertices[7] = Point(hi.x, hi.y, hi.z);

    // Edges parallel to Y.
    vertices[8] = Point(lo.x, lo.y, lo.z);
    vertices[9] = Point(lo.x, hi.y, lo.z);
    vertices[10] = Point(lo.x, lo.y, hi.z);
    vertices[11] = Point(lo.x, hi.y, hi.z);
    vertices[12] = Point(hi.x, lo.y, lo.z);
    vertices[13] = Point(hi.x, hi.y, lo.z);
    vertices[14] = Point(hi.x, lo.y, hi.z);
    vertices[15] = Point(hi.x, hi.y, hi.z);

    // Edges parallel to Z.
    vertices[16] = Point(lo.x, lo.y, lo.z);
    vertices[17] = Point(lo.x, lo.y, hi.z);
    vertices[18] = Point(lo.x, hi.y, lo.z);
    vertices[19] = Point(lo.x, hi.y, hi.z);
    vertices[20] = Point(hi.x, lo.y, lo.z);
    vertices[21] = Point(hi.x, lo.y, hi.z);
    vertices[22] = Point(hi.x, hi.y, lo.z);
    vertices[23] = Point(hi.x, hi.y, hi.z);
}
}   // namespace f4m_1428e2570

// @f4 0x1428e2910
// ?getLeftChildIdx@KDTree@Umbra@@QEBAHH@Z
namespace f4m_1428e2920 {
struct Local_1428e2920 {
    uint64_t unk00;
    uint32_t count;
};

struct Source_1428e2920 {
    uint32_t count;
    uint32_t unk04;
    uint32_t* words;
    uint64_t unk10;
};

uint32_t Umbra_KDRankLUT_lookup(Local_1428e2920* local, uint32_t index);

uint32_t Umbra_KDTree_getLeftChildIdx(Source_1428e2920* source, uint32_t index)
{
    uint64_t unk10 = source->unk10;
    uint32_t i = index + 1;
    uint32_t* words = source->words;
    Local_1428e2920 local;
    local.unk00 = unk10;
    uint32_t count = source->count;
    local.count = count;

    uint32_t doubled = i * 2;
    uint32_t low = i & 0xf;
    uint32_t mask = (1u << (low * 2)) - 1;
    int64_t wordIndex = (int64_t)(int)doubled >> 5;
    uint32_t bits = words[wordIndex] & mask;

    uint32_t packed = bits;
    packed &= (packed >> 1) & 0x55555555u;
    packed = (packed & 0x33333333u) + ((packed >> 2) & 0x33333333u);
    packed = (packed + (packed >> 4)) & 0x0f0f0f0fu;
    packed = packed + (packed >> 8);

    uint32_t base = Umbra_KDRankLUT_lookup(&local, i);
    uint32_t sum = packed + (packed >> 16);
    uint32_t used = sum & 0xff;
    uint32_t result = base + (low - used);
    return result * 2 - 1;
}
}   // namespace f4m_1428e2920

// @f4 0x1428e2f80
// ?getRightChildIdx@KDTree@Umbra@@QEBAHH@Z
namespace f4m_1428e2f90 {
// The rank bit-vector context.  src: reasoned name
struct RankContext
{
    void* m_pBits;       // 0x00
    uint32_t m_uiCount;  // 0x08
};

// The 2-bit tag table.  src: reasoned name
struct TagTable
{
    uint32_t m_uiCount;   // 0x00
    uint32_t m_uiPad04;   // 0x04
    uint32_t* m_pTags;    // 0x08
    void* m_pBits;        // 0x10
};

// Counts the full 2-bit tags before the given position.  src: reasoned name
extern "C" int32_t Umbra_KDRankLUT_lookup(RankContext* pContext, int32_t iIndex);

// Counts the full 2-bit tags in a word.  src: reasoned name
inline uint32_t CountFullTags(uint32_t uiValue)
{
    uiValue &= (uiValue >> 1) & 0x55555555u;
    uiValue = (uiValue & 0x33333333u) + ((uiValue >> 2) & 0x33333333u);
    uiValue = (uiValue + (uiValue >> 4)) & 0x0F0F0F0Fu;
    uiValue = uiValue + (uiValue >> 8);
    uiValue = uiValue + (uiValue >> 16);
    return uiValue;
}

// Maps a table index to its compacted slot.  src: reasoned name
int32_t Umbra_KDTree_getRightChildIdx(TagTable* self, int32_t iIndex)
{
    RankContext kContext;
    kContext.m_pBits = self->m_pBits;
    kContext.m_uiCount = self->m_uiCount;

    int32_t i = iIndex + 1;
    uint32_t uiMask = 1u << ((i & 0xf) * 2);
    uint32_t uiTags = self->m_pTags[(i * 2) >> 5] & (uiMask - 1);
    uint32_t uiFull = CountFullTags(uiTags);

    int32_t iRank = Umbra_KDRankLUT_lookup(&kContext, i);
    return (iRank + ((i & 0xf) - (int32_t)(uiFull & 0xFF))) * 2;
}
}   // namespace f4m_1428e2f90

// @f4 0x1428e3130
// ?init@?$KDTraversal@V?$PointTraverse@$00@Umbra@@@Umbra@@QEAAXAEBVKDTree@2@AEBVAABB@2@AEBV?$PointTraverse@$00@2@@Z
namespace f4m_1428e3140 {
struct Arg3;
struct Object;

struct Arg3
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

struct Member10_Object
{
	char data[0x678];
};

struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	char pad0c[0x4];
	Member10_Object k10;
	unsigned char u688;
};

unsigned __int64 Umbra_KDTraverseStack_init(void*);

void Umbra_KDTraversal_init(Object* apThis, void*, void*, Arg3* apArg3)
{
	apThis->u0 = apArg3->u0;
	apThis->u4 = apArg3->u4;
	apThis->u8 = apArg3->u8;
	unsigned int v0 = apArg3->u8;
	unsigned __int64 r0 = Umbra_KDTraverseStack_init(&apThis->k10);
	unsigned __int64 v1 = r0;
	apThis->u688 = 1;
}
}   // namespace f4m_1428e3140

// @f4 0x1428e3170
// ?init@?$KDTraverseStack@UNoUserData@Umbra@@@Umbra@@QEAAXAEBVKDTree@2@AEBVAABB@2@@Z
namespace f4m_1428e3180 {
// src: reasoned names from the tree data, bounds, and initialization state
struct TreeData
{
    int count;
    const uint8_t* nodes;
    const void* splits;
    const void* leaves;
    const void* lookup;
    const void* auxiliary;
};

struct TreeBounds
{
    float minX;
    float minY;
    float minZ;
    float maxX;
    float maxY;
    float maxZ;
};

union BoundMetadata
{
    float component;
    uint32_t bits;
    struct
    {
        uint8_t level;
        uint8_t axis;
        uint8_t mask;
        uint8_t depth;
    } fields;
};

struct TraversalBound
{
    float x;
    float y;
    float z;
    BoundMetadata metadata;

    void CopyFrom(const TraversalBound& bound)
    {
        x = bound.x;
        y = bound.y;
        z = bound.z;

    }
};

struct TraversalBounds
{
    TraversalBound minimum;
    TraversalBound maximum;
};

struct TreeTraversal
{
    TreeData tree;
    int index;
    TraversalBound minimum;
    TraversalBound maximum;
};

// src: reasoned name for initialization of a tree traversal
void InitializeTreeTraversal(TreeTraversal* traversal, const TreeData& tree, const TreeBounds& bounds)
{
    traversal->index = -1;
    traversal->tree = tree;

    if (tree.count != 0)
    {
        TraversalBounds root;
        const uint8_t axis = *tree.nodes & 3;
        root.minimum.metadata.bits = 0;
        root.maximum.metadata.fields.level = 0;
        root.maximum.metadata.fields.mask = 0x3f;
        root.maximum.metadata.fields.depth = 0;
        root.maximum.metadata.fields.axis = axis;
        root.minimum.x = bounds.minX;
        root.minimum.y = bounds.minY;
        root.minimum.z = bounds.minZ;
        root.maximum.x = bounds.maxX;
        root.maximum.y = bounds.maxY;
        root.maximum.z = bounds.maxZ;
        traversal->minimum.CopyFrom(root.minimum);
        traversal->minimum.metadata.component = root.minimum.metadata.component;
        traversal->maximum.CopyFrom(root.maximum);
        traversal->maximum.metadata.component = root.maximum.metadata.component;
        traversal->index = 0;
    }
}
}   // namespace f4m_1428e3180

// @f4 0x1428e32c0
// ?lookup@KDRankLUT@Umbra@@QEAAHH@Z
namespace f4m_1428e32d0 {
struct RankTable
{
    const uint32_t* entries;
    uint32_t layout;

    int32_t Umbra_KDRankLUT_lookup(int32_t index) const;
};

int32_t RankTable::Umbra_KDRankLUT_lookup(int32_t index) const
{
    int32_t result = 0;
    if (index & 0xffff0000)
        result = entries[(index >> 16) - 1];
    if (index & 0xff00)
    {
        int32_t offset = (index >> 8) - (index >> 16) - 1;
        uint32_t shift = (offset & 1) << 4;
        uint32_t value = entries[static_cast<int32_t>((layout >> 16) + (offset >> 1))];
        result += (static_cast<uint8_t>(value >> (shift + 8)) << 8) | static_cast<uint8_t>(value >> shift);
    }
    if (index & 0xf0)
    {
        int32_t offset = (index >> 4) - (index >> 8) - 1;
        uint32_t start = layout >> 16;
        int32_t base = start + (((layout >> 8) - start + 1) >> 1);
        uint32_t value = entries[(offset >> 2) + base];
        uint32_t shift = (offset & 3) << 3;
        result += static_cast<uint8_t>(value >> shift);
    }
    return result;
}
}   // namespace f4m_1428e32d0

// @f4 0x1428e33b0
// ?next@?$KDTraversal@V?$PointTraverse@$00@Umbra@@@Umbra@@QEAA_NAEAVNode@KDTree@2@AEAUNoUserData@2@@Z
namespace f4m_1428e33c0 {
namespace Umbra
{
    struct NoUserData
    {
    };

    class Vector3
    {
    public:
        float x;
        float y;
        float z;

        float operator[](int i) const { return (&x)[i]; }
    };

    class AABB
    {
    public:
        Vector3 minCorner;
        Vector3 maxCorner;

        AABB(const Vector3& mn, const Vector3& mx) : minCorner(mn), maxCorner(mx) {}

        bool contains(const float* p) const
        {
            return p[0] >= minCorner.x && maxCorner.x >= p[0] &&
                   p[1] >= minCorner.y && maxCorner.y >= p[1] &&
                   p[2] >= minCorner.z && maxCorner.z >= p[2];
        }
    };

    class KDTreeNode
    {
    public:
        Vector3 minCorner;
        int nodeIndex;
        Vector3 maxCorner;
        uint8_t unk1C;
        uint8_t axis;
        uint16_t faceMask;

        AABB getBounds() const { return AABB(minCorner, maxCorner); }
    };

    class KDTraverseStackEntry : public KDTreeNode
    {
    public:
        int side;
        NoUserData userData;
    };

    class DataArray
    {
    public:
        const void* base;
        uint32_t offset;
        int32_t stride;
        int32_t count;

        template<typename T>
        const T& get(int index) const
        {
            return reinterpret_cast<const T*>(reinterpret_cast<const uint8_t*>(base) + offset)[index];
        }

        int getCount() const { return count; }
    };

    class KDTree
    {
    public:
        int32_t nodeCount;
        const uint32_t* nodes;
        const uint32_t* lut;
        DataArray splits;

        float getSplit(const KDTreeNode& node) const
        {
            if (node.nodeIndex < splits.getCount())
                return splits.get<float>(node.nodeIndex);
            // Q14: widening axis to int before indexing keeps the node pointer in rdx at the second split site.
            int splitAxis = node.axis;
            return (node.maxCorner[splitAxis] + node.minCorner[splitAxis]) * 0.5f;
        }
    };

    class KDTraverseStack
    {
    public:
        KDTree tree;
        int top;
        KDTraverseStackEntry entries[40];

        void Umbra_KDTraverseStack_pushChildren(int sides, float split, bool flag, NoUserData first, NoUserData second);

        inline bool descend(int sides)
        {
            if (entries[top].axis == 3)
                return false;
            Umbra_KDTraverseStack_pushChildren(sides, tree.getSplit(entries[top]), true, entries[top].userData, entries[top].userData);
            return true;
        }
    };

    class KDTreePointLocator
    {
    public:
        float point[3];
        KDTraverseStack stack;
        bool testRoot;

        bool next(KDTreeNode& outNode, NoUserData& outUserData); // src: reasoned (next-leaf point traversal on Umbra::KDTreePointLocator 0x1429028d0, entered from 0x1428e2450 and 0x1428e33b0)
    };

    // Advance the point traversal stack until the next leaf node containing the query point is yielded.
    bool KDTreePointLocator::next(KDTreeNode& outNode, NoUserData& outUserData)
    {
        while (stack.top != -1)
        {
            KDTraverseStack& traverse = stack;
            bool inside;
            if (testRoot)
            {
                inside = traverse.entries[traverse.top].getBounds().contains(point);
                testRoot = false;
            }
            else
            {
                inside = true;
            }

            bool found = false;
            if (inside)
            {
                // Q14: 64-bit top index shares movsxd r8 across the leaf test and post-split descend without an extra copy.
                ptrdiff_t topIndex = traverse.top;
                if (traverse.entries[topIndex].axis == 3)
                {
                    outNode = traverse.entries[topIndex];
                    outUserData = traverse.entries[topIndex].userData;
                    found = true;
                }
                else
                {
                    int side = point[traverse.entries[topIndex].axis] < traverse.tree.getSplit(traverse.entries[topIndex]) ? 1 : 2;
                    if (traverse.descend(side))
                        continue;
                }
            }
            traverse.top--;
            if (found)
                return true;
        }
        return false;
    }
}
}   // namespace f4m_1428e33c0

// @f4 0x1428e3620
// ?rank@KDTree@Umbra@@AEBAHH@Z
namespace f4m_1428e3630 {
struct Descriptor_1428e3630
{
    uint32_t count;                 
    uint32_t unk04;                 
    uint32_t* words;                
    void* aux;                      
};

struct Local_1428e3630
{
    void* aux;                      
    uint32_t count;                 
    uint32_t unk0c;                 
};

uint32_t Umbra_KDRankLUT_lookup(Local_1428e3630* local, int32_t index);

uint32_t Umbra_KDTree_rank(Descriptor_1428e3630* descriptor, int32_t arg)
{
    Local_1428e3630 local;
    local.aux = descriptor->aux;
    int32_t index = arg + 1;
    uint32_t* words = descriptor->words;
    local.count = descriptor->count;
    int32_t bitPos = index & 0xf;

    uint32_t x = words[((int64_t)(2 * index)) >> 5] & ((1u << (2 * bitPos)) - 1u);
    x &= (x >> 1) & 0x55555555u;
    x = (x & 0x33333333u) + ((x >> 2) & 0x33333333u);
    x = (x + (x >> 4)) & 0x0f0f0f0fu;
    x += x >> 8;
    uint32_t base = Umbra_KDRankLUT_lookup(&local, index);
    uint32_t setBits = (x + (x >> 16)) & 0xffu;
    return base + ((uint32_t)bitPos - setBits);
}
}   // namespace f4m_1428e3630

// @f4 0x1428e3800
// ?traverse@?$KDTraverseStack@UNoUserData@Umbra@@@Umbra@@QEAAXW4KDTraverseEntry@2@@Z
namespace f4m_1428e3810 {
struct Segment {
    float from[3];
    int position;
    float to[3];
    char mode;
    unsigned char axis;
    unsigned char unk1e;
    unsigned char unk1f;
    int unk20;
    unsigned char value;
    unsigned char unk25;
    unsigned char unk26;
    unsigned char unk27;
};

struct SampleBuffer {
    char* data;
    unsigned baseOffset;
    int unk0c;
    int count;

    float Get(int i) const { return *(float*)(data + baseOffset + i * 4); }
};

struct Walker {
    void Umbra_KDTraverseStack_pushChildren(unsigned arg, float f, bool flag, unsigned char v1, unsigned char v2);

    void* unk00;
    void* unk08;
    void* unk10;
    SampleBuffer samples;
    int current;
    Segment segments[4];

    float Sample() const {
        const Segment& s = segments[current];
        int pos = s.position;
        if (pos < samples.count)
            return samples.Get(pos);
        unsigned a = s.axis;
        return (s.to[a] + s.from[a]) * 0.5f;
    }
    void Umbra_KDTraverseStack_traverse(unsigned arg);
};

void Walker::Umbra_KDTraverseStack_traverse(unsigned arg) {
    if (arg == 0 || segments[current].axis == 3) {
        current--;
        return;
    }
    float f = Sample();
    unsigned char v = segments[current].value;
    Umbra_KDTraverseStack_pushChildren(arg, f, true, v, v);
}
}   // namespace f4m_1428e3810
