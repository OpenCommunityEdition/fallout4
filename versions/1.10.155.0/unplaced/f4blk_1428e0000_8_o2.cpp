#include "f4_common.h"
#include <emmintrin.h>
#include <stddef.h>
#include <stdint.h>
#include <assert.h>
#include <string.h>


// 1.10.163: 0x1428e87f0
namespace f4m_1428e87f0 {
struct Inner_1428e87f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    int32_t capacity;      
};

struct Outer_1428e87f0
{
    Inner_1428e87f0* inner;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t count;        
};

struct Result_1428e87f0
{
    Inner_1428e87f0* inner;
    Outer_1428e87f0* outer;
    uint32_t count;
};

bool FUN_1428f38f0(void* allocator, int32_t newCapacity);

void FUN_1428e87f0(Outer_1428e87f0* outer, Result_1428e87f0* result)
{
    uint32_t count = outer->count;
    Inner_1428e87f0* inner = outer->inner;
    int32_t oldCapacity = inner->capacity;
    uint32_t newCount = count + 1;
    int32_t required = (int32_t)(newCount + 1);

    if (oldCapacity < required)
    {
        if (!FUN_1428f38f0(&inner->unk08, required))
        {
            inner = 0;
        }
        else
        {
            int32_t grown = inner->capacity;
            int32_t added = grown - oldCapacity;
            memset((char*)inner->unk10 + (int64_t)oldCapacity * 8, 0, (size_t)added * 4);
        }
    }

    result->inner = inner;
    result->count = newCount;
    result->outer = outer;
}
}   // namespace f4m_1428e87f0

// 1.10.163: 0x1428e8880
namespace f4m_1428e8880 {
namespace Umbra {

class Allocator;

template <class T>
class Array {
public:
    Allocator* m_allocator;
    T* m_data;
    int32_t m_capacity;
    int32_t m_size;

    bool resize(int32_t newSize);
    int32_t size() const { return m_size; }
    T& operator[](int32_t i) { return m_data[i]; }
    const T& operator[](int32_t i) const { return m_data[i]; }
};

template <class Alloc>
class RuntimeSpatialSubdivision {
public:
    struct Node {
        uint32_t header;
        uint32_t link;
    };

    struct KDSplit {
        uint32_t header;
        uint32_t plane;
    };

    class NodeIterator {
    public:
        RuntimeSpatialSubdivision* m_sd;
        const NodeIterator* m_parent;
        int32_t m_index;

        NodeIterator() : m_sd(0), m_parent(0), m_index(0) {}

        NodeIterator(RuntimeSpatialSubdivision* sd, const NodeIterator* parent, int32_t index)
            : m_sd(sd), m_parent(parent), m_index(index)
        {
            int32_t oldSize = sd->m_nodes.size();
            if (oldSize < index + 1) {
                if (!sd->m_nodes.resize(index + 1)) {
                    m_sd = 0;
                    return;
                }
                memset(&sd->m_nodes[oldSize], 0, (sd->m_nodes.size() - oldSize) * sizeof(uint32_t));
            }
        }

        NodeIterator& operator=(const NodeIterator& other)
        {
            m_sd = other.m_sd;
            m_parent = other.m_parent;
            m_index = other.m_index;
            return *this;
        }

        bool isInlineSplit() const { return (m_sd->m_nodes[m_index].header & 3) == 1; }
        uint32_t getInlineLeftSubtreeSize() const { return m_sd->m_nodes[m_index].header >> 4; }

        const KDSplit& getKDSplit() const
        {
            assert(!isInlineSplit());
            return m_sd->m_splits[m_sd->m_nodes[m_index].header >> 2];
        }

        void getRightChild(NodeIterator& out) const;
    };

    Alloc* m_allocator;
    Array<Node> m_nodes;
    Array<KDSplit> m_splits;
    int32_t m_maxNode;
};

// src: reasoned
template <class Alloc>
void RuntimeSpatialSubdivision<Alloc>::NodeIterator::getRightChild(NodeIterator& out) const
{
    int32_t idx = m_index;
    if (isInlineSplit())
        out = NodeIterator(m_sd, this, idx + 1 + getInlineLeftSubtreeSize());
    else
        out = NodeIterator(m_sd, this, idx + 1 + (getKDSplit().header >> 2));
}

template void RuntimeSpatialSubdivision<Allocator>::NodeIterator::getRightChild(NodeIterator&) const;

} // namespace Umbra
}   // namespace f4m_1428e8880

// 1.10.163: 0x1428e8940
namespace f4m_1428e8940 {
namespace Umbra {

typedef unsigned int UINT32;

class Allocator;

template<class T> inline const T& maximum(const T& a, const T& b) { return a >= b ? a : b; }

template <class T>
class Array {
public:
    bool resize(int count);

    T& operator[](int index) { return data[index]; }
    const T& operator[](int index) const { return data[index]; }
    int getSize() const { return size; }
    T* getPtr() const { return data; }

    Allocator* allocator;
    T* data;
    int capacity;
    int size;
};

class Vector3 {
public:
    Vector3() {}
    Vector3(const Vector3& other) {
        xyz[0] = other.xyz[0];
        xyz[1] = other.xyz[1];
        xyz[2] = other.xyz[2];
    }
    float& operator[](int axis) { return xyz[axis]; }
    const float& operator[](int axis) const { return xyz[axis]; }
    float xyz[3];
};

struct AABB {
    Vector3 min;
    Vector3 max;
    void setMax(int axis, float value) { max[axis] = value; }
    void setMin(int axis, float value) { min[axis] = value; }
};

template<class Alloc>
class RuntimeSpatialSubdivision {
public:
    enum NodeType {
        KD_SPLIT = 0,
        MEDIAN_SPLIT = 1,
        LEAF = 2
    };

    struct KDSplit {
        UINT32 axis : 2;
        UINT32 leftSize : 30;
        float splitPos;
    };

    struct Node {
        UINT32 data;
        int value;
    };

    NodeType getType(int idx) const { return (NodeType)(nodes[idx].data & 3); }
    bool isKDSplit(int idx) const { return getType(idx) == KD_SPLIT; }
    bool isMedianSplit(int idx) const { return getType(idx) == MEDIAN_SPLIT; }
    int getKDSplitLeftSize(int idx) const { return (int)(splits[nodes[idx].data >> 2].leftSize); }
    int getMedianSplitLeftSize(int idx) const { return (int)(nodes[idx].data >> 4); }

    struct Constructor {
    private:
        Constructor(RuntimeSpatialSubdivision& s, Constructor* p, int i)
            : tree(&s), parent(p), index(i)
        {
            if (s.nodes.getSize() < i + 1) {
                int size = s.nodes.getSize();
                if (!s.nodes.resize(i + 1)) {
                    this->tree = 0;
                    return;
                }
                memset(s.nodes.getPtr() + size, 0, (s.nodes.getSize() - size) * sizeof(unsigned int));
            }
        }
        Constructor(const Constructor&);
        Constructor& operator=(const Constructor& other) {
            tree = other.tree;
            parent = other.parent;
            index = other.index;
            return *this;
        }
    public:
        Constructor() : tree(0), parent(0), index(0) {}
        ~Constructor() {}
        bool isOk() { return tree != NULL; }
        void medianSplit(int axis) {
            tree->nodes[index].data = MEDIAN_SPLIT | (axis << 2);
            tree->lastNode = maximum(index, tree->lastNode);
        }
        bool FUN_1428ede90(int axis, float position);
        void FUN_1428ea2a0();
        void innerValue(int value) { tree->nodes[index].value = value; }
        void constructLeft(Constructor& c) {
            c = Constructor(*tree, this, index + 1);
        }
        void constructRight(Constructor& c) {
            if (tree->isMedianSplit(index))
                c = Constructor(*tree, this, index + 1 + tree->getMedianSplitLeftSize(index));
            else
                c = Constructor(*tree, this, index + 1 + tree->getKDSplitLeftSize(index));
        }

        RuntimeSpatialSubdivision* tree;
        Constructor* parent;
        int index;
        int parentAxis;
    };

    Alloc* allocator;
    Array<Node> nodes;
    Array<KDSplit> splits;
    int lastNode;
};

class ImpTome;

class DataArray {
public:
    const void* base;
    unsigned int offset;
    int elementSize;
    int count;
};

class KDTree {
public:
    int numNodes;
    const unsigned int* nodes;
    const unsigned int* lookup;
    DataArray splits;
};

class RuntimeTomeGenerator {
    typedef RuntimeSpatialSubdivision<Allocator>::Constructor Constructor;

public:
    bool constructSubtrees(int* inputNodes, int n, Constructor& c, const AABB& bounds,
                           int axis, float splitPos, bool isMedian, UINT32 exitPortalMask);

private:
    int FUN_1428f4b80(int axis, float position, int* indices, int count);
    bool constructTopLevel(Constructor& node, const AABB& bounds, int* indices, int count, unsigned int faces);

    enum ErrorCode { OK = 0, OUT_OF_MEMORY = 1 };

    struct GeneratorTile;
    struct EmptyTile;
    struct ExternalPortal;

    Allocator* allocator;
    Allocator* temporaryAllocator;
    DataArray input;
    void* output;
    size_t outputSize;
    DataArray generatedData;
    unsigned int flags;
    const ImpTome** tomes;
    int tomeCount;
    Array<GeneratorTile> tiles;
    AABB requestedBounds;
    AABB totalBounds;
    Array<int> tileIndices;
    Array<int> tileMap;
    Array<EmptyTile> emptyTiles;
    Array<ExternalPortal> externalPortals;
    int numCells;
    bool hasEmptyTiles;
    KDTree emptyTree;
    unsigned char generationWorkspace[288];
    ErrorCode error;
};

// src: reasoned from Umbra 3 SDK RuntimeTomeGenerator::constructSubtrees
bool RuntimeTomeGenerator::constructSubtrees(int* inputNodes, int n, Constructor& c, const AABB& bounds,
                                             int axis, float splitPos, bool isMedian, UINT32 exitPortalMask)
{
    if (!c.isOk()) {
        error = OUT_OF_MEMORY;
        return false;
    }

    int nLeft = FUN_1428f4b80(axis, splitPos, inputNodes, n);

    if (isMedian)
        c.medianSplit(axis);
    else
    if (!c.FUN_1428ede90(axis, splitPos)) {
        error = OUT_OF_MEMORY;
        return false;
    }

    c.innerValue(-1);

    AABB boundsLeft(bounds);
    AABB boundsRight(bounds);
    boundsLeft.setMax(axis, splitPos);
    boundsRight.setMin(axis, splitPos);

    int leftMask = exitPortalMask & ~(1 << (axis * 2 + 1));
    int rightMask = exitPortalMask & ~(1 << (axis * 2));

    Constructor c2;
    c.constructLeft(c2);
    if (!constructTopLevel(c2, boundsLeft, inputNodes, nLeft, leftMask))
        return false;

    c.constructRight(c2);
    if (!constructTopLevel(c2, boundsRight, inputNodes + nLeft, n - nLeft, rightMask))
        return false;

    c.FUN_1428ea2a0();
    return true;
}

} // namespace Umbra
}   // namespace f4m_1428e8940

// 1.10.163: 0x1428e8c40
namespace f4m_1428e8c40 {
namespace Umbra
{
    class Allocator // src: PDB 1.10.155
    {
    public:
        virtual ~Allocator();
        virtual void* allocate(unsigned __int64 size, const char* name) = 0;
        virtual void deallocate(void* ptr) = 0;
    };

    struct Vector3
    {
        float x, y, z;
        Vector3 operator-(const Vector3& v) const
        {
            Vector3 r;
            r.x = x - v.x;
            r.y = y - v.y;
            r.z = z - v.z;
            return r;
        }
        float length2() const { return x * x + y * y + z * z; }
    };
    struct AABB // src: PDB 1.10.155
    {
        float minimum[3];
        float maximum[3];
        Vector3 extent() const
        {
            Vector3 r;
            r.x = maximum[0] - minimum[0];
            r.y = maximum[1] - minimum[1];
            r.z = maximum[2] - minimum[2];
            return r;
        }
    };

    struct ConstructorEntry // src: PDB 1.10.155
    {
        int first;
        int second;
    };

    struct ConstructorData // src: PDB 1.10.155
    {
        uint8_t unknown000[0x10];
        ConstructorEntry* entries;
        uint8_t unknown018[0x20];
        int highest;
    };

    template <class TAllocator>
    class RuntimeSpatialSubdivision // src: PDB 1.10.155
    {
    public:
        struct Constructor
        {
            ConstructorData* data;
            uint8_t unknown008[8];
            int index;
        };
    };

    class KDTree // src: PDB 1.10.155
    {
    };

    class GeneratorTree : public KDTree // src: PDB 1.10.155
    {
    public:
        uint8_t unknown000[0x54];
        float values[6];
        uint8_t unknown06c[0x4];
    };

    struct NodeRecord // src: PDB 1.10.155
    {
        uint8_t unknown000[0x14];
        AABB bounds;
    };
}

struct BoundsRecord // src: PDB 1.10.155
{
    Umbra::AABB bounds;
    int parent;
    unsigned int level;
    void* next;
    void* previous;
};

struct BoundsRecordArray // src: PDB 1.10.155
{
    void* allocator;
    BoundsRecord* data;
    int capacity;
    int size;

    bool pushBack(BoundsRecord& record);
};

template <class T>
inline const T& max2(const T& a, const T& b)
{
    return a >= b ? a : b;
}

namespace Umbra
{
    void FUN_1428ea2a0(RuntimeSpatialSubdivision<Allocator>::Constructor* constructor);

    class RuntimeTomeGenerator // src: PDB 1.10.155 0x1428e8c40
    {
    private:
        bool constructTopLevel(RuntimeSpatialSubdivision<Allocator>::Constructor& constructor, const AABB& bounds, int* pIndex, int mode, unsigned int level);
        bool FUN_1428e8940(int* pIndex, int mode, RuntimeSpatialSubdivision<Allocator>::Constructor& constructor, const AABB& bounds, int axis, float split, bool useSplit, unsigned int level);
        GeneratorTree FUN_1428ec810(int index);
        bool FUN_1428e83e0(RuntimeSpatialSubdivision<Allocator>::Constructor& constructor, int index, KDTree& tree, int zero, const AABB& bounds, int minusOne, unsigned int sixtyThree, unsigned int level);
    public:
        bool selectSplit(const int* pIndex, int mode, const AABB& bounds, int axis, float& split, bool& useSplit);

    public:
        uint8_t unknown000[0x58];
        NodeRecord** records;
        uint8_t unknown060[0x1c];
        int seed;
        uint8_t unknown080[0x60];
        BoundsRecordArray boundsRecords;
        uint8_t unknown0f8[0x170];
        int failed;
    };
}

bool Umbra::RuntimeTomeGenerator::constructTopLevel(RuntimeSpatialSubdivision<Allocator>::Constructor& constructor, const AABB& bounds, int* pIndex, int mode, unsigned int level)
{
    if (constructor.data == 0)
    {
        failed = 1;
        return false;
    }

    if (mode == 0)
    {
        BoundsRecord record;
        record.bounds.minimum[0] = bounds.minimum[0];
        record.bounds.minimum[1] = bounds.minimum[1];
        record.bounds.minimum[2] = bounds.minimum[2];
        record.parent = -1;
        record.level = level;
        record.next = 0;
        record.previous = 0;
        record.bounds.maximum[0] = bounds.maximum[0];
        record.bounds.maximum[1] = bounds.maximum[1];
        record.bounds.maximum[2] = bounds.maximum[2];
        boundsRecords.pushBack(record);

        int value = seed + boundsRecords.size - 1;
        constructor.data->entries[constructor.index].first = value * 4 | 2;
        constructor.data->highest = max2(constructor.index, constructor.data->highest);
        constructor.data->entries[constructor.index].second = value;
        FUN_1428ea2a0(&constructor);
        return true;
    }

    if (mode == 1)
    {
        const NodeRecord* node = records[*pIndex];
        AABB other = node->bounds;
        Vector3 gap = bounds.extent() - other.extent();
        float gapX = gap.x, gapY = gap.y, gapZ = gap.z;
        if (gap.length2() > 0.0f)
        {
            int axis;
            if (gapX >= gapY)
                axis = gapX >= gapZ ? 0 : 2;
            else
                axis = gapY >= gapZ ? 1 : 2;
            float split = bounds.maximum[axis] > other.maximum[axis] ? other.maximum[axis] : other.minimum[axis];
            return FUN_1428e8940(pIndex, 1, constructor, bounds, axis, split, false, level) ? true : false;
        }

        GeneratorTree tree = FUN_1428ec810(*pIndex);
        return FUN_1428e83e0(constructor, *pIndex, tree, 0, bounds, -1, 63, level) ? true : false;
    }

    int attempt = 0;
    int axis = 0;
    for (int i = 0; i < 3; ++i)
    {
        if (bounds.maximum[i] - bounds.minimum[i] >= bounds.maximum[axis] - bounds.minimum[axis])
            axis = i;
    }

    for (; attempt < 3; ++attempt)
    {
        int candidateAxis = (axis + attempt) % 3;
        bool useSplit = true;
        float split = 0.0f;
        if (selectSplit(pIndex, mode, bounds, candidateAxis, split, useSplit) &&
            FUN_1428e8940(pIndex, mode, constructor, bounds, candidateAxis, split, useSplit, level))
            return true;
    }
    return false;
}
}   // namespace f4m_1428e8c40
