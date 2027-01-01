#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include <xmmintrin.h>
#include <intrin.h>
#include <emmintrin.h>
#include <cstdint>
#include <algorithm>

// @f4 0x141fd4f00
// hkInt64Vector4Impl::vec2x64_max   hksseint64vector4.inl:349
namespace f4m_141fd4f10 {
// src: PC_PDB_2019 0x141ffccc0

extern "C" __m128i hkInt64Vector4Impl_vec2x64_max(__m128i a, __m128i b)
{
    __m128i sa = _mm_shuffle_epi32(_mm_srai_epi32(a, 31), 0xf5);
    __m128i sb = _mm_shuffle_epi32(_mm_srai_epi32(b, 31), 0xf5);
    __m128i diff = _mm_sub_epi64(a, b);
    __m128i diffsign = _mm_xor_si128(sb, sa);
    __m128i sd = _mm_shuffle_epi32(_mm_srai_epi32(diff, 31), 0xf5);
    __m128i t0 = _mm_and_si128(b, sd);
    __m128i t1 = _mm_and_si128(b, sa);
    __m128i t2 = _mm_andnot_si128(sa, a);
    __m128i t3 = _mm_andnot_si128(sd, a);
    __m128i r0 = _mm_or_si128(t3, t0);
    __m128i r1 = _mm_or_si128(t2, t1);
    return _mm_or_si128(_mm_andnot_si128(diffsign, r0), _mm_and_si128(r1, diffsign));
}
}   // namespace f4m_141fd4f10

// @f4 0x141fd5640
// hkcdConvexCellsTree3D::hkcdConvexCellsTree3D   hkcdconvexcellstree3d.cpp:26
namespace f4m_141fd5650 {
struct ConvexCellsTree3D_141fd5650 {
    const void* vtable;          
    uint8_t unk08[0x28 - 0x08];  
    uint64_t unk28;              
    uint64_t unk30;              
    uint64_t unk38;              
    uint8_t unk40;               
};

void hkcdConvexCellsTree_ctor(ConvexCellsTree3D_141fd5650* tree);

extern const char DAT_142eabab8;

ConvexCellsTree3D_141fd5650* hkcdConvexCellsTree3D_ctor(ConvexCellsTree3D_141fd5650* tree, uint8_t flag, uint8_t flag2)
{
    hkcdConvexCellsTree_ctor(tree);
    tree->vtable = &DAT_142eabab8;
    tree->unk40 = flag2;
    tree->unk38 = 0;
    tree->unk30 = 0;
    tree->unk28 = 0;
    return tree;
}
}   // namespace f4m_141fd5650

// @f4 0x141fd5690
// hkcdConvexCellsTree3D::hkcdConvexCellsTree3D   hkcdconvexcellstree3d.cpp:39
namespace f4m_141fd56a0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x20];
    int m28; // +0x28
    int m2c; // +0x2c
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned char m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x28];
    int m28; // +0x28
    int m2c; // +0x2c
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned char m40; // +0x40
};

extern unsigned char DAT_142eabab8[];
void hkcdConvexCellsTree_ctor_2(void*, void*, void*, void*);

void* hkcdConvexCellsTree3D_ctor_2(Object* apArg1, void* apArg2, void* apArg3, Object2* apArg4)
{
    hkcdConvexCellsTree_ctor_2(apArg1, apArg2, apArg3, apArg4);
    apArg1->m0 = DAT_142eabab8;
    apArg1->m40 = apArg4->m40;
    apArg1->m28 = apArg4->m28;
    apArg1->m2c = apArg4->m2c;
    apArg1->m30 = apArg4->m30;
    apArg1->m34 = apArg4->m34;
    apArg1->m38 = apArg4->m38;
    apArg1->m3c = apArg4->m3c;
    return apArg1;
}
}   // namespace f4m_141fd56a0

// @f4 0x141fd56f0
// hkcdConvexCellsTree3D::hkcdConvexCellsTree3D   hkcdconvexcellstree3d.cpp:53
namespace f4m_141fd5700 {
extern uint8_t DAT_142eabab8[];
extern void hkcdConvexCellsTree_ctor_2(void);

uint64_t * hkcdConvexCellsTree3D_ctor_3(uint64_t *argument1,uint64_t argument2,uint64_t argument3,uint8_t argument4)
{
  hkcdConvexCellsTree_ctor_2();
  *(uint8_t *)(argument1 + 8) = argument4;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142eabab8);
  argument1[5] = 0;
  argument1[6] = 0;
  argument1[7] = 0;
  return argument1;
}
}   // namespace f4m_141fd5700

// @f4 0x141fd5740
// hkcdConvexCellsTree3D::hkcdConvexCellsTree3D   hkcdconvexcellstree3d.cpp:67
namespace f4m_141fd5750 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x20];
    int m28; // +0x28
    int m2c; // +0x2c
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned char m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x28];
    int m28; // +0x28
    int m2c; // +0x2c
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned char m40; // +0x40
};

extern unsigned char DAT_142eabab8[];
void hkcdConvexCellsTree_ctor_3(void*, void*);

void* hkcdConvexCellsTree3D_ctor_4(Object* apArg1, Object2* apArg2)
{
    hkcdConvexCellsTree_ctor_3(apArg1, apArg2);
    apArg1->m0 = DAT_142eabab8;
    apArg1->m40 = apArg2->m40;
    apArg1->m28 = apArg2->m28;
    apArg1->m2c = apArg2->m2c;
    apArg1->m30 = apArg2->m30;
    apArg1->m34 = apArg2->m34;
    apArg1->m38 = apArg2->m38;
    apArg1->m3c = apArg2->m3c;
    return apArg1;
}
}   // namespace f4m_141fd5750

// @f4 0x141fd57a0
// hkcdConvexCellsTree3D::~hkcdConvexCellsTree3D   hkcdconvexcellstree3d.cpp:152
namespace f4m_141fd57b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
};


extern unsigned char DAT_142eabab8[];
void hkcdConvexCellsTree_dtor(void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkcdConvexCellsTree3D_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142eabab8;
    if (apArg1->m20 != 0)
    {
        HkRemoveReference(apArg1->m20);
    }
    apArg1->m20 = 0;
    hkcdConvexCellsTree_dtor(apArg1);
}
}   // namespace f4m_141fd57b0

// @f4 0x141fd6970
// hkcdConvexCellsTree3D::createBoundaryCell   hkcdconvexcellstree3d.cpp:160
namespace f4m_141fd6980 {
static const unsigned payloadMask = 0x1fffffff;
static const unsigned endPayload = 0x20000000;

static inline void setPayload(unsigned &word, unsigned value) {
    word = (word & ~payloadMask) | (value & payloadMask);
}
struct BoundaryCell {
    unsigned m_userData, m_flags, m_polygons[6];
};
struct BoundaryPolygon {
    unsigned m_materialId, m_posCellId, m_negCellId, m_supportId;
    enum { POLY_SURFACE_INVALID = 4 };
    void setBoundaryConnectivity(unsigned positive) {
        m_posCellId &= ~payloadMask;
        m_negCellId &= ~payloadMask;
        m_materialId &= ~payloadMask;
        m_posCellId |= (positive & payloadMask);
        m_materialId |= (POLY_SURFACE_INVALID & payloadMask);
    }
    struct Boundary {
        unsigned plane, vertex;
    } m_bounds[4];
};
struct PrimitiveCollection : hkReferencedObject {
    hkArray<unsigned> m_storage;
};
extern unsigned hkcdPlanarGeometryPrimitives_Collection_blockAlloc(PrimitiveCollection *self, unsigned &allocSizeOut);
struct hkcdConvexCellsCollection : PrimitiveCollection {
    struct CellIdDiscriminant;
    typedef hkHandle<unsigned, 0, CellIdDiscriminant> CellId;

    CellId allocBoundaryCell() {
        unsigned words = 8;
        CellId id(hkcdPlanarGeometryPrimitives_Collection_blockAlloc(this, words));
        BoundaryCell *cell = reinterpret_cast<BoundaryCell *>(&m_storage[id.value()]);
        cell->m_flags = 0;
        cell->m_polygons[5] |= endPayload;
        return id;
    }
};
struct hkcdPlanarGeometryPolygonCollection : PrimitiveCollection {
    struct PolygonIdDiscriminant;
    typedef hkHandle<unsigned, 0, PolygonIdDiscriminant> PolygonId;
    BoundaryPolygon &accessPolygon(const PolygonId &id) {
        return *reinterpret_cast<BoundaryPolygon *>(&m_storage[id.value()]);
    }
    PolygonId allocQuad(int plane) {
        unsigned words = 12;
        PolygonId id(hkcdPlanarGeometryPrimitives_Collection_blockAlloc(this, words));
        BoundaryPolygon *poly = reinterpret_cast<BoundaryPolygon *>(&m_storage[id.value()]);
        setPayload(poly->m_supportId, plane);
        setPayload(poly->m_materialId, 0);
        poly->m_bounds[3].vertex |= endPayload;
        return id;
    }
};
typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;
typedef hkcdConvexCellsCollection::CellId CellId;
class hkcdPlanarEntity : public hkReferencedObject {
    void *m_debugger;
};
class hkcdPlanarGeometry : public hkcdPlanarEntity {
    void *m_planes;

  public:
    hkcdPlanarGeometryPolygonCollection *m_polys;
    void computePolygonApproxVertices(const PolygonId &);
    BoundaryPolygon *accessPolygon(const PolygonId &id) { return &m_polys->accessPolygon(id); }
    PolygonId addBoundaryQuad(int face) {
        PolygonId id = m_polys->allocQuad(face);
        BoundaryPolygon *poly = accessPolygon(id);
        for (int i = 0; i < 4; ++i)
            setPayload(poly->m_bounds[i].vertex, payloadMask);
        return id;
    }
};
class hkcdConvexCellsTree3D : public hkcdPlanarEntity {
    hkcdConvexCellsCollection *m_cells;
    hkcdPlanarGeometry *m_mesh;
    PolygonId m_boundingPolys[6];
    bool m_buildCellConnectivity;

  public:
    CellId createBoundaryCell();
};

// src: PC_PDB_2019 0x141fd6980
CellId hkcdConvexCellsTree3D::createBoundaryCell() {
    const CellId cellId = m_cells->allocBoundaryCell();
    BoundaryCell *cell = reinterpret_cast<BoundaryCell *>(&m_cells->m_storage[cellId.value()]);
    hkIntVector polyBounds[6];
    polyBounds[0].set(3, 5, 2, 4);
    polyBounds[1].set(3, 4, 2, 5);
    polyBounds[2].set(5, 1, 4, 0);
    polyBounds[3].set(5, 0, 4, 1);
    polyBounds[4].set(3, 0, 2, 1);
    polyBounds[5].set(3, 1, 2, 0);
    for (int i = 0; i < 6; ++i) {
        const PolygonId polyId = m_mesh->addBoundaryQuad(i);
        m_boundingPolys[i] = polyId;
        setPayload(cell->m_polygons[i], polyId.value());
        BoundaryPolygon *poly = m_mesh->accessPolygon(m_boundingPolys[i]);
        if (m_buildCellConnectivity)
            poly->setBoundaryConnectivity(cellId.value());
        for (int j = 0; j < 4; ++j)
            setPayload(poly->m_bounds[j].plane, polyBounds[i].getU32(j));
        m_mesh->computePolygonApproxVertices(m_boundingPolys[i]);
    }
    return cellId;
}
}   // namespace f4m_141fd6980

// @f4 0x141fd6d20
// hkcdConvexCellsTree3D::collectSolidCells   hkcdconvexcellstree3d.cpp:644
namespace f4m_141fd6d30 {
// Havok: collects the ids of all solid leaf cells of a convex cell tree.

// src: Havok (class name)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// src: Havok (class name)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// src: Havok (class name)
class hkArrayUtil {
public:
    // src: PC_PDB_2019 0x1414d7200
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elementSize);
};

// src: Havok (class name)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF  // src: Havok
    };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    const T& operator[](int i) const { return m_data[i]; }

    void pushBack(const T& t)
    {
        if (m_size == getCapacity()) {
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        }
        m_data[m_size] = t;
        m_size++;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (class name)
template <typename T, T INVALID, typename Discriminant>
struct hkHandle {
    hkHandle() {}
    explicit hkHandle(T value) : m_value(value) {}

    T value() const { return m_value; }
    bool isValid() const { return m_value != INVALID; }

    T m_value;  // src: reasoned name
};

// src: Havok (class name)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();

    uint16_t m_memSizeAndFlags;  // src: Havok
    int16_t m_referenceCount;    // src: Havok
};

// src: Havok (class name)
class hkcdConvexCellsCollection : public hkReferencedObject {
public:
    // src: Havok (class name)
    struct CellIdDiscriminant;
    typedef hkHandle<uint32_t, 0, CellIdDiscriminant> CellId;

    enum {
        FREE_BLOCK_FLAG = 0x80000000,   // src: reasoned name
        LAST_WORD_FLAG = 0x40000000,    // src: reasoned name
        LEAF_FLAG = 2,                  // src: reasoned name
        SOLID_BIT = 2                   // src: reasoned name
    };

    // src: Havok (class name)
    struct Cell {
        uint32_t isLeaf() const { return m_flags & LEAF_FLAG; }  // src: reasoned name
        uint8_t getLabel() const { return uint8_t(m_flags >> SOLID_BIT); }  // src: reasoned name

        uint32_t m_header;  // src: reasoned name
        uint32_t m_flags;   // src: reasoned name
    };

    // src: reasoned name
    const Cell& getCell(CellId cellId) const
    {
        return reinterpret_cast<const Cell&>(m_storage[cellId.value()]);
    }

    // src: reasoned name
    CellId getNextCellId(CellId prevCellId) const
    {
        uint32_t id = prevCellId.value();
        const uint32_t endId = m_storage.getSize() - 4;
        do {
            const uint32_t* block = &m_storage[id];
            if ((block[0] & FREE_BLOCK_FLAG) == 0) {
                while ((m_storage[id++] & LAST_WORD_FLAG) == 0) {
                }
            } else {
                id += block[2];
            }
        } while (id < endId && (m_storage[id] & FREE_BLOCK_FLAG));
        return CellId(id < endId ? id : 0);
    }

    // src: reasoned name
    CellId getFirstCellId() const { return getNextCellId(CellId(0)); }

    hkArray<uint32_t> m_storage;  // src: reasoned name
};

// src: Havok (class name)
class hkcdConvexCellsTree3D : public hkReferencedObject {
public:
    typedef hkcdConvexCellsCollection::CellId CellId;
    typedef hkcdConvexCellsCollection::Cell Cell;

    // src: PC_PDB_2019 0x141fd6d30
    void collectSolidCells(hkArray<CellId, hkContainerHeapAllocator>& cellIdsOut) const;

    uint64_t unk10;
    hkcdConvexCellsCollection* m_cells;  // src: reasoned name
};

// src: PC_PDB_2019 0x141fd6d30
void hkcdConvexCellsTree3D::collectSolidCells(hkArray<CellId, hkContainerHeapAllocator>& cellIdsOut) const
{
    for (CellId cellId = m_cells->getFirstCellId(); cellId.isValid(); cellId = m_cells->getNextCellId(cellId)) {
        const Cell& cell = m_cells->getCell(cellId);
        if (cell.isLeaf() && (cell.getLabel() & 1)) {
            cellIdsOut.pushBack(cellId);
        }
    }
}
}   // namespace f4m_141fd6d30

// @f4 0x141fdaca0
// hkInt64Vector4::getIndexOfMaxComponent<3>   hkint64vector4.inl:49
namespace f4m_141fdacb0 {
extern "C" const __m128 DAT_142eab9f0;
extern "C" const unsigned char hkVector4Comparison_maskToFirstIndex_f[];

struct __declspec(align(32)) hkQuadUlong {
    __m128i m_quad[2];
};

class hkInt64Vector4
{
public:
    hkQuadUlong m_quad;

    template <int N>
    __int64 horizontalMax() const;

    template <int N>
    int getIndexOfMaxComponent() const;
};

// src: PC_PDB_2019 0x141fdacb0
template <>
int hkInt64Vector4::getIndexOfMaxComponent<3>() const
{
    __int64 hmax = horizontalMax<3>();
    int low = (int)hmax;
    int high = (int)(hmax >> 32);
    __m128i hmaxVec = _mm_set_epi32(high, low, high, low);

    __m128 cmp0 = _mm_castsi128_ps(_mm_cmpeq_epi32(m_quad.m_quad[0], hmaxVec));
    __m128 cmp1 = _mm_castsi128_ps(_mm_cmpeq_epi32(m_quad.m_quad[1], hmaxVec));
    __m128 lo = _mm_shuffle_ps(cmp0, cmp1, 0x88);
    __m128 hi = _mm_shuffle_ps(cmp0, cmp1, 0xdd);
    __m128 eq = _mm_and_ps(hi, lo);
    __m128 masked = _mm_and_ps(eq, DAT_142eab9f0);
    int mask = _mm_movemask_ps(masked);
    return hkVector4Comparison_maskToFirstIndex_f[mask];
}
}   // namespace f4m_141fdacb0

// @f4 0x141fdad10
// hkInt64Vector4::horizontalMax<3>   hksseint64vector4.inl:683
namespace f4m_141fdad20 {
hkInt64 (hkInt64Vector4::*force_emit)() const = &hkInt64Vector4::horizontalMax<3>;
}   // namespace f4m_141fdad20

// @f4 0x141fdae30
// hkAlgorithm::quickSortRecursive<hkIntVector,unsigned int (__cdecl*)(hkIntVector const &,hkIntVector const &)>   hksort.inl:92
namespace f4m_141fdae40 {
// src: Havok 2014.1.0 SDK, Common/Base/Algorithm/Sort/hkSort.h and hkSort.inl,
// Common/Base/Math/Vector/hkIntVector.h, Common/Base/Math/Types/Sse/hkSseMathTypes.h, Common/Base/Types/hkBaseTypes.h

typedef unsigned int hkUint32;
typedef __m128i hkQuadUint;

class hkIntVector
{
public:
    hkQuadUint m_quad;
};

namespace hkAlgorithm
{
    template <typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

    template <typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess)
    {
        int i, j;
        T str;
    begin:
        i = h;
        j = d;

        str = pArr[(d + h) >> 1];

        do
        {
            while (cmpLess(pArr[j], str))
            {
                j++;
            }
            while (cmpLess(str, pArr[i]))
            {
                i--;
            }

            if (i >= j)
            {
                if (i != j)
                {
                    T zal;
                    T& pi = pArr[i];
                    T& pj = pArr[j];
                    zal = pi;
                    pi = pj;
                    pj = zal;
                }

                i--;
                j++;
            }
        } while (j <= i);

        if (d < i)
        {
            quickSortRecursive(pArr, d, i, cmpLess);
        }

        if (j < h)
        {
            d = j;
            goto begin;
        }
    }
}

// src: f4decomp symbol map (the target's own decorated name: this instantiation)
template void hkAlgorithm::quickSortRecursive<hkIntVector, hkUint32 (*)(const hkIntVector&, const hkIntVector&)>(
    hkIntVector* pArr, int d, int h, hkUint32 (*cmpLess)(const hkIntVector&, const hkIntVector&));
}   // namespace f4m_141fdae40

// @f4 0x141fdb150
// hkArray<hkHandle<unsigned int,0,hkcdConvexCellsCollection::CellIdDiscriminant>,hkContainerHeapAllocator>::hkArray<hkHandle<unsigned int,0,hkcdConvexCellsCollection::CellIdDiscriminant>,hkContainerHeap   hkarray.inl:540
namespace f4m_141fdb160 {
class Allocator_141fde1a0;

// The heap every buffer's block comes from.
class Allocator;

extern Allocator_141fde1a0 hkContainerHeapAllocator_s_alloc;

// The heap's interface as this function uses it: a virtual buffer request that
// takes the wanted byte count and writes back the byte count it handed out.
class BufferHeap_141fdb160 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* unk18(int& byteCount);
};

// A block of 32-bit items with its item count and its capacity, whose top bit
// says the block is not the array's to free.
struct ItemArray_141fdb160 {
    enum { kNotOwned = 0x80000000 };

    // Requests room for count items; count comes back as the room really given.
    static uint32_t* Allocate(BufferHeap_141fdb160& heap, int& count)
    {
        int byteCount = count * static_cast<int>(sizeof(uint32_t));
        uint32_t* block = static_cast<uint32_t*>(heap.unk18(byteCount));
        count = byteCount / static_cast<int>(sizeof(uint32_t));
        return block;
    }

    uint32_t* data;
    int size;
    int capacityAndFlags;
};

// Builds an array of count items in a block from the heap and returns it.
ItemArray_141fdb160* hkArray_ctor(ItemArray_141fdb160* array, int count)
{
    array->data = 0;
    array->size = 0;
    array->capacityAndFlags = static_cast<int>(ItemArray_141fdb160::kNotOwned);
    int size = count;
    uint32_t* block = count != 0
        ? ItemArray_141fdb160::Allocate(*reinterpret_cast<BufferHeap_141fdb160*>(reinterpret_cast<Allocator*>(&hkContainerHeapAllocator_s_alloc)), count)
        : 0;
    array->size = size;
    array->data = block;
    array->capacityAndFlags = count != 0 ? count : static_cast<int>(ItemArray_141fdb160::kNotOwned);
    return array;
}
}   // namespace f4m_141fdb160

// @f4 0x141fdb4e0
// hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell,hkHandle<unsigned int,0,hkcdConvexCellsCollection::CellIdDiscriminant>,hkcdConvexCellsCollection>::hkcdConvexCellsTree<hkcdConvexCellsCollection::Ce   hkcdconvexcellstree.inl:29
namespace f4m_141fdb4f0 {
typedef uint32_t hkUint32;
typedef uint16_t hkUint16;

class __declspec(novtable) hkBaseObject
{
public:
	virtual ~hkBaseObject() {}
};

class __declspec(novtable) hkReferencedObject : public hkBaseObject
{
public:
	hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}

	hkUint16 getMemorySizeAndFlags() const { return m_memSizeAndFlags; }

	void addReference() const
	{
		if (getMemorySizeAndFlags() != 0)
		{
			long oldVal, newVal;
			do
			{
				oldVal = m_memSizeAndRefCount;
				newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xffff);
			} while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newVal, oldVal) != oldVal);
		}
	}

	union
	{
		mutable long m_memSizeAndRefCount;
		struct
		{
			hkUint16 m_referenceCount;
			hkUint16 m_memSizeAndFlags;
		};
	};
};

template <class T> class hkRefPtr
{
public:
	hkRefPtr(T* e)
	{
		if (e)
			e->addReference();
		m_pntr = e;
	}

	T* m_pntr;
};

class hkcdPlanarEntityDebugger : public hkReferencedObject
{
};

class hkcdPlanarEntity : public hkReferencedObject
{
public:
	hkcdPlanarEntity(hkcdPlanarEntityDebugger* debugger) : m_debugger(debugger) {}
	virtual ~hkcdPlanarEntity();

	hkcdPlanarEntityDebugger* getDebugger() const { return m_debugger.m_pntr; }

	hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;
};

class hkcdPlanarGeometryPlanesCollection;
class hkcdPlanarGeometryPolygonCollection;

class hkcdPlanarGeometry : public hkcdPlanarEntity
{
public:
	struct VertexStorage;

	hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
	hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;
	hkRefPtr<VertexStorage> m_vertices;
};

class hkcdConvexCellsCollection : public hkReferencedObject
{
public:
	struct Cell;
	struct CellIdDiscriminant;
};

template <class T, int Invalid, class Discriminant> struct hkHandle
{
	T m_value;
};

template <class Cell, class CellId, class CellCollection> class hkcdConvexCellsTree : public hkcdPlanarEntity
{
public:
	hkcdConvexCellsTree(CellCollection* cells, hkcdPlanarGeometry* geom);
	virtual ~hkcdConvexCellsTree();

	hkRefPtr<CellCollection> m_cells;
	hkRefPtr<hkcdPlanarGeometry> m_mesh;
};

// src: PC_PDB_2019 0x141fdb4f0
template <class Cell, class CellId, class CellCollection>
hkcdConvexCellsTree<Cell, CellId, CellCollection>::hkcdConvexCellsTree(CellCollection* cells, hkcdPlanarGeometry* geom)
	: hkcdPlanarEntity(geom->getDebugger()), m_cells(cells), m_mesh(geom)
{
}

template hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell, hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>,
                             hkcdConvexCellsCollection>::hkcdConvexCellsTree(hkcdConvexCellsCollection* cells, hkcdPlanarGeometry* geom);
}   // namespace f4m_141fdb4f0

// @f4 0x141fdb5a0
// hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell,hkHandle<unsigned int,0,hkcdConvexCellsCollection::CellIdDiscriminant>,hkcdConvexCellsCollection>::hkcdConvexCellsTree<hkcdConvexCellsCollection::Ce   hkcdconvexcellstree.inl:16
namespace f4m_141fdb5b0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x58];
    Object4* m58; // +0x58
};

struct Object4
{
    virtual void vf0();
    virtual Object5* vf1(int);
};

struct Object5
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    int m18; // +0x18
    unsigned int m1c; // +0x1c
};


extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char DAT_142e62670[];
extern unsigned char DAT_142ea1750[];
extern unsigned char DAT_142eaba88[];
void* hkcdPlanarGeometryPrimitives_Collection_clear(Object5*);
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* hkcdConvexCellsTree_ctor(Object2* apArg1, Object* apArg2)
{
    void* value = apArg2->m10;
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142e62670;
    if (value != 0)
    {
        HkAddReference(value);
    }
    apArg1->m10 = value;
    apArg1->m0 = DAT_142eaba88;
    (&apArg1->m18)[0] = 0;
    HkAddReference(apArg2);
    apArg1->m20 = apArg2;
    Object3* result = (Object3*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Object5* result2 = (Object5*)result->m58->vf1(0xd90);
    Object5* value6;
    if (result2 != 0)
    {
        result2->m8 = 0xffff0001;
        result2->m10 = 0;
        result2->m18 = 0;
        result2->m1c = 0x80000000;
        result2->m0 = DAT_142ea1750;
        hkcdPlanarGeometryPrimitives_Collection_clear(result2);
        value6 = result2;
    }
    else
    {
        value6 = 0;
    }
    if (apArg1->m18 != 0 && (void*)apArg1->m18 != (void*)value6)
    {
        HkRemoveReference(apArg1->m18);
    }
    apArg1->m18 = value6;
    return apArg1;
}
}   // namespace f4m_141fdb5b0

// @f4 0x141fdb750
// hkInplaceArray<hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>,512,hkContainerHeapAllocator>::~hkInplaceArray<hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimi   hkarray.h:389
namespace f4m_141fdb760 {
// src: PC_PDB_2019 0x140060630 (twin 0x141fdb760)

struct hkMemoryAllocator_141fdb760 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141fdb760 {
    uint32_t f;
};

template <typename T>
struct hkArray_141fdb760 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141fdb760*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141fdb760<Elem_141fdb760>;
}   // namespace f4m_141fdb760

// @f4 0x141fdb7b0
// hkInplaceArray<hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>,1024,hkContainerHeapAllocator>::~hkInplaceArray<hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrim   hkarray.h:389
namespace f4m_141fdb7c0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141fdb7c0)

struct hkMemoryAllocator_141fdb7c0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141fdb7c0 {
    uint32_t f;
};

template <typename T>
struct hkArray_141fdb7c0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141fdb7c0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141fdb7c0<Elem_141fdb7c0>;
}   // namespace f4m_141fdb7c0

// @f4 0x141fdb870
// hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell,hkHandle<unsigned int,0,hkcdConvexCellsCollection::CellIdDiscriminant>,hkcdConvexCellsCollection>::~hkcdConvexCellsTree<hkcdConvexCellsCollection::C
namespace f4m_141fdb880 {
struct Object;

struct Object
{
    void* m0;
    uint8_t pad8[0x8];
    void* m10;
    void* m18;
    void* m20;
};

extern unsigned char DAT_142c4a7c0[];

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8;
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* hkcdConvexCellsTree_dtor(Object* apArg1)
{
    if (apArg1->m20 != 0)
    {
        HkRemoveReference(apArg1->m20);
    }
    (&apArg1->m20)[0] = 0;
    if (apArg1->m18 != 0)
    {
        HkRemoveReference(apArg1->m18);
    }
    (&apArg1->m18)[0] = 0;
    if (apArg1->m10 != 0)
    {
        HkRemoveReference(apArg1->m10);
    }
    (&apArg1->m10)[0] = 0;
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141fdb880

// @f4 0x141fdba00
// hkcdConvexCellsTree3D::operator delete   hkcdconvexcellstree3d.h:21
namespace f4m_141fdba10 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkcdConvexCellsTree3D_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141fdba10

// @f4 0x141fdbb30
// hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell,hkHandle<unsigned int,0,hkcdConvexCellsCollection::CellIdDiscriminant>,hkcdConvexCellsCollection>::`scalar deleting destructor'
namespace f4m_141fdbb40 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkcdConvexCellsTree_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141fdbb40(hkObj* self, uint32_t flags) {
    hkcdConvexCellsTree_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141fdbb40

// @f4 0x141fdbb90
// hkcdConvexCellsTree3D::`scalar deleting destructor'
namespace f4m_141fdbba0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkcdConvexCellsTree3D_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141fdbba0(hkObj* self, uint32_t flags) {
    hkcdConvexCellsTree3D_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x48 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141fdbba0

// @f4 0x141fdbd80
// hkArrayBase<hkHandle<unsigned int,4294967295,hkcdPlanarSolid::NodeIdDiscriminant> >::_pushBack   hkarray.inl:274
namespace f4m_141fdbd90 {
class hkMemoryAllocator;
struct hkArrayUtil {
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);
    template <class T> static void construct(T* t, int n, const T& tcopy) {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};
namespace hkcdPlanarSolid { struct NodeIdDiscriminant; }
template <class T, T INVALID, class D>
struct hkHandle {
    T m_value;
};
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
typedef hkHandle<unsigned int, 0xffffffff, hkcdPlanarSolid::NodeIdDiscriminant> NodeId;

// src: PC_PDB_2019 0x141fdbd90
template <>
void hkArrayBase<NodeId>::_pushBack(hkMemoryAllocator& alloc, const NodeId& t) {
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, sizeof(NodeId));
    hkArrayUtil::construct(m_data + m_size, 1, t);
    m_size++;
}
}   // namespace f4m_141fdbd90

// @f4 0x141fdc4d0
// hkcdConvexCellsCollection::allocCell   hkcdconvexcellscollection.inl:136
namespace f4m_141fdc4e0 {
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;

    inline hkHandle() {}
    explicit inline hkHandle(TYPE val) : m_value(val) {}
};

namespace hkcdPlanarGeometryPrimitives
{
    template <int N>
    class Collection
    {
    public:
        virtual ~Collection();
        unsigned int blockAlloc(unsigned int& allocSize);

        void* m_pad;
        unsigned int* m_data;
    };
}

class hkcdConvexCellsCollection : public hkcdPlanarGeometryPrimitives::Collection<28>
{
public:
    struct CellIdDiscriminant {};
    typedef hkHandle<unsigned int, 0, CellIdDiscriminant> CellId;

    // src: PC_PDB_2019 0x141fdc4e0
    CellId allocCell(int numBoundaryPolys);
};

// src: PC_PDB_2019 0x141fdc4e0
hkcdConvexCellsCollection::CellId hkcdConvexCellsCollection::allocCell(int numBoundaryPolys)
{
    size_t s = (size_t)numBoundaryPolys + 2;
    unsigned int allocSize = (unsigned int)s < 4 ? 4 : (unsigned int)s;
    CellId id(blockAlloc(allocSize));
    unsigned int* cell = &m_data[(int)id.m_value];
    cell[1] = 0;
    cell[numBoundaryPolys + 1] |= 0x20000000;
    return id;
}
}   // namespace f4m_141fdc4e0

// @f4 0x141fdcab0
// hkcdConvexCellsCollection::freeCell   hkcdconvexcellscollection.inl:177
namespace f4m_141fdcac0 {
namespace hkcdPlanarGeometryPrimitives {
template <int NumBits>
class Collection : public hkReferencedObject {
public:
    void blockFree(unsigned index, unsigned count);

protected:
    enum { EndOfBlock = 0x20000000 };
    hkArray<unsigned, hkContainerHeapAllocator> m_storage;
};
}

class hkcdConvexCellsCollection : public hkcdPlanarGeometryPrimitives::Collection<28> {
public:
    struct CellIdDiscriminant;
    typedef hkHandle<unsigned, 0, CellIdDiscriminant> CellId;
    void freeCell(CellId cell);
};

// src: PC_PDB_2019 0x141fdcac0
void hkcdConvexCellsCollection::freeCell(CellId cell)
{
    const unsigned first = cell.value();
    unsigned end = first;
    const unsigned* words = m_storage.begin() + first;
    unsigned flags;
    do {
        flags = *words++ & EndOfBlock;
        ++end;
    } while (!flags);
    blockFree(first, end - first);
}
}   // namespace f4m_141fdcac0

// @f4 0x141fdce60
// hkArray<hkHandle<unsigned int,4294967295,hkcdPlanarSolid::NodeIdDiscriminant>,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141fdce70 {
// src: PC_PDB_2019 0x141fdce70
class hkMemoryAllocator;
struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

class hkcdPlanarSolid { public: struct NodeIdDiscriminant; };

template<class Value, Value Invalid, class Domain>
struct hkHandle
{
    Value m_value;
};
struct hkContainerHeapAllocator;
struct hkContainerTempAllocator;

template<class T>
class hkArrayBase
{
protected:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

public:
    void _pushBack(hkMemoryAllocator& allocator, const T& item);
};

template<class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& item);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template<>
void hkArray<hkHandle<unsigned int, 4294967295u, hkcdPlanarSolid::NodeIdDiscriminant>, hkContainerHeapAllocator>::pushBack(const hkHandle<unsigned int, 4294967295u, hkcdPlanarSolid::NodeIdDiscriminant>& item)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkHandle<unsigned int, 4294967295u, hkcdPlanarSolid::NodeIdDiscriminant>));
    }
    std::copy_n(&item, 1, m_data + m_size);
    ++m_size;
}
}   // namespace f4m_141fdce70

// @f4 0x141fdd1b0
// hkcdConvexCellsTreeImpl::vectorLess   hkcdconvexcellstree3d.cpp:531
namespace f4m_141fdd1c0 {
struct hkIntVectorData
{
    __m128i values;     // three integer coordinates
};

// Sort order of the integer vertices in hkcdConvexCellsTree3D::computeCellVertices: by the third coordinate, then the second, then the first.
unsigned int hkcdConvexCellsTreeImpl_vectorLess(const hkIntVectorData& left, const hkIntVectorData& right)
{
    const __m128i leftValues = left.values;
    const __m128i rightValues = right.values;
    const int equalMask = _mm_movemask_ps(_mm_castsi128_ps(_mm_cmpeq_epi32(rightValues, leftValues))) & 3;
    const int lessMask = _mm_movemask_ps(_mm_castsi128_ps(_mm_cmpgt_epi32(rightValues, leftValues))) & 7;
    return (0xfaf8faf0u >> ((lessMask << 2) | equalMask)) & 1;     // the table holds the answer for every combination of the masks
}
}   // namespace f4m_141fdd1c0
