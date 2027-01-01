#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>
#include <stddef.h>
#include <stdint.h>


// 1.10.163: 0x142906d60
namespace f4m_142906d60 {
// Reduces two vector pairs to scalar minima and maxima, packed as {min_ab, min_cd, max_ab, max_cd}.
__m128 ReducePackedPairExtrema(const __m128* a, const __m128* b, const __m128* c, const __m128* d) // src: reasoned
{
    __m128 minCD = _mm_min_ps(c[0], d[0]);
    __m128 minAB = _mm_min_ps(a[0], b[0]);
    __m128 limits = _mm_min_ps(_mm_unpacklo_ps(minAB, minCD), _mm_unpackhi_ps(minAB, minCD));
    limits = _mm_min_ps(limits, _mm_movehl_ps(limits, limits));

    __m128 maxAB = _mm_max_ps(a[0], b[0]);
    __m128 maxCD = _mm_max_ps(c[0], d[0]);
    __m128 extents = _mm_max_ps(_mm_unpacklo_ps(maxAB, maxCD), _mm_unpackhi_ps(maxAB, maxCD));
    extents = _mm_max_ps(extents, _mm_movehl_ps(extents, extents));

    return _mm_movelh_ps(limits, extents);
}
}   // namespace f4m_142906d60

// 1.10.163: 0x142906dd0
#pragma push_macro("UMBRA_BITVECTOR_DWORDS")
#pragma push_macro("UMBRA_BIT_DWORD")
#pragma push_macro("UMBRA_BIT_MASK")
#pragma push_macro("UMBRA_PREFETCH")
namespace f4m_142906dd0 {
#define UMBRA_BITVECTOR_DWORDS(x) (((x) + 31) >> 5)
#define UMBRA_BIT_DWORD(idx) ((idx) >> 5)
#define UMBRA_BIT_MASK(idx) (1u << ((idx) & 31))
#define UMBRA_PREFETCH(ptr) _mm_prefetch((const char*)(ptr), _MM_HINT_T0)

typedef unsigned int UINT32;
typedef unsigned char UINT8;
typedef unsigned long long UINTPTR;

namespace Umbra {

struct PortalNode {
    int slot;
    int local;
    int global;
    PortalNode(int s, int l, int g) : slot(s), local(l), global(g) {}
    PortalNode() : slot(-1) {}
};

struct PackedAABB { UINT32 x, y, z; };

class CellNode {
public:
    int getPortalIndex() const { return portalIdx; }
    int getPortalCount() const { return portalCount; }
    int getObjectIndex() const { return objIdx; }
    int getObjectCount() const { return objCount; }
private:
    UINT32 portalIdx;
    UINT32 portalCount;
    UINT32 objIdx;
    UINT32 objCount;
    UINT32 clusterIndex;
    UINT32 clusterCount;
    PackedAABB bounds;
};

class ExtCellNode {
public:
    ExtCellNode() : portalIdx(0), portalCount(0) {}
    int getPortalIndex() const { return portalIdx; }
    int getPortalCount() const { return portalCount; }
private:
    UINT32 portalIdx;
    UINT32 portalCount;
};

class DataPtr {
public:
    DataPtr() : m_offset(0) {}
    DataPtr(UINT32 ofs) : m_offset(ofs) {}
    bool operator!() const { return m_offset == 0; }
    UINT32 getOffset() const { return m_offset; }
    void* getAddr(void* base) const { return !m_offset ? 0 : (UINT8*)base + m_offset; }
    const void* getAddr(const void* base) const { return !m_offset ? 0 : (const UINT8*)base + m_offset; }
    const void* getAddrNoCheck(const void* base) const { return (const UINT8*)base + m_offset; }
private:
    UINT32 m_offset;
};

class DataArray {
public:
    DataArray() : m_base(0), m_ofs(), m_elemSize(0), m_count(0) {}
    DataArray(const void* base, DataPtr ofs, int elemSize, int count)
        : m_base(base), m_ofs(ofs), m_elemSize(elemSize), m_count(count) {}
    bool operator!() const { return !m_ofs; }
    int getCount() const { return m_count; }
    const void* m_base;
    DataPtr m_ofs;
    int m_elemSize;
    int m_count;
};

struct Portal { UINT32 words[4]; };

class ArrayMapper {
public:
    template<class T> void get(T& elem, int idx) {
        elem = *((const T*)(m_mem + ptrdiff_t(idx) * m_elemSize));
    }
    int getCount() const { return m_count; }
    void* m_stack;
    UINT8* m_mem;
    UINTPTR m_remote;
    char m_tag[16];
    int m_elemSize;
    int m_elemsPerSlice;
    int m_curSlice;
    int m_count;
};

class ImpTome {
public:
    const void* getBase() const { return this; }
    int getObjectListElemWidth() const { return (int)((m_listWidths) & ((1 << 5) - 1)); }
    int getObjectListCountWidth() const { return (int)((m_listWidths >> 5) & ((1 << 5) - 1)); }
    int getObjectListTotalWidth() const { return getObjectListElemWidth() + getObjectListCountWidth(); }
    DataArray getObjectLists() const {
        return DataArray(getBase(), m_objectLists, sizeof(UINT32), UMBRA_BITVECTOR_DWORDS(m_objectListSize * getObjectListTotalWidth()));
    }
    char header[0x54];
    UINT32 m_listWidths;
    DataPtr m_objectLists;
    int m_objectListSize;
};

class ImpTile {
public:
    const void* getBase() const { return this; }
    DataArray getPortals(const CellNode& node) const {
        return DataArray(getBase(), DataPtr(m_portals.getOffset() + node.getPortalIndex() * sizeof(Portal)),
            sizeof(Portal), node.getPortalCount());
    }
    char header[0x3c];
    DataPtr m_portals;
};

class ExtTile {
public:
    bool hasExtCells() const { return !!m_extCells; }
    DataArray getExtPortals(const void* base, const ExtCellNode& node) const {
        return DataArray(base, DataPtr(m_extPortals.getOffset() + node.getPortalIndex() * sizeof(Portal)),
            sizeof(Portal), node.getPortalCount());
    }
    char header[8];
    DataPtr m_extCells;
    DataPtr m_extPortals;
};

class MappedTome {
public:
    const ImpTome* getTome() const { return m_tome; }
    const void* getBase() const { return m_base; }
    MappedTome() : m_idx(-1), m_ctx(0), m_tome(0), m_base(0), m_clusterStart(0), m_clusterPortalStart(0), m_numClusterPortals(0) {}
    int m_idx;
    const void* m_ctx;
    const ImpTome* m_tome;
    const void* m_base;
    int m_clusterStart;
    int m_clusterPortalStart;
    int m_numClusterPortals;
};

class MappedTile {
public:
    const ImpTile* getTile() const { return m_tile; }
    const ExtTile* getExtTile() const { return m_extTile; }
    const MappedTome& getMappedTome() const { return m_mappedTome; }
    bool hasExternalPortals() const { return m_extTile && m_extTile->hasExtCells(); }
    DataArray getExtPortals(const ExtCellNode& node) const {
        if (!m_extTile)
            return DataArray();
        return m_extTile->getExtPortals(m_mappedTome.getBase(), node);
    }
    MappedTile() : m_tile(0), m_extTile(0), m_localSlot(0) {}
    MappedTome m_mappedTome;
    const ImpTile* m_tile;
    const ExtTile* m_extTile;
    int m_localSlot;
};

class ArrayIteratorPortal {
public:
    int setArray(const DataArray& arr) {
        UINTPTR addr = (UINTPTR)arr.m_ofs.getAddr(arr.m_base);
        m_left = 0;
        m_left = addr ? arr.m_count : 0;
        m_cur = (const Portal*)addr;
        UMBRA_PREFETCH(m_cur);
        return m_left;
    }
    int hasMore() const { return m_left; }
    const Portal* m_cur;
    int m_left;
};

class PortalIteratorT {
public:
    int init(const MappedTile& tile, CellNode& node, ExtCellNode* extNode) {
        m_extPortals.m_count = 0;
        m_isExternal = false;
        if (extNode && tile.hasExternalPortals()) {
            m_extPortals = tile.getExtPortals(*extNode);
        }
        m_iter.setArray(tile.getTile()->getPortals(node));
        return hasMore();
    }
    int hasMore() const { return m_iter.hasMore() + m_extPortals.getCount(); }
    ArrayIteratorPortal m_iter;
    DataArray m_extPortals;
    bool m_isExternal;
};

class BitStreamReader {
public:
    int setArray(const DataArray& arr, int bitofs, int bitcount) {
        if (!bitcount)
            return 0;
        m_buffer = (const UINT32*)arr.m_ofs.getAddrNoCheck(arr.m_base);
        m_left = bitcount;
        m_curPos = bitofs;
        return bitcount;
    }
    const UINT32* m_buffer;
    int m_left;
    int m_curPos;
};

class RangeIterator {
public:
    int setArray(const DataArray& arr, int bitwidthElem, int bitwidthCount, int ofs, int count) {
        int width = bitwidthElem + bitwidthCount;
        m_reader.setArray(arr, width * ofs, arr.m_count * 32 - width * ofs);
        m_isWide        = (bitwidthElem + bitwidthCount) > 31;
        m_bitwidthElem  = bitwidthElem;
        m_bitwidthCount = bitwidthCount;
        m_left          = count;
        m_count         = 0;
        return count;
    }
    BitStreamReader m_reader;
    int m_bitwidthElem;
    int m_bitwidthCount;
    int m_left;
    int m_value;
    int m_count;
    bool m_isWide;
};

class CellGraphTraversal {
public:
    bool enterNode(const PortalNode& node);
    char head[0xe8];
    ArrayMapper m_cellNodeMap;
    ArrayMapper m_extCellNodeMap;
    char pad1[8];
    PortalIteratorT m_portalIter;
    RangeIterator m_objectIter;
    UINT32* m_visitedCells;
    int m_slot;
    MappedTile m_mappedTile;
    int m_cameraPos[3];
    int m_numNodes;
    float m_portalExpand;
};

static __forceinline bool testAndSetBit(UINT32* vector, const int idx) {
    UINT32* p = vector + (idx >> 5);
    UINT32 mask = 1u << (idx & 31);
    UINT32 old = *p;
    *p = old | mask;
    return (old & mask) != 0;
}

// src: Umbra 3.x runtime CellGraphTraversal::enterNode

bool CellGraphTraversal::enterNode(const PortalNode& node)
{
    if (testAndSetBit(m_visitedCells, node.global))
        return false;

    CellNode cell;
    m_cellNodeMap.get(cell, node.local);
    ExtCellNode extCell;
    if (m_mappedTile.hasExternalPortals())
        m_extCellNodeMap.get(extCell, node.local);
    m_objectIter.setArray(m_mappedTile.getMappedTome().getTome()->getObjectLists(),
        m_mappedTile.getMappedTome().getTome()->getObjectListElemWidth(),
        m_mappedTile.getMappedTome().getTome()->getObjectListCountWidth(),
        cell.getObjectIndex(), cell.getObjectCount());
    m_portalIter.init(m_mappedTile, cell, &extCell);
    m_numNodes++;
    return true;
}

}
}   // namespace f4m_142906dd0
#pragma pop_macro("UMBRA_BITVECTOR_DWORDS")
#pragma pop_macro("UMBRA_BIT_DWORD")
#pragma pop_macro("UMBRA_BIT_MASK")
#pragma pop_macro("UMBRA_PREFETCH")
