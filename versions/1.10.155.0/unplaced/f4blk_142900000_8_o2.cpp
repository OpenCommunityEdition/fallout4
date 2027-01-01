#include "f4_common.h"
#include <float.h>
#include <xmmintrin.h>


// 1.10.163: 0x1429088a0
namespace f4m_1429088a0 {

namespace Umbra {

class Vector3 {
public:
    float x, y, z;
};

class Vector4 {
public:
    Vector4(const Vector3& v) : x(v.x), y(v.y), z(v.z), w(1.f) {}
    float x, y, z, w;
};

inline __m128 loadPoint(const Vector3& v)
{
    __declspec(align(16)) Vector4 point(v);
    return _mm_load_ps(&point.x);
}

class AABB {
public:
    Vector3 min, max;
};

class Vector4i {
public:
    int x, y, z, w;
};

struct PortalNode {
    int tileIndex;
    int cellIndex;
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

    void prefetch(int index) const
    {
        const uintptr_t address = reinterpret_cast<uintptr_t>(data) + index * elementSize;
        _mm_prefetch(reinterpret_cast<const char*>(address), _MM_HINT_T0);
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

class ImpTome;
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

class QueryContext {
public:
    void mapTile(MappedTile& tile, int index);
};

class Portal;
class PackedRunIterator {
public:
    const unsigned int* data;
    int remainingBits;
    int firstBit;
    int indexBits;
    int runBits;
    int remaining;
    int currentIndex;
    int currentRun;
    bool wide;
};

class CellGraphTraversal {
public:
    void prefetchNode(const PortalNode& node);

private:
    QueryContext* context;
    Vector3 position;
    AABB bounds;
    __m128 minPoint, maxPoint;
    __declspec(align(16)) float origin[3][4];
    __declspec(align(16)) float scaleFactors[3][4];
    ArrayMapper cellStarts;
    ArrayMapper cells;
    ArrayMapper externalCells;
    PortalNode currentCell;
    const Portal* portals;
    int portalCount;
    DataArray externalPortals;
    bool readingExternalPortals;
    PackedRunIterator objects;
    unsigned int* visited;
    int currentTile;
    MappedTile mapped;
    Vector4i localPosition;
    float portalExpansion;
};

// src: reasoned from QueryContext::mapTile and the two node array prefetches
void CellGraphTraversal::prefetchNode(const PortalNode& node)
{
    if (currentTile != node.tileIndex) {
        context->mapTile(mapped, node.tileIndex);
        currentTile = node.tileIndex;
        cells.setData(mapped.tile->getCells());
        externalCells.setData(mapped.getExternalCells());

        bounds = mapped.tile->bounds;
        // Broadcast the per-axis scale and origin for decoding 16-bit cell bounds.
        __m128 lo = loadPoint(bounds.min);
        __m128 hi = loadPoint(bounds.max);
        __m128 scale = _mm_mul_ps(_mm_sub_ps(hi, lo), _mm_set1_ps(1.f / 65535.f));

        _mm_store_ps(scaleFactors[0], _mm_shuffle_ps(scale, scale, _MM_SHUFFLE(0, 0, 0, 0)));
        _mm_store_ps(scaleFactors[1], _mm_shuffle_ps(scale, scale, _MM_SHUFFLE(1, 1, 1, 1)));
        _mm_store_ps(scaleFactors[2], _mm_shuffle_ps(scale, scale, _MM_SHUFFLE(2, 2, 2, 2)));
        _mm_store_ps(origin[0], _mm_shuffle_ps(lo, lo, _MM_SHUFFLE(0, 0, 0, 0)));
        _mm_store_ps(origin[1], _mm_shuffle_ps(lo, lo, _MM_SHUFFLE(1, 1, 1, 1)));
        _mm_store_ps(origin[2], _mm_shuffle_ps(lo, lo, _MM_SHUFFLE(2, 2, 2, 2)));

        // Express the query position in the same local coordinate system.
        localPosition.x = int((65535.f / (bounds.max.x - bounds.min.x)) * (position.x - bounds.min.x));
        localPosition.y = int((65535.f / (bounds.max.y - bounds.min.y)) * (position.y - bounds.min.y));
        localPosition.z = int((65535.f / (bounds.max.z - bounds.min.z)) * (position.z - bounds.min.z));

        __declspec(align(16)) Vector4 minVector(bounds.min);
        __declspec(align(16)) Vector4 maxVector(bounds.max);
        minPoint = _mm_load_ps(&minVector.x);
        maxPoint = _mm_load_ps(&maxVector.x);
        portalExpansion = mapped.tile->portalExpansion;
    }

    cells.prefetch(node.cellIndex);
    externalCells.prefetch(node.cellIndex);
}
}
}   // namespace f4m_1429088a0
