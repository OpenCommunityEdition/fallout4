#include "f4_common.h"
#include <float.h>
#include <math.h>
#include <xmmintrin.h>
#include <string.h>
#include <emmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include <algorithm>

// @f4 0x14290fd30
// ??$init@VStartCellFinder@Umbra@@@TileTraverseTree@Umbra@@QEAA_NAEBVTransformer@1@AEBVIntersectFilter@1@VStartCellFinder@1@M@Z
namespace f4m_14290fd40 {
// src: PDB 1.10.155 ??$init@VStartCellFinder@Umbra@@@TileTraverseTree@Umbra@@QEAA_NAEBVTransformer@1@AEBVIntersectFilter@1@VStartCellFinder@1@M@Z
// Class and callee names from the symbol map; member layouts are stand-ins built from the uses here.

bool UmbraAABBOverlaps(const float* a, const float* b);

class UmbraQueryRunner
{
public:
    bool QueryKDTree(unsigned int tile, unsigned int node);
};

namespace Umbra
{
    typedef __m128 SIMDRegister;

    class Vector3
    {
    public:
        Vector3() {}
        Vector3(float x, float y, float z) { v[0] = x; v[1] = y; v[2] = z; }
        Vector3(const Vector3& o) { v[0] = o.v[0]; v[1] = o.v[1]; v[2] = o.v[2]; }

        void set(const Vector3& o) { v[0] = o.v[0]; v[1] = o.v[1]; v[2] = o.v[2]; }

        float& operator[](int i) { return v[i]; }
        const float& operator[](int i) const { return v[i]; }

        float v[3];
    };

    union Vector4
    {
        Vector4(const Vector3& xyz, float aw) { f.x = xyz[0]; f.y = xyz[1]; f.z = xyz[2]; f.w = aw; }

        SIMDRegister simd;
        struct
        {
            float x;
            float y;
            float z;
            float w;
        } f;
    };

    class AABB
    {
    public:
        AABB() : mn(0.0f, 0.0f, 0.0f), mx(0.0f, 0.0f, 0.0f) {}
        AABB(const AABB& o) : mn(o.mn) { mx = o.mx; }

        Vector3 mn;
        Vector3 mx;
    };

    struct Quad
    {
        Vector3 corners[4];
    };

    bool intersect(const AABB& box, const Quad& quad);

    class IntersectFilter
    {
    public:
        enum Type
        {
            OVERLAP_AABB = 0,
            OVERLAP_QUAD = 1,
            CONTAINS_POINT = 2
        };

        union
        {
            const float* aabb;
            const Quad* quad;
            const Vector3* point;
        };
        int type;
    };

    inline SIMDRegister SIMDSelect(SIMDRegister a, SIMDRegister b, SIMDRegister mask)
    {
        return _mm_or_ps(_mm_andnot_ps(mask, a), _mm_and_ps(mask, b));
    }

    inline SIMDRegister SIMDDot4(const SIMDRegister& a, const SIMDRegister& b)
    {
        SIMDRegister m = _mm_mul_ps(a, b);
        SIMDRegister sum = _mm_add_ps(_mm_shuffle_ps(m, m, 0x00), _mm_shuffle_ps(m, m, 0x55));
        sum = _mm_add_ps(sum, _mm_shuffle_ps(m, m, 0xaa));
        return _mm_add_ps(sum, _mm_shuffle_ps(m, m, 0xff));
    }

    class Transformer
    {
    public:
        SIMDRegister unknown000, unknown010, unknown020, unknown030, unknown040, unknown050, unknown060, unknown070;
        SIMDRegister unknown080, unknown090, unknown0a0, unknown0b0, unknown0c0, unknown0d0, unknown0e0, unknown0f0;
        SIMDRegister unknown100, unknown110, unknown120, unknown130, unknown140, unknown150, unknown160, unknown170;
        SIMDRegister unknown180, unknown190, unknown1a0, unknown1b0, unknown1c0, unknown1d0, unknown1e0;
        SIMDRegister frustumPlanes[5];
        SIMDRegister unknown240, unknown250, unknown260, unknown270, unknown280, unknown290, unknown2a0, unknown2b0;
        SIMDRegister unknown2c0, unknown2d0, unknown2e0, unknown2f0, unknown300, unknown310, unknown320, unknown330;
        SIMDRegister planeSelectMasks[6];
        SIMDRegister unknown3a0, unknown3b0, unknown3c0, unknown3d0, unknown3e0, unknown3f0, unknown400, unknown410;
        SIMDRegister unknown420, unknown430, unknown440, unknown450, unknown460, unknown470, unknown480, unknown490;
        Vector3 cameraPos;
        uint32_t unknown4ac;
        SIMDRegister unknown4b0;
        SIMDRegister boundsExpand;
        SIMDRegister unknown4d0, unknown4e0, unknown4f0, unknown500, unknown510, unknown520, unknown530, unknown540;
        SIMDRegister nearPlane;
    };

    class ImpTile
    {
    public:
        uint64_t unknown00, unknown08, unknown10, unknown18, unknown20, unknown28;
        float expand;
    };

    class DataArray
    {
    public:
        DataArray(const void* b, uint32_t o, int e, int c) : base(b), offset(o), elementSize(e), count(c) {}

        bool isEmpty() const { return offset == 0; }
        const void* getPtr(size_t byteOffset) const
        {
            return static_cast<const unsigned char*>(base) + byteOffset;
        }

        const void* base;
        uint32_t offset;
        int elementSize;
        int count;
    };

    struct ImpTome
    {
        DataArray getNodeDistances() const
        {
            return DataArray(this, nodeDistanceOffset, sizeof(float), treeBits >> 5);
        }

        uint32_t unknown00, unknown04, unknown08, unknown0c, unknown10;
        AABB bounds;
        uint32_t treeBits;
        uint32_t unknown30, unknown34, unknown38, unknown3c, unknown40, unknown44, unknown48, unknown4c;
        uint32_t unknown50, unknown54, unknown58, unknown5c, unknown60, unknown64, unknown68, unknown6c;
        uint32_t unknown70, unknown74, unknown78, unknown7c, unknown80, unknown84, unknown88, unknown8c;
        uint32_t unknown90, unknown94, unknown98;
        uint32_t nodeDistanceOffset;
    };

    class ArrayMapper;

    inline void setChildLink(uint16_t& node, int child)
    {
        node = (uint16_t)child | 0x8000;
    }

    inline void markFound(uint16_t& node)
    {
        node |= 0x4000;
    }

    inline float computeDist(const Vector3& p, const Vector3& mnv, const Vector3& mxv)
    {
        float distSqr = 0.0f;
        for (int axis = 0; axis < 3; axis++)
        {
            float delta = (p[axis] > mxv[axis]) ? (p[axis] - mxv[axis]) : ((p[axis] < mnv[axis]) ? (mnv[axis] - p[axis]) : 0.0f);
            distSqr += delta * delta;
        }
        return sqrtf(distSqr);
    }

    inline void setBit(uint32_t* bits, int index)
    {
        bits[index >> 5] |= 1u << (index & 31);
    }

    struct TileContentInfo
    {
        uint64_t unknown00, unknown08, unknown10, unknown18, unknown20, unknown28;
        bool wideCounts;
    };

    struct QueryState
    {
        bool nodeHasContent(int index) const;

        const ImpTome* tome;
        const TileContentInfo* contentInfo;
        ArrayMapper* contentCounts;
    };

    struct MappingStack
    {
        uint32_t unknown00;
        uint32_t depth;
    };

    struct MappingScope
    {
        MappingScope(MappingStack& mappingStack) : stack(&mappingStack)
        {
            const uint32_t previousDepth = mappingStack.depth;
            mappingStack.depth = previousDepth + 1;
            depth = previousDepth;
        }

        ~MappingScope();

        MappingStack* stack;
        uint32_t depth;
        uint32_t unknown0c;
    };

    class TileTraverseTree;

    struct QueryContext
    {
        QueryState* state;
        uint64_t workStorage;
        uint64_t unknown010, unknown018, unknown020, unknown028;
        uint64_t unknown030, unknown038, unknown040, unknown048;
        MappingStack mappings;

    private:
        friend class TileTraverseTree;
        const ImpTile* mapTile(int tile);
    };

    class ArrayMapper
    {
    public:
        ArrayMapper(QueryContext* context, const DataArray& array, size_t capacity)
            : workStorage(&context->workStorage), mapping(context->mappings)
        {
            const size_t offset = array.offset;
            Umbra_ArrayMapper_init(array.elementSize, capacity);
            const void* ptr = array.isEmpty() ? 0 : array.getPtr(offset);
            size = array.count;
            data = ptr;
        }

        ~ArrayMapper();

        intptr_t byteOffset(const int& index) const
        {
            return (intptr_t)elementSize * index;
        }

        template <class T> T get(int index) const
        {
            return *(const T*)((const unsigned char*)data + byteOffset(index));
        }

    private:
        void Umbra_ArrayMapper_init(size_t elementSize, size_t capacity);

        void* workStorage;
        const void* data;
        uint64_t unknown10;
        MappingScope mapping;
        int elementSize;
        uint32_t unknown2c, unknown30;
        int size;
    };

    inline bool QueryState::nodeHasContent(int index) const
    {
        if (contentInfo && contentInfo->wideCounts)
            return contentCounts->get<uint64_t>(index) != 0;
        return contentCounts->get<uint32_t>(index) != 0;
    }

    class KDTree
    {
    public:
        int getNumSplitValues() const { return splitValues.count; }
        float getSplitValue(int index) const
        {
            const float* values = (const float*)(splitValues.offset + (const unsigned char*)splitValues.base);
            return values[index];
        }

        uint64_t unknown00, unknown08, unknown10;
        DataArray splitValues;
    };

    enum KDTraverseEntry
    {
        KDTRAVERSE_BOTH = 3
    };

    template <class T> class KDTraverseStack
    {
    public:
        struct Entry
        {
            Vector3 mn;
            int index;
            Vector3 mx;
            uint8_t depth;
            uint8_t axis;
            uint8_t unknown1e, unknown1f;
            int unknown20;
            T userData;
        };

        // ?init@KDTraverseStack (out of line in the game)
        void Umbra_KDTraverseStack_init(const KDTree& tree, const AABB& bounds);
        // ?pushChildren@KDTraverseStack (out of line in the game)
        void Umbra_KDTraverseStack_pushChildren(KDTraverseEntry entries, float split, bool leftFirst, T left, T right);

        bool isEmpty() const { return top == -1; }
        Entry& getTop() { return stack[top]; }
        void pop() { top--; }

        uint64_t unknown00, unknown08, unknown10, unknown18, unknown20, unknown28;
        int top;
        Entry stack[40];
    };

    inline float getSplitValue(const KDTree& tree, const KDTraverseStack<int>::Entry& e)
    {
        if (e.index < tree.getNumSplitValues())
            return tree.getSplitValue(e.index);
        return (e.mx[e.axis] + e.mn[e.axis]) * 0.5f;
    }

    class PortalCuller;

    class StartCellFinder : public UmbraQueryRunner
    {
    public:
        PortalCuller* culler;
        const IntersectFilter* filter;
        int value;
    };

    class TileTraverseTree
    {
    public:
        struct PendingNode
        {
            PendingNode(uint16_t n, uint16_t c) : node(n), childrenLeft(c) {}

            uint16_t node;
            uint16_t childrenLeft;
        };

        template <class T>
        bool init(const Transformer& transformer, const IntersectFilter& filter, T finder, float lodScale);

        int allocNode()
        {
            int node = m_numNodes;
            m_numNodes = node + 1;
            m_nodes[node] = 0;
            return node;
        }

        QueryContext* m_query;
        uint64_t unknown008, unknown010;
        uint32_t* m_visitedTiles;
        KDTree m_tree;
        uint16_t* m_nodes;
        int m_maxNodes;
        int m_numNodes;
        KDTraverseStack<int> m_stack;
        PendingNode m_pending[40];
        int m_numPending;
        int unknown77c;
    };

    template <class T>
    bool TileTraverseTree::init(const Transformer& transformer, const IntersectFilter& filter, T finder, float lodScale)
    {
        m_numNodes = 1;
        {
            AABB rootBounds = m_query->state->tome->bounds;
            m_stack.Umbra_KDTraverseStack_init(m_tree, rootBounds);
        }
        m_stack.getTop().userData = allocNode();
        m_numPending = 0;
        unknown77c = -1;

        const ImpTome* tome = m_query->state->tome;
        ArrayMapper nodeDistances(m_query, tome->getNodeDistances(), 512);

        while (!m_stack.isEmpty() && m_numNodes < m_maxNodes)
        {
            int node = m_stack.getTop().userData;
            bool isLeaf = m_stack.getTop().axis == 3;

            AABB box;
            box.mn.set(m_stack.getTop().mn);
            box.mx.set(m_stack.getTop().mx);

            bool inside;
            switch (filter.type)
            {
            case IntersectFilter::OVERLAP_AABB:
                inside = UmbraAABBOverlaps(box.mn.v, filter.aabb);
                break;
            case IntersectFilter::OVERLAP_QUAD:
                inside = intersect(box, *filter.quad);
                break;
            case IntersectFilter::CONTAINS_POINT:
            {
                const Vector3& p = *filter.point;
                inside = p[0] >= box.mn[0] && p[0] <= box.mx[0] &&
                         p[1] >= box.mn[1] && p[1] <= box.mx[1] &&
                         p[2] >= box.mn[2] && p[2] <= box.mx[2];
                break;
            }
            default:
                inside = true;
                break;
            }

            bool hasContent = isLeaf || m_query->state->nodeHasContent(m_stack.getTop().index);

            if (isLeaf && inside)
            {
                if (finder.QueryKDTree(m_stack.getTop().index, node))
                {
                    for (int i = m_numPending; i != 0;)
                    {
                        i--;
                        if (m_nodes[m_pending[i].node] & 0x7fff)
                            break;
                        markFound(m_nodes[m_pending[i].node]);
                    }
                }
                else
                    inside = false;
            }

            bool visible = true;
            if (!inside && hasContent)
            {
                const ImpTile* tile = m_query->mapTile(m_stack.getTop().index);
                float e = tile->expand;
                SIMDRegister expand = _mm_setr_ps(e, e, e, 0.0f);
                expand = _mm_add_ps(expand, transformer.boundsExpand);
                Vector4 mn4(m_stack.getTop().mn, 1.0f);
                SIMDRegister mn = _mm_sub_ps(mn4.simd, expand);
                Vector4 mx4(m_stack.getTop().mx, 1.0f);
                SIMDRegister mx = _mm_add_ps(mx4.simd, expand);

                SIMDRegister d = SIMDDot4(transformer.nearPlane, SIMDSelect(mn, mx, transformer.planeSelectMasks[0]));
                d = _mm_min_ps(d, SIMDDot4(transformer.frustumPlanes[0], SIMDSelect(mn, mx, transformer.planeSelectMasks[1])));
                d = _mm_min_ps(d, SIMDDot4(transformer.frustumPlanes[1], SIMDSelect(mn, mx, transformer.planeSelectMasks[2])));
                d = _mm_min_ps(d, SIMDDot4(transformer.frustumPlanes[2], SIMDSelect(mn, mx, transformer.planeSelectMasks[3])));
                d = _mm_min_ps(d, SIMDDot4(transformer.frustumPlanes[3], SIMDSelect(mn, mx, transformer.planeSelectMasks[4])));
                d = _mm_min_ps(d, SIMDDot4(transformer.frustumPlanes[4], SIMDSelect(mn, mx, transformer.planeSelectMasks[5])));
                visible = _mm_movemask_ps(_mm_cmplt_ps(d, _mm_setzero_ps())) == 0;
            }

            bool split = false;
            if (visible)
            {
                split = !isLeaf;
                if (!inside && !isLeaf && hasContent && lodScale > 0.0f)
                {
                    Vector3 mnv = m_stack.getTop().mn;
                    Vector3 mxv = m_stack.getTop().mx;
                    float dist = computeDist(transformer.cameraPos, mnv, mxv);
                    if (dist > nodeDistances.get<float>(m_stack.getTop().index) * lodScale)
                        split = false;
                }

                if (!split)
                    setBit(m_visitedTiles, m_stack.getTop().index);
            }

            if (!split)
            {
                m_stack.pop();
                while (m_numPending != 0)
                {
                    if (--m_pending[m_numPending - 1].childrenLeft != 0)
                        break;
                    m_numPending--;
                }
                continue;
            }

            int left = allocNode();
            allocNode();
            setChildLink(m_nodes[node], left);
            const KDTraverseStack<int>::Entry& top = m_stack.getTop();
            float splitValue = getSplitValue(m_tree, top);
            m_stack.Umbra_KDTraverseStack_pushChildren(KDTRAVERSE_BOTH, splitValue, true, left, left + 1);
            m_pending[m_numPending] = PendingNode((uint16_t)node, 2);
            m_numPending++;
        }

        if (m_nodes[1] & 0x7fff)
        {
            AABB rootBounds = m_query->state->tome->bounds;
            m_stack.Umbra_KDTraverseStack_init(m_tree, rootBounds);
            m_stack.getTop().userData = 1;
        }
        return m_numNodes < m_maxNodes;
    }

    template bool TileTraverseTree::init<StartCellFinder>(const Transformer&, const IntersectFilter&, StartCellFinder, float);
}
}   // namespace f4m_14290fd40

// @f4 0x142910690
// ??$pushChildren@$00@?$KDTraverseStack@H@Umbra@@QEAAXW4KDTraverseEntry@1@M_NHH@Z
namespace f4m_1429106a0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct State_142902270
{
    float unk00[3];              
    uint32_t key;                
    float unk10[3];              
    union {
        uint32_t packed;         
        struct {
            uint8_t countByte;   
            uint8_t direction;   
            uint8_t flags;       
            uint8_t unk1f;       
        } bytes;
    };
};

struct Node_142902270
{
    State_142902270 state;       
    uint32_t type;               
    uint32_t value;              
};

struct Data_142902270
{
    uint8_t unk00[8];            
    uint32_t* bitArray;          
    uint8_t unk10[0x20];         
    int32_t count;               
    Node_142902270 nodes[1];     
};

int32_t Umbra_KDTree_rank(Data_142902270* data, int32_t key);

inline uint8_t GetDirection(const Data_142902270* data, int32_t key)
{
    return (uint8_t)((data->bitArray[(key * 2) >> 5] >> ((key & 0xf) * 2)) & 3);
}

void Umbra_KDTraverseStack_pushChildren(Data_142902270* data, int32_t mode, float newValue, uint8_t flag,
                   uint32_t valueA, uint32_t valueB)
{
    int32_t extra = 0;
    int32_t isThree = (mode == 3);

    if (isThree)
    {
        int32_t index = data->count;
        data->nodes[index + 1].state = data->nodes[index].state;
    }

    extra = (flag != 0) & isThree;

    int32_t index = data->count;
    int32_t key = (int32_t)data->nodes[index].state.key;
    int32_t result = Umbra_KDTree_rank(data, key);
    int32_t slot = result + result;
    int32_t direction = data->nodes[data->count].state.bytes.direction;

    if (mode & 2)
    {
        Node_142902270& node = data->nodes[data->count + ((extra ^ 1) & isThree)];
        node.state.key = (uint32_t)slot;
        node.state.bytes.direction = GetDirection(data, slot);
        node.value = valueB;
        node.type = 2;
        node.state.unk00[direction] = newValue;
        ++node.state.bytes.countByte;
        uint8_t mask = (uint8_t)(1 << (2 * direction));
        node.state.bytes.flags &= (uint8_t)~mask;
    }

    if (mode & 1)
    {
        Node_142902270& node = data->nodes[data->count + extra];
        int32_t oddSlot = slot - 1;
        node.state.key = (uint32_t)oddSlot;
        node.state.bytes.direction = GetDirection(data, oddSlot);
        node.type = 1;
        node.value = valueA;
        node.state.unk10[direction] = newValue;
        ++node.state.bytes.countByte;
        uint8_t mask = (uint8_t)(2 << (2 * direction));
        node.state.bytes.flags &= (uint8_t)~mask;
    }

    data->count += isThree;
}
}   // namespace f4m_1429106a0

// @f4 0x142911550
// ??0TileTraverseTree@Umbra@@QEAA@PEAVQueryContext@1@H@Z
namespace f4m_142911560 {
namespace Umbra
{
// src: Inferred from the packed node count and relative array offsets.
struct TileData
{
    int nodeCount() const { return packedCount >> 5; }
    int biasedNodeCount() const { return nodeCount() + 31; }

    char header[0x2c];
    unsigned int packedCount;
    int treeOffset;
    int unk34[2];
    int nodeOffset;
};

struct TileHolder
{
    TileData* data;
};

struct StackAlloc
{
    void* allocate(unsigned long long size, const char* tag);
};

struct QueryContext
{
    TileData* tile() const { return holder->data; }

    TileHolder* holder;
    StackAlloc allocator;
};

struct KDTree
{
    static int getLUTSize(int n);
};

struct BufferDesc
{
    BufferDesc() {}
    BufferDesc(TileData* data, int offset, int stride, int count)
        : data(data), offset(offset), stride(stride), count(count) {}

    TileData* data;
    int offset;
    int stride;
    int count;
};

inline BufferDesc nodeData(TileData* tile)
{
    return BufferDesc(tile, tile->nodeOffset, 4, tile->nodeCount());
}

struct TileLayout
{
    TileLayout() : nodeCount(0), base(0), nodes(0, 0, 0, 0) {}

    TileLayout(int count, void* mem, const BufferDesc& desc)
    {
        nodeCount = count;
        base = static_cast<unsigned int*>(mem);
        lut = base + static_cast<unsigned int>((count * 2 + 31) >> 5);
        nodes = desc;
    }

    int nodeCount;
    unsigned int* base;
    unsigned int* lut;
    BufferDesc nodes;
};

// src: The 40 traversal entries begin at offset 0x94 and are 40 bytes apart.
#pragma pack(push, 4)
struct TraverseState
{
    TraverseState() : index(-1), data(0), count(0) {}

    int index;
    void* data;
    int count;
};

struct TraverseEntry
{
    TraverseEntry() : data(0), count(0) {}

    void* data;
    int count;
    TraverseState state;
    int unk1C[3];
};
#pragma pack(pop)

struct TileTraverseTree
{
    QueryContext* ctx;
    void* unk08;
    int unk10;
    unsigned int* visited;
    TileLayout layout;
    unsigned short* order;
    int capacity;
    int unk5C;
    int unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    int unk88;
    int unk8C[2];
    TraverseEntry entries[40];

    TileTraverseTree(QueryContext* context, int cap);
};
}

extern "C" void* Umbra_mapArray(Umbra::StackAlloc* alloc, Umbra::BufferDesc* desc, int first, int count);

// src: 1.10.155 PDB name reported in prior attempts for 0x142911560.
Umbra::TileTraverseTree::TileTraverseTree(QueryContext* context, int cap)
    : ctx(context), unk08(0), unk10(0), capacity(cap), unk60(0), unk68(0), unk78(0), unk80(0), unk88(0)
{
    void* mem;
    {
        TileData* tile = context->tile();
        int count = tile->nodeCount();
        BufferDesc tree(tile, tile->treeOffset, 4,
                        ((count * 2 + 31) >> 5) + (KDTree::getLUTSize(count) >> 2));
        mem = Umbra_mapArray(&context->allocator, &tree, 0, -1);
    }

    TileData* source = context->tile();
    int count = context->tile()->nodeCount();
    layout = TileLayout(count, mem, nodeData(source));

    // The allocator's array header stores the element count before the 16-byte boundary.
    TileData* tile = context->tile();
    int words = tile->biasedNodeCount() >> 5;
    unsigned int* header = static_cast<unsigned int*>(
        context->allocator.allocate(sizeof(unsigned int) * (tile->biasedNodeCount() >> 5) + 16, 0));
    *header = words;
    visited = header + 4;
    if (visited)
        memset(visited, 0, sizeof(unsigned int) * (context->tile()->biasedNodeCount() >> 5));

    order = static_cast<unsigned short*>(context->allocator.allocate(sizeof(unsigned short) * capacity, 0));
    *order = 0;
}
}   // namespace f4m_142911560

// @f4 0x142911760
// ??1PortalCuller@Umbra@@QEAA@XZ
#pragma push_macro("UMBRA_ASSERT")
namespace f4m_142911770 {
namespace Umbra { class StackAlloc; }
void Umbra_unmapArray(Umbra::StackAlloc* alloc, const void* ptr);

void UmbraAssertFailed(const char* apExpression);
#define UMBRA_ASSERT(e) do { if (!(e)) UmbraAssertFailed(#e); } while (0)

// src: PDB 1.10.155 Umbra::PortalCuller::~PortalCuller (0x142911770)
namespace Umbra
{
    class StackAlloc
    {
    public:
        void* allocate(size_t size, const char* name);
        void deallocate(void* ptr);

        uint8_t unknown000[0x20];
    };

    struct AllocOwner
    {
        uint8_t unknown000[8];
        StackAlloc unknown008;
    };

    class ArrayMapper
    {
    public:
        ~ArrayMapper();

        void* unknown000;
        uint8_t unknown008[0x10];
        void* unknown018;
        int unknown020;
        uint8_t unknown024[4];
        unsigned int unknown028;
        uint8_t unknown02c[0xc];
    };

    namespace DepthBuffer_CachedBlockRow_dtor
    {
        struct Element
        {
            ~Element();
            uint8_t unknown000[0x18];
        };
    }

    struct ElementPair
    {
        ~ElementPair()
        {
            UMBRA_ASSERT(GetCount() <= Capacity);
        }

        enum { Capacity = 2 };
        int GetCount() const { return Capacity; }

        uint8_t unknown000[0x18];
        DepthBuffer_CachedBlockRow_dtor::Element elements[2];
    };

    struct MappedGroup
    {
        ~MappedGroup();

        AllocOwner* unknown000;
        uint8_t unknown008[0x10];
        char* unknown018;
        uint8_t unknown020[8];
        char* unknown028;
        uint8_t unknown030[0x20];
        char* unknown050;
    };

    inline MappedGroup::~MappedGroup()
    {
        unknown000->unknown008.deallocate(unknown050);
        if (unknown018)
        {
            unknown000->unknown008.deallocate(unknown018 - 0x10);
        }
        Umbra_unmapArray(&unknown000->unknown008, unknown028);
    }

    class PortalCuller
    {
    public:
        ~PortalCuller();

        AllocOwner* unknown000;
        uint8_t unknown008[0x138];
        char* unknown140;
        uint8_t unknown148[0x40];
        char* unknown188;
        ElementPair unknown190;
        ElementPair unknown1d8;
        MappedGroup unknown220;
        uint8_t unknown278[0x730];
        char* unknown9a8;
        uint8_t unknown9b0[0x230];
        ArrayMapper unknownbe0;
        ArrayMapper unknownc18;
    };

    PortalCuller::~PortalCuller()
    {
        if (unknown140)
        {
            unknown000->unknown008.deallocate(unknown140);
        }
        unknown000->unknown008.deallocate(unknown188);
        if (unknown9a8)
        {
            unknown000->unknown008.deallocate(unknown9a8 - 0x10);
        }
    }
}
}   // namespace f4m_142911770
#pragma pop_macro("UMBRA_ASSERT")

// @f4 0x142911870
// ??1TileTraverseTree@Umbra@@QEAA@XZ
namespace f4m_142911880 {
extern "C" void Umbra_StackAlloc_deallocate(void* self, void* ptr);
extern "C" void Umbra_unmapArray(void* self, void* ptr);

struct StackAlloc_142911880 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
};

extern "C" void Umbra_TileTraverseTree_dtor(StackAlloc_142911880* self)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self->unk00);
    Umbra_StackAlloc_deallocate(base + 8, reinterpret_cast<void*>(self->unk50));

    uint64_t v = self->unk18;
    if (v != 0) {
        uint8_t* b = reinterpret_cast<uint8_t*>(self->unk00);
        Umbra_StackAlloc_deallocate(b + 8, reinterpret_cast<void*>(v - 0x10));
    }

    uint8_t* b2 = reinterpret_cast<uint8_t*>(self->unk00);
    Umbra_unmapArray(b2 + 8, reinterpret_cast<void*>(self->unk28));
}
}   // namespace f4m_142911880

// @f4 0x1429118f0
// ??_GCellData@PortalCuller@Umbra@@QEAAPEAXI@Z
namespace f4m_142911900 {
// Reference: saved FNV empty deleting-destructor structure; target free helper independently verified. Pointer-only interface, storage extent unknown.
void FreeDefaultAlignedAllocation(void*);struct Object {Object* FUN_1429118f0(unsigned);};
Object* Object::FUN_1429118f0(unsigned flags){if(flags&1)FreeDefaultAlignedAllocation(this);return this;}
}   // namespace f4m_142911900

// @f4 0x142911970
// ?SIMDStore@Umbra@@YAXAEBT__m128@@AEAVVector3@1@@Z
namespace f4m_142911980 {
// Umbra (occlusion middleware) helper: stores an SSE vector into a 3-float vector. Name unknown (no PDB record).

void Umbra_SIMDStore(const __m128& src, float* dst)
{
    float raw[3] = { 0.0f, 0.0f, 0.0f };
    _mm_storeu_ps(raw, src);
    dst[0] = raw[0];
    dst[1] = raw[1];
    dst[2] = raw[2];
}
}   // namespace f4m_142911980

// @f4 0x142911a00
// ?addStartCell@PortalCuller@Umbra@@AEAAXAEBUTile@12@H@Z
namespace f4m_142911a10 {
namespace Umbra
{
	class BlockRasterBuffer
	{
	public:
		uint32_t bounds;
		void* pixels;
	};

	template <class T, class Index>
	class SinglyLinkedList
	{
	public:
		T* items;
		Index& head;

		SinglyLinkedList(T* items_, Index& head_) : items(items_), head(head_) {}

		void push(Index idx)
		{
			items[idx].next = head;
			head = idx;
		}
	};

	class PortalCuller
	{
	public:
		class CellData
		{
		public:
			uint16_t next;
			uint16_t prev;
			uint16_t handle;
			uint16_t flags;
			BlockRasterBuffer buffer;
		};

		// src: reasoned (Umbra::PortalCuller from 0x142914b90 freeCellBuffer, CellData from 0x142915f70;
		// seeds a starting cell with the root raster buffer and pushes it onto the bucket list)
		void addStartCell(const int& bucket, int cellHandle);

		uint16_t Umbra_PortalCuller_getFreeCell(int cellHandle);

		uint8_t unk000[0x180];
		BlockRasterBuffer m_rootBuffer;
		uint8_t unk190[0xE0];
		uint16_t* m_bucketHeads;
		uint8_t unk278[0x730];
		CellData* m_cells;
		uint8_t unk9B0[0x2D0];
		uint16_t m_cellMap[0x7FF];
	};

	// src: reasoned (Umbra::PortalCuller::addStartCell)
	void PortalCuller::addStartCell(const int& bucket, int cellHandle)
	{
		if (m_cellMap[cellHandle] & 0xC000)
			return;

		uint16_t index = Umbra_PortalCuller_getFreeCell(cellHandle);
		if (index == 0)
			return;

		m_cells[index].buffer = m_rootBuffer;
		SinglyLinkedList<CellData, uint16_t>(m_cells, m_bucketHeads[bucket]).push(index);
		m_cellMap[m_cells[index].handle] = index | 0x8000;
	}
}
}   // namespace f4m_142911a10

// @f4 0x142911ee0
// ?enterTile@PortalCuller@Umbra@@AEAAXAEBUTile@12@@Z
namespace f4m_142911ef0 {
extern const __m128 DAT_1430a0900; // Quantization scale

namespace Umbra
{

class Vector3 {
public:
    float x, y, z;
};

class AABB {
public:
    Vector3 min, max;
};

// Offsets are relative to their owning tile or tome. Zero denotes an absent array.
class Offset {
public:
    Offset(unsigned int value = 0) : offset(value) {}
    operator unsigned int() const { return offset; }
    unsigned int offset;
};

class DataArray {
public:
    DataArray() : base(0), offset(0), elementSize(0), count(0) {}
    DataArray(const void* address, Offset byteOffset, int stride, int length)
        : base(address), offset(byteOffset), elementSize(stride), count(length) {}

    const unsigned char* getPtr() const
    {
        if (!offset)
            return 0;
        return static_cast<const unsigned char*>(base) + offset;
    }

    const void* base;
    Offset offset;
    int elementSize;
    int count;
};

class ArrayMapper {
public:
    void setData(const DataArray& array)
    {
        // Q14: Resolve the offset before updating the mapper.
        const unsigned char* start = array.getPtr();
        count = array.count;
        data = start;
    }

    void* allocator;
    const unsigned char* data;
    void* buffer;
    void* tagManager;
    int tag;
    int currentBlock;
    int elementSize;
    int elementsPerBlock;
    int firstIndex;
    int count;
};

class ImpTile {
public:
    DataArray getCells() const
    {
        return DataArray(this, cellOffset, 36, cellCount);
    }

    AABB bounds;
    unsigned int nodeCountAndBits;
    unsigned int treeOffset;
    unsigned int cellMapOffset;
    int splitCount;
    unsigned int splitOffset;
    unsigned int flags;
    float portalExpansion;
    unsigned short cellCount;
    unsigned short portalCount;
    Offset cellOffset;
    Offset portalOffset;
};

class ExternalTile {
public:
    int tomeIndex;
    int tileIndex;
    Offset cellOffset;
    Offset portalOffset;
};

class ImpTome {
public:
    uint8_t pad_0000[16];
    unsigned char flags;
};
class MappedTome {
public:
    int index;
    const void* context;
    const ImpTome* tome;
    const void* collectionBase;
    const void* objectMap;
    int objectOffset;
};

class MappedTile : public MappedTome {
public:
    const ImpTile* tile;
    const ExternalTile* external;
    int localIndex;

    DataArray getExternalCells() const
    {
        if (external && external->cellOffset)
            return DataArray(collectionBase, external->cellOffset, 8, tile->cellCount);
        return DataArray();
    }
};

class QueryContext
{
public:
    uint8_t pad_0000[0x68];
    int* generation;
    void mapTile(MappedTile& mappedTile, int mapIndex);
};



struct Transformer
{
    uint8_t pad_0000[0x4A0];
    Vector3 camera;
    uint8_t pad_04ac[0x14];
    __m128 expansion;
};

struct ActivePlaneSet
{
    uint8_t pad_0000[8];
};

struct Plane;

struct Tile
{
    int headIndex;
    int mapIndex;
};

struct FloatVector
{
    Vector3 position;
    float w;
};

struct CellData
{
    uint16_t next;
    uint16_t previous;
    uint16_t cellIndex;
    uint8_t pad_0006[18];
};

class PortalCuller
{
private:
    static uint16_t Pop(uint16_t& head, CellData* nodes)
    {
        uint16_t node = head;
        if (node) head = nodes[node].next;
        return node;
    }
    void enterTile(const Tile& tile);

    QueryContext* context;
    Transformer* transformer;
    uint8_t pad_0010[0x260];
    uint16_t* heads;
    uint8_t pad_0278[0x730];
    CellData* cellNodes;
    uint8_t pad_09b0[0x10];
    __m128 tileMinimum;
    __m128 cellScale;
    __m128 tileExpansion;
    uint8_t pad_09f0[0x120];
    int cameraGridPosition[4];
    int gridExpansion[4];
    uint8_t pad_0b30[8];
    MappedTile mappedTile;
    ActivePlaneSet activePlaneSet;
    uint8_t pad_0b88[0x58];
    ArrayMapper cells;
    ArrayMapper externalCells;
    uint8_t pad_0c50[0x30];
    uint16_t activeFlags[2048];
    int activeCount;
    uint8_t pad_1c84[4];
    uint8_t useObjectFlags;
    uint8_t objectFlagsEnabled;
    uint8_t pad_1c8a[6];
    int cellBudget;
};

static_assert(sizeof(MappedTile) == 0x48, "Mapped tile size");
static_assert(sizeof(ArrayMapper) == 0x38, "Mapper size");

} // namespace Umbra

bool Umbra_Transformer_computeActivePlaneSet(Umbra::Transformer* transformer, Umbra::ActivePlaneSet& activePlaneSet, const Umbra::Plane* planes, __m128& vec1, __m128& vec2);

// Loads an aligned point and sets its W component to 1.
// Q14: each loader spells its masks separately so they stay separate loads.
static __forceinline __m128 LoadW1(const float* p)
{
    static const __m128i wMask = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, -1, -1, -1 };
    return _mm_or_ps(_mm_andnot_ps(_mm_castsi128_ps(_mm_set_epi32(-1, 0, 0, 0)), _mm_load_ps(p)), _mm_and_ps(_mm_set1_ps(1.0f), _mm_castsi128_ps(wMask)));
}

static __forceinline __m128 Select(__m128 mask, __m128 a, __m128 b)
{
    return _mm_or_ps(_mm_and_ps(mask, a), _mm_andnot_ps(mask, b));
}

// Fast reciprocal with one Newton-Raphson step; zero lanes use 1.
static __forceinline __m128 FastReciprocal(__m128 value)
{
    __m128 zeroLanes = _mm_cmpeq_ps(value, _mm_setzero_ps());
    __m128 estimate = _mm_rcp_ps(Select(zeroLanes, _mm_set1_ps(1.0f), value));
    return _mm_sub_ps(_mm_add_ps(estimate, estimate), _mm_mul_ps(_mm_mul_ps(value, estimate), estimate));
}
static __forceinline __m128 ReciprocalEstimate(__m128 value)
{
    __m128 zeroLanes = _mm_cmpeq_ps(value, _mm_setzero_ps());
    __m128 inverse = _mm_andnot_ps(zeroLanes, value);
    __m128 oneMasked = _mm_and_ps(_mm_set1_ps(1.0f), zeroLanes);
    return _mm_rcp_ps(_mm_or_ps(inverse, oneMasked));
}


// Loads an unaligned point and sets its W component to 1.
static __forceinline __m128 LoadW1Unaligned(const float* p)
{
    static const __m128i wMask = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, -1, -1, -1 };
    return _mm_or_ps(_mm_andnot_ps(_mm_castsi128_ps(_mm_setr_epi32(0, 0, 0, -1)), _mm_loadu_ps(p)), _mm_and_ps(_mm_set1_ps(1.0f), _mm_castsi128_ps(wMask)));
}

// src: reasoned from QueryContext::mapTile, cell activation and tile bounds
void Umbra::PortalCuller::enterTile(const Tile& tile)
{
    int zeroGeneration = 0;
    int* generation = context->generation;
    int* baseGeneration = (*generation >= 0) ? generation : &zeroGeneration;
    *generation = *baseGeneration + 1;

    context->mapTile(mappedTile, tile.mapIndex);

    const ImpTile* currentTile = mappedTile.tile;
    const unsigned short flag = 0x8000;
    objectFlagsEnabled = (useObjectFlags != 0 && (mappedTile.tome->flags & 1) != 0) ? 1 : 0;

    cells.setData(currentTile->getCells());
    externalCells.setData(mappedTile.getExternalCells());

    // Convert the two box corners to homogeneous points.
    __m128 boxMin = LoadW1((const float*)currentTile);
    __m128 boxMax = LoadW1Unaligned((const float*)currentTile + 3);
    tileMinimum = boxMin;
    cellScale = _mm_mul_ps(_mm_sub_ps(boxMax, boxMin), _mm_load_ps((const float*)&DAT_1430a0900));

    __m128 expansion = _mm_add_ps(_mm_set_ps(0.0f, currentTile->portalExpansion, currentTile->portalExpansion, currentTile->portalExpansion), transformer->expansion);
    // Q14: the refined reciprocal outlives the camera point's scope.
    __m128 refined;
    {
        __declspec(align(16)) FloatVector camera;
        camera.w = 0.0f;
        camera.position.x = transformer->camera.x;
        camera.position.y = transformer->camera.y;
        camera.position.z = transformer->camera.z;
        // Reciprocal of the cell scale with one Newton step; zero axes use 1.
        __m128 reciprocal = ReciprocalEstimate(cellScale);
        refined = _mm_sub_ps(_mm_add_ps(reciprocal, reciprocal), _mm_mul_ps(_mm_mul_ps(cellScale, reciprocal), reciprocal));
        _mm_store_si128((__m128i*)&cameraGridPosition, _mm_cvttps_epi32(_mm_mul_ps(_mm_sub_ps(_mm_load_ps((const float*)&camera), boxMin), refined)));
        _mm_store_si128((__m128i*)&gridExpansion, _mm_cvttps_epi32(_mm_add_ps(_mm_mul_ps(refined, expansion), _mm_set1_ps(1.0f))));
        tileExpansion = expansion;
        Umbra_Transformer_computeActivePlaneSet(transformer, activePlaneSet, nullptr, _mm_sub_ps(boxMin, expansion), _mm_add_ps(expansion, boxMax));
    }

    // Transfer the tile queue to the active cell list.
    long long headIndex = tile.headIndex;
    CellData* nodes = cellNodes;
    uint16_t* tileHeads = heads;
    activeCount = 0;
    for (;;)
    {
        uint16_t node = Pop(tileHeads[headIndex], nodes);
        if (!node)
            break;
        uint16_t oldHead = nodes[0].previous;
        nodes[node].next = 0;
        nodes[node].previous = oldHead;
        nodes[nodes[0].previous].next = node;
        nodes[0].previous = node;
        activeFlags[cellNodes[node].cellIndex] = node | flag;
        ++activeCount;
    }

    cellBudget = currentTile->cellCount * 2;
}
}   // namespace f4m_142911ef0

// @f4 0x1429121d0
// ?execute@PortalCuller@Umbra@@QEAA?AW4ErrorCode@Query@2@AEAVVisibilityResult@2@_N1AEBVAABB@2@H@Z
namespace f4m_1429121e0 {
extern "C" bool Umbra_PortalCuller_init(void* culler, bool second, bool first, void* extra, int32_t value);
extern "C" void Umbra_PortalCuller_traverse(void* culler);

namespace Umbra
{

struct QueryContext_1429121e0
{
    uint8_t unk00[0x34];
    uint32_t result;
};

struct ImpOcclusionBuffer_1429121e0
{
    uint8_t unk000[0x590];
    uint8_t* buffer;
};

struct QueryOutput_1429121e0
{
    uint8_t unk00[0x30];
    ImpOcclusionBuffer_1429121e0* occlusionBuffer;
    uint8_t* secondaryBuffer;
    float secondaryDepth;
};

struct DepthBufferState_1429121e0
{
    QueryContext_1429121e0* context;
    uint8_t* buffer;
    float maxDepth;
    bool readOnly;
    uint8_t unk18[0x30];

    inline void clear()
    {
        uint8_t* end = buffer + 0x4000;
        for (uint8_t* p = buffer; p < end; p += 0x400)
            memset(p, 0, 0x400);
        maxDepth = 0.0f;
    }

    inline void setBuffer(uint8_t* ptr, bool isReadOnly)
    {
        readOnly = isReadOnly;
        buffer = ptr;
    }

    inline void setMaxDepth(float depth)
    {
        maxDepth = depth;
    }
};

class PortalCuller
{
public:
    uint32_t execute(QueryOutput_1429121e0* output, bool first, bool second, void* extra, int32_t value);

    QueryContext_1429121e0* m_context;
    void* m_stackAlloc;
    QueryOutput_1429121e0* m_output;
    uint8_t m_unk18[0x178];
    DepthBufferState_1429121e0 m_writeBuffer;
    DepthBufferState_1429121e0 m_readBuffer;
};

// src: reasoned (Umbra::PortalCuller entry point invoked at 0x1428b56eb after constructing PortalCuller; sibling of Umbra::PortalCuller::freeCellBuffer at 0x142914b90)
uint32_t PortalCuller::execute(QueryOutput_1429121e0* output, bool first, bool second, void* extra, int32_t value)
{
    m_output = output;
    if (output->occlusionBuffer)
    {
        uint8_t* buffer = output->occlusionBuffer->buffer;
        m_writeBuffer.readOnly = false;
        m_writeBuffer.buffer = buffer;
        m_writeBuffer.clear();
    }

    m_readBuffer.setBuffer(m_output->secondaryBuffer, true);
    m_readBuffer.setMaxDepth(m_output->secondaryDepth);

    if (Umbra_PortalCuller_init(this, second, first, extra, value))
        Umbra_PortalCuller_traverse(this);

    return m_context->result;
}

}
}   // namespace f4m_1429121e0

// @f4 0x1429122b0
// ?expandNode@TileTraverseTree@Umbra@@AEAAHH@Z
namespace f4m_1429122c0 {
struct StringTable_1429122c0
{
    uint8_t unk00[0x50];
    uint16_t* data;      
    int32_t unk58;       
    int32_t length;      
};

int32_t Umbra_TileTraverseTree_expandNode(StringTable_1429122c0* table, int32_t index)
{
    uint16_t* data = table->data;
    int32_t first = table->length++;
    data[first] = 0;

    data = table->data;
    int32_t second = table->length++;
    data[second] = 0;

    data = table->data;
    data[index] = (uint16_t)((uint16_t)first | 0x8000);
    return first;
}
}   // namespace f4m_1429122c0

// @f4 0x142914040
// ?findRemoteCell@PortalCuller@Umbra@@AEAAGAEAUTile@12@HHAEAW4CellState@12@@Z
namespace f4m_142914050 {
struct Object_142914050
{
    uint16_t usNext;
    uint16_t pad02;
    uint16_t usKey;
    uint8_t pad06[0x18 - 0x06];
};

struct Slot_142914050
{
    int32_t iBucket;
    uint32_t uiHash;
};

struct Map_142914050
{
    uint8_t pad000[0x220];
    uint8_t Index[0x50];
    uint16_t* pBuckets;
    uint8_t pad278[0x9a8 - 0x278];
    Object_142914050* pEntries;
};

int32_t Umbra_TileTraverseTree_getTraversableTile(void* apIndex, uint32_t auiHash);
uint16_t Umbra_PortalCuller_getFreeCell(Map_142914050* apMap, uint32_t auiKey);

uint16_t Umbra_PortalCuller_findRemoteCell(Map_142914050* apMap, Slot_142914050* apSlot, uint32_t auiHash, uint32_t auiKey, int32_t* apResult)
{
    int32_t iBucket = Umbra_TileTraverseTree_getTraversableTile(apMap->Index, auiHash);
    apSlot->iBucket = iBucket;
    apSlot->uiHash = auiHash;
    Object_142914050* pEntries = apMap->pEntries;
    uint16_t usEntry = apMap->pBuckets[iBucket];
    while (usEntry && pEntries[usEntry].usKey != auiKey)
        usEntry = pEntries[usEntry].usNext;
    if (usEntry)
    {
        *apResult = 2;
        return usEntry;
    }
    *apResult = 0;
    return Umbra_PortalCuller_getFreeCell(apMap, auiKey);
}
}   // namespace f4m_142914050

// @f4 0x142914b80
// ?freeCellBuffer@PortalCuller@Umbra@@AEAAXG@Z
namespace f4m_142914b90 {
namespace Umbra
{
class BlockRect
{
 public:
    BlockRect() : x0(0), y0(0), x1(0), y1(0)
    {
    }

    unsigned char x0;
    unsigned char y0;
    unsigned char x1;
    unsigned char y1;
};

class BlockRasterBuffer
{
 public:
    BlockRasterBuffer() : m_data(0)
    {
    }

    void clear()
    {
        m_rect = BlockRect();
        m_data = 0;
    }

    BlockRect m_rect;
    void* m_data;
};

class BufferAllocator
{
 public:
    void Umbra_BufferAllocator_releaseBuffer(BlockRasterBuffer& buffer);
};

class PortalCuller
{
 public:
    class CellData
    {
     public:
        unsigned short m_next;
        unsigned short m_prev;
        unsigned short m_tile;
        unsigned short m_pad;
        BlockRasterBuffer m_buffer;
    };

 private:
    void freeCellBuffer(unsigned short index);

    unsigned char m_header[0x140];
    BufferAllocator* m_bufferAllocator;
    unsigned char m_pad148[0x9a8 - 0x148];
    CellData* m_cells;
};

// src: PDB 1.10.155 0x142914b90 (Umbra::PortalCuller::freeCellBuffer)
void PortalCuller::freeCellBuffer(unsigned short index)
{
    CellData& cell = m_cells[index];
    m_bufferAllocator->Umbra_BufferAllocator_releaseBuffer(cell.m_buffer);
    cell.m_buffer.clear();
}
}
}   // namespace f4m_142914b90

// @f4 0x142914ca0
// ?frustumTestBoundsZeroPlane@Transformer@Umbra@@QEBA_NT__m128@@0@Z
namespace f4m_142914cb0 {
// src: PC_PDB_2019 0x142914cb0 (declaration types; members are read and written at byte offsets)

bool Umbra_Transformer_frustumTestBoundsZeroPlane(uint8_t* a0, uint8_t* a1, uint8_t* a2)
{
    return ((uint32_t)_mm_movemask_ps(_mm_cmplt_ps(_mm_min_ps(_mm_min_ps(_mm_min_ps(_mm_min_ps(_mm_min_ps(_mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a2), *(__m128*)(a0 + 0x340)), _mm_andnot_ps(*(__m128*)(a0 + 0x340), *(__m128*)(a1))), *(__m128*)(a0 + 0x550)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a2), *(__m128*)(a0 + 0x340)), _mm_andnot_ps(*(__m128*)(a0 + 0x340), *(__m128*)(a1))), *(__m128*)(a0 + 0x550)), 0x55), _mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a2), *(__m128*)(a0 + 0x340)), _mm_andnot_ps(*(__m128*)(a0 + 0x340), *(__m128*)(a1))), *(__m128*)(a0 + 0x550)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a2), *(__m128*)(a0 + 0x340)), _mm_andnot_ps(*(__m128*)(a0 + 0x340), *(__m128*)(a1))), *(__m128*)(a0 + 0x550)), 0x0)), _mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a2), *(__m128*)(a0 + 0x340)), _mm_andnot_ps(*(__m128*)(a0 + 0x340), *(__m128*)(a1))), *(__m128*)(a0 + 0x550)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a2), *(__m128*)(a0 + 0x340)), _mm_andnot_ps(*(__m128*)(a0 + 0x340), *(__m128*)(a1))), *(__m128*)(a0 + 0x550)), 0xaa)), _mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a2), *(__m128*)(a0 + 0x340)), _mm_andnot_ps(*(__m128*)(a0 + 0x340), *(__m128*)(a1))), *(__m128*)(a0 + 0x550)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a2), *(__m128*)(a0 + 0x340)), _mm_andnot_ps(*(__m128*)(a0 + 0x340), *(__m128*)(a1))), *(__m128*)(a0 + 0x550)), 0xff)), _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x350), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x350), *(__m128*)(a1))), *(__m128*)(a0 + 0x1f0)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x350), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x350), *(__m128*)(a1))), *(__m128*)(a0 + 0x1f0)), 0x55), _mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x350), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x350), *(__m128*)(a1))), *(__m128*)(a0 + 0x1f0)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x350), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x350), *(__m128*)(a1))), *(__m128*)(a0 + 0x1f0)), 0x0)), _mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x350), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x350), *(__m128*)(a1))), *(__m128*)(a0 + 0x1f0)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x350), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x350), *(__m128*)(a1))), *(__m128*)(a0 + 0x1f0)), 0xaa)), _mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x350), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x350), *(__m128*)(a1))), *(__m128*)(a0 + 0x1f0)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x350), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x350), *(__m128*)(a1))), *(__m128*)(a0 + 0x1f0)), 0xff))), _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x360), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x360), *(__m128*)(a1))), *(__m128*)(a0 + 0x200)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x360), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x360), *(__m128*)(a1))), *(__m128*)(a0 + 0x200)), 0x55), _mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x360), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x360), *(__m128*)(a1))), *(__m128*)(a0 + 0x200)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x360), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x360), *(__m128*)(a1))), *(__m128*)(a0 + 0x200)), 0x0)), _mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x360), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x360), *(__m128*)(a1))), *(__m128*)(a0 + 0x200)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x360), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x360), *(__m128*)(a1))), *(__m128*)(a0 + 0x200)), 0xaa)), _mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x360), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x360), *(__m128*)(a1))), *(__m128*)(a0 + 0x200)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x360), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x360), *(__m128*)(a1))), *(__m128*)(a0 + 0x200)), 0xff))), _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x370), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x370), *(__m128*)(a1))), *(__m128*)(a0 + 0x210)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x370), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x370), *(__m128*)(a1))), *(__m128*)(a0 + 0x210)), 0x55), _mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x370), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x370), *(__m128*)(a1))), *(__m128*)(a0 + 0x210)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x370), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x370), *(__m128*)(a1))), *(__m128*)(a0 + 0x210)), 0x0)), _mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x370), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x370), *(__m128*)(a1))), *(__m128*)(a0 + 0x210)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x370), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x370), *(__m128*)(a1))), *(__m128*)(a0 + 0x210)), 0xaa)), _mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x370), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x370), *(__m128*)(a1))), *(__m128*)(a0 + 0x210)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x370), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x370), *(__m128*)(a1))), *(__m128*)(a0 + 0x210)), 0xff))), _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x380), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x380), *(__m128*)(a1))), *(__m128*)(a0 + 0x220)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x380), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x380), *(__m128*)(a1))), *(__m128*)(a0 + 0x220)), 0x55), _mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x380), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x380), *(__m128*)(a1))), *(__m128*)(a0 + 0x220)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x380), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x380), *(__m128*)(a1))), *(__m128*)(a0 + 0x220)), 0x0)), _mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x380), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x380), *(__m128*)(a1))), *(__m128*)(a0 + 0x220)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x380), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x380), *(__m128*)(a1))), *(__m128*)(a0 + 0x220)), 0xaa)), _mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x380), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x380), *(__m128*)(a1))), *(__m128*)(a0 + 0x220)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x380), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x380), *(__m128*)(a1))), *(__m128*)(a0 + 0x220)), 0xff))), _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x390), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x390), *(__m128*)(a1))), *(__m128*)(a0 + 0x230)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x390), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x390), *(__m128*)(a1))), *(__m128*)(a0 + 0x230)), 0x55), _mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x390), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x390), *(__m128*)(a1))), *(__m128*)(a0 + 0x230)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x390), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x390), *(__m128*)(a1))), *(__m128*)(a0 + 0x230)), 0x0)), _mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x390), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x390), *(__m128*)(a1))), *(__m128*)(a0 + 0x230)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x390), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x390), *(__m128*)(a1))), *(__m128*)(a0 + 0x230)), 0xaa)), _mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x390), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x390), *(__m128*)(a1))), *(__m128*)(a0 + 0x230)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x390), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x390), *(__m128*)(a1))), *(__m128*)(a0 + 0x230)), 0xff))), _mm_setzero_ps())) == 0);
}
}   // namespace f4m_142914cb0

// @f4 0x1429153a0
// ?getFreeCell@PortalCuller@Umbra@@AEAAGH@Z
namespace f4m_1429153b0 {
typedef int64_t code_t(...);

uint16_t Umbra_PortalCuller_freeOneCell(void* self);

struct Cell
{
    uint16_t next; // +0x0
    uint8_t pad0[2]; // +0x2
    uint16_t value; // +0x4
    uint8_t pad1[0x12]; // +0x6
};

struct PortalCuller
{
    uint8_t padding[0x9a8]; // +0x0
    Cell* volatile table; // +0x9a8
    uint16_t freeCell; // +0x9b0
};

uint16_t Umbra_PortalCuller_getFreeCell(PortalCuller* self, int index)
{
    Cell* cells = self->table;
    uint16_t cell = self->freeCell;
    if (cell != 0)
    {
        self->freeCell = cells[cell].next;
    }
    else
    {
        cell = Umbra_PortalCuller_freeOneCell(self);
        if (cell == 0)
        {
            return 0;
        }
    }
    self->table[cell].value = (uint16_t)index;
    return cell;
}
}   // namespace f4m_1429153b0

// @f4 0x1429154d0
// ?getPortalExpand@QueryContext@Umbra@@QEAAMH@Z
namespace f4m_1429154e0 {
struct Object_1429154e0 {
    char pad00[0x30];
    float value;  // 30
};
Object_1429154e0* Umbra_QueryContext_mapTile();

// The float at +0x30 of the object Umbra_QueryContext_mapTile returns.
float Umbra_QueryContext_getPortalExpand()
{
    return Umbra_QueryContext_mapTile()->value;
}
}   // namespace f4m_1429154e0

// @f4 0x142915910
// ?init@?$KDTraverseStack@H@Umbra@@QEAAXAEBVKDTree@2@AEBVAABB@2@@Z
namespace f4m_142915920 {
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
void Umbra_KDTraverseStack_init(TreeTraversal* traversal, const TreeData& tree, const TreeBounds& bounds)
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
}   // namespace f4m_142915920

// @f4 0x1429159e0
// ?init@?$PortalIteratorT@$0A@@Umbra@@QEAAHAEBVMappedTile@2@AEAVCellNode@2@PEAVExtCellNode@2@@Z
namespace f4m_1429159f0 {
// Target: Umbra_PortalIteratorT_init (156 bytes)

typedef unsigned int u32;
typedef unsigned long long u64;

struct Range { u64 q; u32 offset; u32 stride; u32 count; };
static inline Range MakeRange(u64 q, u32 o, u32 c) { Range r; r.q = q; r.offset = o; r.stride = 16; r.count = c; return r; }

struct Hdr2 { char pad[8]; u32 count; u32 base; };
struct Hdr1 { char pad[0x3c]; u32 base; };

struct Src {
    char pad[0x18];
    u64 q18;
    char pad2[0x10];
    Hdr1* h30;
    Hdr2* h38;
};

struct Idx { u32 index; u32 count; };

struct Out {
    u64 pad0;
    char* ptr;
    u32 count;
    u32 pad14;
    Range range;
    bool flag;
};

u32 Umbra_PortalIteratorT_init(Out* out, Src* src, Idx* a, Idx* b)
{
    out->range.count = 0;
    out->flag = false;
    if (b) {
        Hdr2* h = src->h38;
        if (h && h->count != 0) {
            out->range = MakeRange(src->q18, b->index * 16 + h->base, b->count);
        }
    }
    Hdr1* h1 = src->h30;
    u32 cnt = a->count;
    u32 off = a->index * 16 + h1->base;
    char* p = off == 0 ? 0 : (char*)h1 + off;
    out->ptr = p;
    u32 n = p ? cnt : 0;
    out->count = n;
    _mm_prefetch(p, _MM_HINT_T0);
    return n;
}
}   // namespace f4m_1429159f0

// @f4 0x142915f60
// ?insertBefore@?$DoublyLinkedList@VCellData@PortalCuller@Umbra@@G@Umbra@@QEAAXGG@Z
namespace f4m_142915f70 {
namespace Umbra
{
class PortalCuller
{
 public:
    class CellData
    {
     public:
        unsigned short m_next;
        unsigned short m_prev;
        unsigned short m_tile;
        unsigned short m_pad;
        unsigned char m_buffer[16];
    };
};

template <class T, class I> class DoublyLinkedList
{
 public:
    void insertBefore(I node, I before);

 private:
    T* m_nodes;
};

template <class T, class I> void DoublyLinkedList<T, I>::insertBefore(I node, I before)
{
    T& n = m_nodes[node];
    T& b = m_nodes[before];
    n.m_prev = b.m_prev;
    n.m_next = before;
    m_nodes[b.m_prev].m_next = node;
    b.m_prev = node;
}

// src: PDB 1.10.155 0x142915f70 (Umbra::DoublyLinkedList<Umbra::PortalCuller::CellData, unsigned short>::insertBefore)
template void DoublyLinkedList<PortalCuller::CellData, unsigned short>::insertBefore(unsigned short node, unsigned short before);
}
}   // namespace f4m_142915f70

// @f4 0x142916180
// ?next@TileTraverseTree@Umbra@@QEAAHAEAH@Z
namespace f4m_142916190 {
struct PackedTree {
    int count;
    const unsigned* nodes;
    const unsigned* ranks;

    unsigned char axis(int index) const {
        const unsigned word = nodes[static_cast<__int64>(index * 2) >> 5];
        return static_cast<unsigned char>((word >> ((index & 15) * 2)) & 3);
    }
};

int Umbra_KDTree_rank(const PackedTree*, int);

struct TreeEntry {
    float low[3];
    int node;
    float high[3];
    unsigned char level, axis, faceMask, reserved;
    int side, tag;

    float midpoint(int dimension) const {
        return (high[dimension] + low[dimension]) * 0.5f;
    }
};

struct ChildTags {
    int right, left;
};

struct SplitTreeData {
    PackedTree topology;
    const char* splitBase;
    unsigned splitOffset;
    int splitCapacity, splitCount, nodeCount;
};

struct TreeStack {
    SplitTreeData tree;
    int top;
    TreeEntry entries[40];

    TreeEntry& current() { return entries[top]; }

    void pushChildren(int rightNode, int leftTag, int rightTag) {
        setChild(entries[top], rightNode, 2, rightTag);
        setChild(entries[top + 1], rightNode - 1, 1, leftTag);
        ++top;
    }

    void setChild(TreeEntry& entry, int node, int side, int tag) {
        entry.node = node;
        entry.axis = tree.topology.axis(node);
        entry.side = side;
        entry.tag = tag;
    }
};

void Umbra_KDTraverseStack_pushChildren(TreeStack*, int, float, bool, int, int);

static bool emptyTag(unsigned value) {
    const unsigned short bits = static_cast<unsigned short>(value);
    return (bits & 0x7fff) == 0;
}
static bool leafTag(unsigned value) {
    const unsigned short bits = static_cast<unsigned short>(value);
    return (bits & 0x8000) == 0;
}
static unsigned short leftTag(unsigned bits) { return bits & 0x3fff; }
static unsigned short rightTag(unsigned bits) { return static_cast<unsigned short>(leftTag(bits) + 1); }

struct CellTreeWalk {
    void* context;
    float eye[3];
    bool direction[3], perspective;
    unsigned* active;
    SplitTreeData tree;
    const unsigned short* tags;
    int tagCapacity, tagCount;
    TreeStack stack;

    bool tagEmpty(int index) const { return emptyTag(tags[index]); }
};

static void clearBit(unsigned* words, int index) {
    words[static_cast<__int64>(index) >> 5] &= ~(1u << (index & 31));
}

int Umbra_TileTraverseTree_next(CellTreeWalk& walk, int& outNode) {
    while (walk.stack.top != -1) {
        TreeStack& stack = walk.stack;
        const int tagIndex = stack.current().tag;
        const unsigned tag = walk.tags[tagIndex];

        if (emptyTag(tag)) {
            // Clear each leaf in this subtree before resuming the outer traversal.
            const int stop = walk.stack.top - 1;
            while (walk.stack.top > stop) {
                TreeEntry& item = stack.entries[stack.top];
                const unsigned skipped = walk.tags[item.tag];
                if (leafTag(skipped)) {
                    clearBit(walk.active, item.node);
                    --stack.top;
                } else {
                    const ChildTags children = { rightTag(skipped), leftTag(skipped) };
                    stack.pushChildren(2 * Umbra_KDTree_rank(&stack.tree.topology, item.node),
                                       children.left, children.right);
                }
            }
        } else if (leafTag(tag)) {
            outNode = stack.entries[stack.top].node;
            return tagIndex;
        } else {
            const TreeEntry& entry = stack.current();
            const float split = entry.node < walk.tree.splitCount
                ? reinterpret_cast<const float*>(walk.tree.splitBase + walk.tree.splitOffset)[entry.node]
                : entry.midpoint(entry.axis);

            const int right = rightTag(tag);
            bool leftFirst = false;
            if (walk.tagEmpty(right)) {
                leftFirst = true;
            } else if (!walk.tagEmpty(leftTag(tag))) {
                const int axis = stack.current().axis;
                leftFirst = walk.perspective ? split > walk.eye[axis] : walk.direction[axis];
            }

            Umbra_KDTraverseStack_pushChildren(&stack, 3, split, leftFirst, leftTag(tag), right);
        }
    }
    return 0;
}
}   // namespace f4m_142916190

// @f4 0x142916ca0
// ?testDirection@DepthmapReader@Umbra@@QEBA_NHAEBVVector3@2@AEBVVector4@2@@Z
namespace f4m_142916cb0 {
struct UmbraVisVec3 {
	float x;
	float y;
	float z;

	const float& operator[](int i) const { return (&x)[i]; }
	inline float dot(const UmbraVisVec3& other) const { return x * other.x + y * other.y + z * other.z; }
};

struct UmbraVisPlane {
	UmbraVisVec3 normal;
	float dist;

	const float& operator[](int i) const { return (&normal.x)[i]; }
};

struct UmbraVisFace {
	int offset;
	unsigned int base;
};

struct UmbraVisEntry {
	UmbraVisFace faces[6];
	UmbraVisVec3 pos;
	int pad;
};

struct UmbraVisMap {
	UmbraVisEntry* entries;
	unsigned int* nibbles;
	unsigned short* halfFloats;
	int stride;

	bool TestPlaneVisibility(int index, const UmbraVisVec3& dir, const UmbraVisPlane& plane) const; // src: reasoned Umbra cubemap visibility test against plane
};

bool UmbraVisMap::TestPlaneVisibility(int index, const UmbraVisVec3& dir, const UmbraVisPlane& plane) const { // src: reasoned Umbra cubemap visibility test against plane
	const UmbraVisEntry& entry = entries[index];
	float z = dir.z;
	float y = dir.y;
	float x = dir.x;
	int absBits[3];
	absBits[0] = (*(const int*)&x) & 0x7fffffff;
	absBits[1] = (*(const int*)&y) & 0x7fffffff;
	absBits[2] = (*(const int*)&z) & 0x7fffffff;
	int majorAxis = (absBits[0] >= absBits[1]) ? ((absBits[0] >= absBits[2]) ? 0 : 2) : ((absBits[1] < absBits[2]) ? 2 : 1);

	int u, v, faceIdx;
	int axis1 = (1 << majorAxis) & 3;
	if (absBits[majorAxis] == 0) {
		u = 0;
		v = 0;
		faceIdx = 0;
	} else {
		// Q14: scalar _mm_set_ss wrappers and CSE'd reciprocal keep entry in r11 and dir in rbx with exact XMM allocation
		float majorAbs = (float)fabs(_mm_cvtss_f32(_mm_set_ss(dir[majorAxis])));
		faceIdx = (majorAxis * 2) | (~((*(const unsigned int*)&dir[majorAxis]) >> 31) & 1);
		u = (int)((_mm_cvtss_f32(_mm_set_ss(8.0f)) / majorAbs) * dir[axis1] + 8.0f);
		int axis2 = (1 << axis1) & 3;
		v = (int)((_mm_cvtss_f32(_mm_set_ss(8.0f)) / majorAbs) * dir[axis2] + 8.0f);
	}

	float dot = plane.normal.dot(entry.pos) + plane.dist;
	int cellIdx = ((v << 4) + u) * stride + entry.faces[faceIdx].offset;
	int bitOffset = cellIdx << 2;
	unsigned char nibble = (unsigned char)((nibbles[bitOffset >> 5] >> (bitOffset & 0x1f)) & 0xf);
	unsigned short halfVal = (halfFloats + entry.faces[faceIdx].base)[nibble];
	unsigned int val32 = ((unsigned int)halfVal) << 16;
	float threshold = *(const float*)&val32;
	return threshold > (float)fabs(dot * plane[(faceIdx >> 1) & 3]);
}
}   // namespace f4m_142916cb0

// @f4 0x142916e60
// ?transformPortal@Transformer@Umbra@@QEBAXAEAVVector4i@2@AEAUVQuad@2@AEBT__m128@@2H_NAEBT__m128i@@@Z
namespace f4m_142916e70 {
extern "C" {
extern __declspec(align(16)) const float DAT_142c66b00[4], DAT_142d51e80[4], DAT_14309b9d0[4];
extern const __m128i DAT_142c49190, DAT_142ea1ca0;
}
namespace Umbra {
class Vector4i {
  public:
    int x, y, z, w;
};
struct VQuad {
    __m128 x, y, w, extrusion;
};
class Transformer {
    __m128 matrix[4];
    __m128 clipColumns[4];

  public:
    unsigned char frustumState[0x434];
    bool mirrored;
    void transformPortal(Vector4i &rect, VQuad &quad, const __m128 &boxMin, const __m128 &boxMax,
                         int face, bool clipNear, const Vector4i &clip) const;
};
static __forceinline __m128 select(__m128 condition, __m128 yes, __m128 no) {
    return _mm_or_ps(_mm_and_ps(condition, yes), _mm_andnot_ps(condition, no));
}
static __forceinline __m128 safeReciprocal(__m128 w) {
    return _mm_rcp_ps(select(_mm_cmpeq_ps(_mm_setzero_ps(), w), _mm_set1_ps(1.0f), w));
}
static __forceinline __m128 minimumXY(__m128 x, __m128 y) {
    return _mm_min_ps(_mm_unpacklo_ps(x, y), _mm_unpackhi_ps(x, y));
}
static __forceinline __m128 maximumXY(__m128 x, __m128 y) {
    return _mm_max_ps(_mm_unpacklo_ps(x, y), _mm_unpackhi_ps(x, y));
}
struct ClipMask {
    __m128 above, below;
};
static __forceinline ClipMask clipMask(const __m128 &component, const __m128 weight,
                                       const __m128 negative) {
    ClipMask m;
    m.above = _mm_cmplt_ps(negative, component);
    m.below = _mm_cmplt_ps(component, weight);
    return m;
}
// src: REASONED Projects an extruded portal into a screen rectangle.
void Transformer::transformPortal(Vector4i &rect, VQuad &quad, const __m128 &boxMin,
                                  const __m128 &boxMax, int face, bool clipNear,
                                  const Vector4i &clip) const {
    __m128 origin =
        _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(boxMin, boxMin, 0xaa), clipColumns[2]), clipColumns[3]);
    origin = _mm_add_ps(origin, _mm_mul_ps(_mm_shuffle_ps(boxMin, boxMin, 0x55), clipColumns[1]));
    origin = _mm_add_ps(origin, _mm_mul_ps(_mm_shuffle_ps(boxMin, boxMin, 0), clipColumns[0]));
    const __m128 extent = _mm_sub_ps(boxMax, boxMin);
    const __m128 dx = _mm_mul_ps(_mm_shuffle_ps(extent, extent, 0), clipColumns[0]);
    const __m128 dy = _mm_mul_ps(_mm_shuffle_ps(extent, extent, 0x55), clipColumns[1]);
    const __m128 dz = _mm_mul_ps(_mm_shuffle_ps(extent, extent, 0xaa), clipColumns[2]);
    __m128 across, up, depth;
    switch ((face >> 1) & 3) {
    case 0:
        depth = dx;
        across = dy;
        up = dz;
        break;
    case 1:
        depth = dy;
        across = dz;
        up = dx;
        break;
    default:
        depth = dz;
        across = dx;
        up = dy;
        break;
    }
    if ((face & 1) != mirrored) {
        __m128 swap = up;
        up = across;
        across = swap;
    }
    quad.extrusion = depth;
    const __m128 right = _mm_add_ps(across, origin);
    const __m128 diagonal = _mm_add_ps(right, up);
    const __m128 top = _mm_add_ps(up, origin);
    const __m128 lowB = _mm_unpacklo_ps(right, top);
    const __m128 lowA = _mm_unpacklo_ps(origin, diagonal);
    const __m128 highB = _mm_unpackhi_ps(right, top);
    const __m128 highA = _mm_unpackhi_ps(origin, diagonal);
    const __m128 x = _mm_unpacklo_ps(lowA, lowB);
    const __m128 y = _mm_unpackhi_ps(lowA, lowB);
    const __m128 z = _mm_unpacklo_ps(highA, highB);
    const __m128 w = _mm_unpackhi_ps(highA, highB);
    const __m128 farX = _mm_add_ps(_mm_shuffle_ps(depth, depth, 0), x);
    const __m128 farY = _mm_add_ps(_mm_shuffle_ps(depth, depth, 0x55), y);
    const __m128 farZ = _mm_add_ps(_mm_shuffle_ps(depth, depth, 0xaa), z);
    const __m128 farW = _mm_add_ps(_mm_shuffle_ps(depth, depth, 0xff), w);
    quad.x = x;
    quad.y = y;
    quad.w = w;
    const __m128 invW = safeReciprocal(w);
    const __m128 nearScreenX = _mm_mul_ps(invW, x);
    const __m128 nearScreenY = _mm_mul_ps(invW, y);
    const __m128 invFarW = safeReciprocal(farW);
    const __m128 farScreenX = _mm_mul_ps(invFarW, farX);
    const __m128 farScreenY = _mm_mul_ps(invFarW, farY);
    const __m128 visible = _mm_or_ps(_mm_cmple_ps(z, w), _mm_cmple_ps(farZ, farW));

    if (!_mm_movemask_ps(_mm_and_ps(visible, _mm_cmple_ps(_mm_setzero_ps(), _mm_max_ps(w, farW))))) {
        const Vector4i empty = {};
        rect = empty;
        return;
    }
    __m128 limits;
    // A corner ray that crosses the near plane can cover either edge of the viewport.
    if (clipNear && _mm_movemask_ps(_mm_cmplt_ps(_mm_min_ps(w, farW), _mm_setzero_ps()))) {
        const __m128 &negativeW = _mm_xor_ps(_mm_castsi128_ps(_mm_load_si128(&DAT_142c49190)), w);
        const ClipMask nearXMask = clipMask(x, w, negativeW);
        const ClipMask nearYMask = clipMask(y, w, negativeW);
        const __m128 &negativeFarW = _mm_xor_ps(_mm_castsi128_ps(_mm_load_si128(&DAT_142c49190)), farW);
        const ClipMask farXMask = clipMask(farX, farW, negativeFarW);
        const ClipMask farYMask = clipMask(farY, farW, negativeFarW);
        const __m128 nearXInside = _mm_and_ps(nearXMask.above, nearXMask.below);
        const __m128 nearYInside = _mm_and_ps(nearYMask.above, nearYMask.below);
        const __m128 farXInside = _mm_and_ps(farXMask.above, farXMask.below);
        const __m128 farYInside = _mm_and_ps(farYMask.above, farYMask.below);
        const __m128 nearXMin =
            select(nearXMask.above, select(nearXInside, nearScreenX, _mm_set1_ps(1.0f)),
                   _mm_load_ps(DAT_142c66b00));
        const __m128 nearYMin =
            select(nearYMask.above, select(nearYInside, nearScreenY, _mm_set1_ps(1.0f)),
                   _mm_load_ps(DAT_142c66b00));
        const __m128 farXMin = select(farXMask.above, select(farXInside, farScreenX, _mm_set1_ps(1.0f)),
                                      _mm_load_ps(DAT_142c66b00));
        const __m128 farYMin = select(farYMask.above, select(farYInside, farScreenY, _mm_set1_ps(1.0f)),
                                      _mm_load_ps(DAT_142c66b00));
        const __m128 nearXMax =
            select(nearXMask.below, select(nearXInside, nearScreenX, _mm_load_ps(DAT_142c66b00)),
                   _mm_set1_ps(1.0f));
        const __m128 nearYMax =
            select(nearYMask.below, select(nearYInside, nearScreenY, _mm_load_ps(DAT_142c66b00)),
                   _mm_set1_ps(1.0f));
        const __m128 farXMax =
            select(farXMask.below, select(farXInside, farScreenX, _mm_load_ps(DAT_142c66b00)),
                   _mm_set1_ps(1.0f));
        const __m128 farYMax =
            select(farYMask.below, select(farYInside, farScreenY, _mm_load_ps(DAT_142c66b00)),
                   _mm_set1_ps(1.0f));
        __m128 upper = maximumXY(_mm_max_ps(nearXMax, farXMax), _mm_max_ps(nearYMax, farYMax));
        upper = _mm_max_ps(upper, _mm_movehl_ps(upper, upper));
        __m128 lower = minimumXY(_mm_min_ps(nearXMin, farXMin), _mm_min_ps(nearYMin, farYMin));
        lower = _mm_min_ps(lower, _mm_movehl_ps(lower, lower));
        limits = _mm_movelh_ps(lower, upper);
    } else {
        __m128 lower =
            minimumXY(_mm_min_ps(nearScreenX, farScreenX), _mm_min_ps(nearScreenY, farScreenY));
        lower = _mm_min_ps(lower, _mm_movehl_ps(lower, lower));
        __m128 upper =
            maximumXY(_mm_max_ps(nearScreenX, farScreenX), _mm_max_ps(nearScreenY, farScreenY));
        upper = _mm_max_ps(upper, _mm_movehl_ps(upper, upper));
        limits = _mm_movelh_ps(lower, upper);
    }
    const __m128i &bounds = _mm_load_si128(reinterpret_cast<const __m128i *>(&clip));
    const __m128i screen = _mm_cvttps_epi32(
        _mm_add_ps(_mm_mul_ps(_mm_load_ps(DAT_142d51e80), limits), _mm_load_ps(DAT_14309b9d0)));
    const __m128i &leftTop = _mm_set_epi32(0, 0, -1, -1);
    const __m128i greater = _mm_cmpgt_epi32(screen, bounds);
    const __m128i smaller =
        _mm_or_si128(_mm_and_si128(greater, _mm_load_si128(reinterpret_cast<const __m128i *>(&clip))),
                     _mm_andnot_si128(greater, screen));
    const __m128i larger = _mm_or_si128(
        _mm_and_si128(greater, screen),
        _mm_andnot_si128(greater, _mm_load_si128(reinterpret_cast<const __m128i *>(&clip))));
    _mm_store_si128(reinterpret_cast<__m128i *>(&rect),
                    _mm_castps_si128(_mm_or_ps(
                        _mm_andnot_ps(_mm_castsi128_ps(leftTop), _mm_castsi128_ps(smaller)),
                        _mm_and_ps(_mm_castsi128_ps(DAT_142ea1ca0), _mm_castsi128_ps(larger)))));
}
} // namespace Umbra
}   // namespace f4m_142916e70

// @f4 0x142918850
// ?updateMaxZ@DepthBuffer@Umbra@@QEAAMM@Z
namespace f4m_1429187e0 {
// Reads count bits starting at bit position pos from a little-endian array of 32-bit words.
uint32_t Umbra_DepthBuffer_updateMaxZ(const uint32_t* words, int pos, uint32_t count)
{
    uint32_t index = pos >> 5;
    uint32_t shift = pos & 31;
    uint32_t low = words[index] >> shift;
    uint32_t high = words[index + 1] << (32 - shift);
    uint32_t highMask = ~((1u << (31 - shift)) - 1);
    return ((high & highMask) | low) & ((1u << count) - 1);
}
}   // namespace f4m_1429187e0
