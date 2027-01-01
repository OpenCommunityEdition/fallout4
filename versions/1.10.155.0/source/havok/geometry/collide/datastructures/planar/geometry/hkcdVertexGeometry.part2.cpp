#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141fdd9c0
// hkcdVertexGeometry::hkcdVertexGeometry   hkcdvertexgeometry.cpp:24
namespace f4m_141fdd9d0 {
// src: PC_PDB_2019 0x141fdd9d0

class hkcdPlanarEntityDebugger;

// Havok's reference-counted base object. The reference count and the
// memory-size flags share one 32-bit word at +0x8.
class hkReferencedObject
{
public:
    hkReferencedObject()
    {
        m_referenceCount = 1;
        m_memSizeAndFlags = 0xffff;
    }

    virtual ~hkReferencedObject();
    virtual void getClassType();
    virtual void calcContentStatistics();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (m_memSizeAndFlags == 0)
            return;

        long oldValue;
        long newValue;
        do
        {
            oldValue = m_referenceCountAndFlags;
            newValue = (long)(((unsigned long)oldValue & 0xffff0000UL) |
                              (((unsigned long)oldValue + 1) & 0xffffUL));
        } while (_InterlockedCompareExchange(&m_referenceCountAndFlags, newValue, oldValue) != oldValue);
    }

    union
    {
        long m_referenceCountAndFlags;   // 0x08
        struct
        {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

// A counted pointer to a Havok object; keeping one adds a reference.
template <typename T>
class hkRefPtr
{
public:
    hkRefPtr(T* p)
    {
        if (p != 0)
            p->addReference();
        m_pntr = p;
    }

    T* m_pntr;
};

// The plane collection a vertex geometry is built from.
class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
public:
    virtual ~hkcdPlanarGeometryPlanesCollection();
};

// The debugger an entity reports to.
class hkcdPlanarEntityDebugger : public hkReferencedObject
{
public:
    virtual ~hkcdPlanarEntityDebugger();
};

// Havok's planar entity base: a reference to its debugger.
class hkcdPlanarEntity : public hkReferencedObject
{
public:
    hkcdPlanarEntity(hkcdPlanarEntityDebugger* debugger)
        : m_debugger(debugger)
    {
    }

    virtual ~hkcdPlanarEntity();

    hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;   // 0x10
};

// A growable array; the top bit of the capacity word marks storage it does not own.
template <typename T>
class hkArray
{
public:
    hkArray()
        : m_data(0), m_size(0), m_capacityAndFlags((int)0x80000000)
    {
    }

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
};

// The polygon collection's base; its constructor is out of line.
class _FUN_141fdd950
{
public:
    _FUN_141fdd950();
    virtual ~_FUN_141fdd950();
};

// The vertex geometry: vertices, lines and edges plus the polygon collection.
class hkcdVertexGeometry : public hkcdPlanarEntity
{
public:
    class VPolygonCollection : public _FUN_141fdd950
    {
    public:
        virtual ~VPolygonCollection();
    };

    struct Vertex
    {
        float m_coordinates[4];
    };

    struct Line
    {
        unsigned short m_start;
        unsigned short m_end;
    };

    struct Edge
    {
        unsigned short m_vertices[2];
        unsigned short m_faces[2];
    };

    hkcdVertexGeometry(hkcdPlanarGeometryPlanesCollection* planesCollection,
                       hkcdPlanarEntityDebugger* debugger);

    virtual ~hkcdVertexGeometry();

    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;        // 0x18
    hkArray<Vertex> m_vertices;                                   // 0x20
    hkArray<Line> m_lines;                                        // 0x30
    hkArray<Edge> m_edges;                                        // 0x40
    VPolygonCollection m_polys;                                   // 0x50
};

hkcdVertexGeometry::hkcdVertexGeometry(hkcdPlanarGeometryPlanesCollection* planesCollection,
                                       hkcdPlanarEntityDebugger* debugger)
    : hkcdPlanarEntity(debugger)
    , m_planes(planesCollection)
    , m_vertices()
    , m_lines()
    , m_edges()
    , m_polys()
{
}
}   // namespace f4m_141fdd9d0

// @f4 0x141fddab0
// hkcdVertexGeometry::~hkcdVertexGeometry   hkcdvertexgeometry.cpp:30
namespace f4m_141fddac0 {
// src: PC_PDB_2019 0x141fddac0

class hkMemoryAllocator {
public:
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual void vfn08();
    virtual void vfn10();
    virtual void deleteThis() const;

    union {
        long m_refCountAndSize;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };

    __forceinline void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refCountAndSize), nextVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(nextVal) == 0) {
                deleteThis();
            }
        }
    }
};

template <class T>
struct hkRefPtr {
    T* m_pntr;

    __forceinline ~hkRefPtr() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }
};

template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

struct Elem32 {
    uint8_t b[32];
};

struct Elem16 {
    uint8_t b[16];
};

class hkcdVertexGeometry : public hkReferencedObject {
public:
    virtual ~hkcdVertexGeometry();
    hkRefPtr<hkReferencedObject> m_unk10; // +0x10
    hkRefPtr<hkReferencedObject> m_unk18; // +0x18
    hkPodArray<Elem32> m_unk20;           // +0x20
    hkPodArray<Elem16> m_unk30;           // +0x30
    hkPodArray<Elem16> m_unk40;           // +0x40
    hkBaseObject m_sub50;                 // +0x50
    uint64_t unk58;                       // +0x58
    hkPodArray<uint32_t> m_unk60;         // +0x60
};

hkcdVertexGeometry::~hkcdVertexGeometry() {
}
}   // namespace f4m_141fddac0

// @f4 0x141fde210
// hkcdVertexGeometry::weldIdenticalVertices   hkcdvertexgeometry.cpp:462
namespace f4m_141fde220 {
class hkcdPlanarEntityDebugger;
class hkcdPlanarEntity : public hkReferencedObject
{
    hkRefPtr<hkcdPlanarEntityDebugger> uiUnknown10; // meaning unknown
};
class hkcdPlanarGeometryPlanesCollection;
class hkcdVertexGeometry : public hkcdPlanarEntity
{
public:
    struct Vertex
    {
        hkIntVector uiUnknown00; // meaning unknown
        hkIntVector uiUnknown10; // meaning unknown
    };
    void weldIdenticalVertices();
    void remapVertices(const hkArray<int>& remapTable);
    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
    hkArray<Vertex> m_vertices;
};
namespace hkAlgorithm
{
    template<class T, class Comparator>
    void quickSortRecursive(T*, int, int, Comparator);
}
extern unsigned hkcdVertexGeometryImpl_vertexLess(const hkcdVertexGeometry::Vertex&, const hkcdVertexGeometry::Vertex&);
extern const __m128 DAT_142eabcb0;

// src: PC_PDB_2019 0x141fde220
void hkcdVertexGeometry::weldIdenticalVertices()
{
    const int count = m_vertices.getSize();
    if (count > 1)
        hkAlgorithm::quickSortRecursive(m_vertices.begin(), 0, count - 1, hkcdVertexGeometryImpl_vertexLess);

    hkArray<int> remapTable;
    remapTable.setSize(count);
    if (count)
    {
        int last = 0;
        remapTable[m_vertices[0].uiUnknown00.getComponent<3>()] = 0;
        const __m128 mask = DAT_142eabcb0;
        for (int i = 1; i < count; ++i)
        {
            const hkVector4fComparison equal = m_vertices[last].uiUnknown00.compareEqualS32(m_vertices[i].uiUnknown00);
            if (_mm_movemask_ps(_mm_andnot_ps(equal.m_mask, mask)))
                m_vertices[++last] = m_vertices[i];
            remapTable[m_vertices[i].uiUnknown00.getComponent<3>()] = last;
        }
        m_vertices.setSize(last + 1);
    }
    remapVertices(remapTable);
    for (int i = m_vertices.getSize() - 1; i >= 0; --i)
        m_vertices[i].uiUnknown00.setComponent<3>(i);
}
}   // namespace f4m_141fde220

// @f4 0x141fe0fa0
// hkcdVertexGeometry::weldIdenticalEdges   hkcdvertexgeometry.cpp:916
namespace f4m_141fe0fb0 {
extern const hkVector4fComparison DAT_142eabcb0;
class hkcdPlanarEntity : public hkReferencedObject {
public:
    class Debugger;
    Debugger* m_debugger;
};
class hkcdPlanarGeometryPlanesCollection;
class hkcdVertexGeometry : public hkcdPlanarEntity {
public:
    struct Vertex;
    struct Line;
    struct Edge {
        hkIntVector m_data;
        int getId() const { return m_data.getComponent<3>(); }
        bool hasSameConnectivity(const Edge& other,const hkVector4fComparison& xyzMask) const {
            hkVector4fComparison different;
            different.setAndNot(xyzMask,m_data.compareEqualS32(other.m_data));
            return !different.anyIsSet();
        }
    };
    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
    hkArray<Vertex, hkContainerHeapAllocator> m_vertices;
    hkArray<Line, hkContainerHeapAllocator> m_lines;
    hkArray<Edge, hkContainerHeapAllocator> m_edges;
    void weldIdenticalEdges();
    void remapEdges(const hkArray<int, hkContainerHeapAllocator>& remapTable);
};
extern unsigned int hkcdVertexGeometryImpl_edgeLess(const hkcdVertexGeometry::Edge&,const hkcdVertexGeometry::Edge&);
namespace hkAlgorithm {
    template<class T, class Predicate> void quickSortRecursive(T* data,int first,int last,Predicate predicate);
}
// src: PC_PDB_2019 0x141fe0fb0
void hkcdVertexGeometry::weldIdenticalEdges() {
    const int numEdges=m_edges.getSize();
    if (numEdges>1)
        hkAlgorithm::quickSortRecursive(m_edges.begin(),0,numEdges-1,hkcdVertexGeometryImpl_edgeLess);
    hkArray<int, hkContainerHeapAllocator> remapTable;
    remapTable.setSize(numEdges);
    if (numEdges) {
        int lastUnique=0;
        remapTable[m_edges[0].getId()]=0;
        const hkVector4fComparison xyzMask=DAT_142eabcb0;
        for (int edgeIndex=1;edgeIndex<numEdges;++edgeIndex) {
            if (!m_edges[lastUnique].hasSameConnectivity(m_edges[edgeIndex],xyzMask))
                m_edges[++lastUnique]=m_edges[edgeIndex];
            remapTable[m_edges[edgeIndex].getId()]=lastUnique;
        }
        m_edges.setSize(lastUnique+1);
    }
    remapEdges(remapTable);
    for (int edgeIndex=m_edges.getSize()-1;edgeIndex>=0;--edgeIndex)
        m_edges[edgeIndex].m_data.setComponent<3>(edgeIndex);
}

}   // namespace f4m_141fe0fb0

// @f4 0x141fe19e0
// hkcdVertexGeometry::remapVertices   hkcdvertexgeometry.cpp:419
namespace f4m_141fe19f0 {
struct hkBitFieldStorage {
    hkArray<unsigned> m_words;
    int m_numBits;
    explicit __forceinline hkBitFieldStorage(int numBits) : m_words((numBits + 31) >> 5), m_numBits(numBits) {
        m_words.setSize((numBits + 31) >> 5);
    }
};
class hkBitField : public hkBitFieldStorage {
public:
    explicit __forceinline hkBitField(int numBits) : hkBitFieldStorage(numBits) {
        hkString::memSet4(m_words.begin(), 0, m_words.getSize());
    }
    void set(int i) { m_words[i >> 5] |= 1u << (i & 31); }
    int get(int i) const { return (m_words[i >> 5] >> (i & 31)) & 1; }
};
class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometryPlanesCollection;
class hkcdPlanarEntity : public hkReferencedObject {
    hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;
};
class hkcdVertexGeometry : public hkcdPlanarEntity {
public:
    typedef hkHandle<unsigned, 0xffffffffu, struct EdgeIdDiscriminant> EdgeId;
    typedef hkHandle<unsigned, 0, struct VPolygonIdDiscriminant> VPolygonId;
    enum { FLIPPED_EDGE_FLAG = 1 << 28, EDGE_ID_MASK = 0x1fffffff };
    struct VPolygon {
        unsigned m_materialId, m_userData;
        EdgeId getBoundaryEdgeId(int i) const {
            return EdgeId((&m_userData)[1 + i] & EDGE_ID_MASK);
        }
        void setBoundaryEdgeId(int i, EdgeId edge) {
            unsigned& entry = (&m_userData)[1 + i];
            entry = (entry & 0xe0000000u) | (edge.valueUnchecked() & EDGE_ID_MASK);
        }
    };
    struct Edge {
        hkIntVector m_data;
        void set(int start, int end, int line, int id) {
            hkIntVector value;
            value.set(start, end, line, id);
            m_data.setSortS32<2, HK_SORT_ASCENDING>(value);
        }
    };
    struct VPolygonCollection : public hkReferencedObject {
        hkArray<unsigned> m_storage;

        struct Block {
            unsigned previousBlock, nextBlock, size;
            bool isFree() const { return previousBlock >> 31; }
        };
        const Block* blockAt(unsigned address) const {
            return reinterpret_cast<const Block*>(&m_storage[int(address)]);
        }
        VPolygon& accessPolygon(VPolygonId polygon) {
            return *reinterpret_cast<VPolygon*>(&m_storage[polygon.value()]);
        }
        VPolygonId getNextPolygonId(VPolygonId polygon) const { return VPolygonId(next(polygon.valueUnchecked())); }
        unsigned next(unsigned address) const {
            const unsigned limit = m_storage.getSize() - 4;
            do {
                const Block* block = blockAt(address);
                if (!block->isFree()) {
                    while (!(m_storage[address++] & 0x40000000u)) {}
                } else {
                    address += block->size;
                }
            } while (address < limit && blockAt(address)->isFree());
            return address < limit ? address : 0;
        }
        int numBoundaryEdges(VPolygonId id) const {
            const unsigned* edges = &m_storage[id.value() + 1];
            int count = 0;
            while (!(edges[count++] & 0x20000000u)) {}
            return count - 1;
        }
    };
    struct Vertex;
    struct Line;
    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
    hkArray<Vertex> m_vertices;
    hkArray<Line> m_lines;
    hkArray<Edge> m_edges;
    VPolygonCollection m_polys;
    void remapVertices(const hkArray<int>& remapTable);
};

// src: PC_PDB_2019 0x141fe19f0
void hkcdVertexGeometry::remapVertices(const hkArray<int>& remapTable)
{
    const int numEdges = m_edges.getSize();
    hkBitField flippedEdges(numEdges);
    for (int i = numEdges - 1; i >= 0; --i) {
        Edge& edge = m_edges[i];
        int start = remapTable[edge.m_data.getComponent<0>()];
        int end = remapTable[edge.m_data.getComponent<1>()];
        edge.set(start, end, edge.m_data.getComponent<2>(), i);
        if (edge.m_data.getComponent<0>() != start) flippedEdges.set(i);
    }
    for (VPolygonId id = m_polys.getNextPolygonId(VPolygonId(0)); id.isValid(); id = m_polys.getNextPolygonId(id)) {
        VPolygon& poly = m_polys.accessPolygon(id);
        for (int i = m_polys.numBoundaryEdges(id) - 1; i >= 0; --i) {
            EdgeId edgeId = poly.getBoundaryEdgeId(i);
            unsigned edge = edgeId.value();
            int index = edgeId.valueUnchecked() & ~FLIPPED_EDGE_FLAG;
            if (flippedEdges.get(index)) {
                unsigned flipped = index | (~edge & FLIPPED_EDGE_FLAG);
                poly.setBoundaryEdgeId(i, EdgeId(flipped));
            }
        }
    }
}
}   // namespace f4m_141fe19f0

