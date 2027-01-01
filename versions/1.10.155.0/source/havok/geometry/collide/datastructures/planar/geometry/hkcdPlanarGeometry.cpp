#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <cstdint>
#include <Windows.h>
#include <new>
#include <string.h>
#include <xmmintrin.h>

// @f4 0x141f064a0
// hkcdPlanarGeometry::hkcdPlanarGeometry   hkcdplanargeometry.cpp:45
namespace f4m_141f064b0 {
struct Object
{
    void* m0;
    unsigned int m8;
    uint8_t padc[0x4];
    void* m10;
    void* m18;
    void* m20;
    void* m28;
};

extern unsigned char DAT_142e62670[];
extern unsigned char DAT_142ea1a20[];

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8;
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

void* hkcdPlanarGeometry_ctor(Object* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142e62670;
    if (apArg4 != 0)
    {
        HkAddReference(apArg4);
    }
    apArg1->m10 = apArg4;
    apArg1->m0 = DAT_142ea1a20;
    if (apArg2 != 0)
    {
        HkAddReference(apArg2);
    }
    apArg1->m18 = apArg2;
    if (apArg3 != 0)
    {
        HkAddReference(apArg3);
    }
    apArg1->m20 = apArg3;
    (&apArg1->m28)[0] = 0;
    return apArg1;
}
}   // namespace f4m_141f064b0

// @f4 0x141f06770
// hkcdPlanarGeometry::hkcdPlanarGeometry   hkcdplanargeometry.cpp:69
namespace f4m_141f06780 {
void hkcdPlanarGeometry_recomputeVerticesCache(void* object, int flags);

extern const char DAT_142ea1a20;

struct GeometryObject_141f06780 {
    const void* vtable;
    uint8_t unk08[8];
    uint64_t* slot10;
    uint8_t unk18[0x10];
    uint64_t* slot28;
};

GeometryObject_141f06780* hkcdPlanarGeometry_ctor_2(GeometryObject_141f06780* object, int flags)
{
    const void** vtableSlot = &object->vtable;
    object->slot10 = 0;
    *vtableSlot = &DAT_142ea1a20;
    object->slot28 = 0;
    if (flags != 0)
        hkcdPlanarGeometry_recomputeVerticesCache(object, 0);
    return object;
}
}   // namespace f4m_141f06780

// @f4 0x141f06970
// hkcdPlanarGeometry::getAllPolygons   hkcdplanargeometry.cpp:1285
namespace f4m_141f06980 {
// The container heap allocator instance, by its placeholder (havok_base.h).
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

// Collects the ids of all polygons of the geometry.

namespace hkcdPlanarGeometryPrimitives
{
    // src: RTTI (hkcdPlanarGeometryPrimitives::Collection<28>)
    template <int NBITS>
    class Collection : public hkReferencedObject
    {
    public:
        enum
        {
            IS_FREE_FLAG = 0x80000000,   // src: reasoned name
            END_FLAG = 0x40000000,       // src: reasoned name
            PADDING = 4                  // src: reasoned name
        };

        // Returns the address of the allocated element after the given one, or 0 when there is none.
        // src: reasoned name
        hkUint32 getNextElement(hkUint32 elementAddr) const
        {
            const hkUint32 maxAddr = m_storage.getSize() - PADDING;
            do
            {
                const hkUint32* element = &m_storage[elementAddr];
                if (!(element[0] & IS_FREE_FLAG))
                {
                    while (!(m_storage[elementAddr++] & END_FLAG))
                    {
                    }
                }
                else
                {
                    elementAddr += element[2];
                }
            } while (elementAddr < maxAddr && (m_storage[elementAddr] & IS_FREE_FLAG));
            return (elementAddr < maxAddr) ? elementAddr : 0;
        }

        hkArray<hkUint32, hkContainerHeapAllocator> m_storage;  // src: reasoned name
    };
}

// src: RTTI (class name)
class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<28>
{
public:
    struct PolygonIdDiscriminant;
    typedef hkHandle<hkUint32, 0, PolygonIdDiscriminant> PolygonId;

    // src: reasoned name
    PolygonId getFirstPolygonId() const
    {
        return PolygonId(getNextElement(0));
    }

    // src: reasoned name
    PolygonId getNextPolygonId(PolygonId polygonId) const
    {
        return PolygonId(getNextElement(polygonId.m_value));
    }
};

class hkcdPlanarGeometryPlanesCollection;

// src: RTTI (class name)
class hkcdPlanarEntity : public hkReferencedObject
{
public:
    void* m_debugger;   // src: reasoned name
};

// src: RTTI (class name)
class hkcdPlanarGeometry : public hkcdPlanarEntity
{
public:
    void getAllPolygons(hkArray<hkcdPlanarGeometryPolygonCollection::PolygonId>& polygonsOut) const;

    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;     // src: PC_PDB_2019
    hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;     // src: PC_PDB_2019
};

// src: PC_PDB_2019 0x141f06980
void hkcdPlanarGeometry::getAllPolygons(hkArray<hkcdPlanarGeometryPolygonCollection::PolygonId>& polygonsOut) const
{
    for (hkcdPlanarGeometryPolygonCollection::PolygonId polygonId = m_polys->getFirstPolygonId(); polygonId.m_value;
         polygonId = m_polys->getNextPolygonId(polygonId))
    {
        // pushBack through the heap allocator, passed by its placeholder: the instance has no name in the symbol map.
        polygonsOut._pushBack(hkContainerHeapAllocator_s_alloc, polygonId);
    }
}
}   // namespace f4m_141f06980

// @f4 0x141f0ba30
// hkcdPlanarGeometry::removePolygons   hkcdplanargeometry.cpp:1273
namespace f4m_141f0ba40 {
// src: PC_PDB_2019 0x141f0ba40
// hkcdPlanarGeometry::removePolygons: free the storage block of every given polygon, last one first.

template <typename T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }
    const T* begin() const { return m_data; }
};

template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE value() const { return m_value; }

    TYPE m_value;
};

struct hkReferencedObject
{
    void* m_vfptr;
    unsigned int m_memSizeAndRefCount;
};

namespace hkcdPlanarGeometryPrimitives
{
    template <int NBITS>
    class Collection : public hkReferencedObject
    {
    public:
        void blockFree(unsigned int blockAddr, unsigned int blockSize);

        hkArray<unsigned int> m_storage;
    };
}

class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<28>
{
public:
    struct PolygonIdDiscriminant;
    typedef hkHandle<unsigned int, 0, PolygonIdDiscriminant> PolygonId;

    enum
    {
        END_PAYLOAD_FLAG = 0x20000000
    };

    // Number of words used by a polygon: its words up to and including the one marked with the end flag.
    unsigned int getPolygonSize(PolygonId polyId) const
    {
        const unsigned int polyAddr = polyId.value();
        const unsigned int* ptr = m_storage.begin() + polyAddr;
        unsigned int endAddr = polyAddr;
        unsigned int isLast;
        do
        {
            isLast = *ptr & END_PAYLOAD_FLAG;
            endAddr++;
            ptr++;
        } while (!isLast);
        return endAddr - polyAddr;
    }

    void destroyPolygon(PolygonId polyId) { blockFree(polyId.value(), getPolygonSize(polyId)); }
};

struct hkcdPlanarGeometryPlanesCollection;
struct hkContainerHeapAllocator;

class hkcdPlanarEntity : public hkReferencedObject
{
public:
    void* m_debugger;
};

class hkcdPlanarGeometry : public hkcdPlanarEntity
{
public:
    typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;
    struct VertexStorage;

    void removePolygons(const hkArray<PolygonId>& polygonIds);

    hkcdPlanarGeometryPlanesCollection* m_planes;
    hkcdPlanarGeometryPolygonCollection* m_polys;
    VertexStorage* m_vertices;
};

void hkcdPlanarGeometry::removePolygons(const hkArray<PolygonId>& polygonIds)
{
    for (int k = polygonIds.getSize() - 1; k >= 0; k--)
    {
        m_polys->destroyPolygon(polygonIds[k]);
    }
}
}   // namespace f4m_141f0ba40

// @f4 0x141f0baa0
// hkcdPlanarGeometry::keepPolygons   hkcdplanargeometry.cpp:1439
namespace f4m_141f0bab0 {
namespace hkcdPlanarGeometryPrimitives
{
template <int DataBits>
class Collection : public hkReferencedObject
{
public:
    void blockFree(hkUint32 index, hkUint32 size);

protected:
    enum : hkUint32
    {
        FREE_BLOCK = 0x80000000u,
        BLOCK_END = 0x40000000u,
        PAYLOAD_END = 0x20000000u
    };
    enum { SENTINEL_SIZE = 4 };
    __forceinline int getPrevAllocatedBlock(int index) const
    {
        do
        {
            const hkUint32 block = index;
            if (m_storage[block - 1] & FREE_BLOCK)
            {
                index -= m_storage[block - 2];
            }
            else
            {
                for (index -= 2; index >= 0 && !(m_storage[index] & BLOCK_END); --index)
                {
                }
                ++index;
            }
        } while (index > 0 && (m_storage[index] & FREE_BLOCK));
        return index;
    }

    __forceinline hkUint32 getPayloadSize(hkUint32 index) const
    {
        int end = index;
        const hkUint32* p = m_storage.begin() + index;
        do
        {
            ++end;
        } while (!(*p++ & PAYLOAD_END));
        return static_cast<hkUint32>(end - index);
    }

    hkArray<hkUint32, hkContainerHeapAllocator> m_storage;
};
}

class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<28>
{
public:
    struct PolygonIdDiscriminant;
    typedef hkHandle<hkUint32, 0, PolygonIdDiscriminant> PolygonId;

    __forceinline PolygonId getLastPolygon() const
    {
        return PolygonId(getPrevAllocatedBlock(m_storage.getSize() - SENTINEL_SIZE));
    }

    __forceinline PolygonId getPrevPolygon(PolygonId polygon) const
    {
        return PolygonId(getPrevAllocatedBlock(polygon.value()));
    }

    __forceinline void freePolygon(PolygonId polygon)
    {
        const hkUint32 index = polygon.value();
        blockFree(index, getPayloadSize(index));
    }
};

class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometryPlanesCollection;

class hkcdPlanarEntity : public hkReferencedObject
{
protected:
    hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;
};

class hkcdPlanarGeometry : public hkcdPlanarEntity
{
public:
    typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;
    void keepPolygons(const hkArray<PolygonId, hkContainerHeapAllocator>& polygonsToKeep);

private:
    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
    hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polygons;
};

// src: PC_PDB_2019 0x141f0bab0
void hkcdPlanarGeometry::keepPolygons(const hkArray<PolygonId, hkContainerHeapAllocator>& polygonsToKeep)
{
    PolygonId polygon = m_polygons->getLastPolygon();
    int keepIndex = polygonsToKeep.getSize() - 1;
    while (keepIndex >= 0)
    {
        if (!polygon.isValid())
        {
            return;
        }

        const PolygonId keep = polygonsToKeep[keepIndex];
        if (keep > polygon)
        {
            --keepIndex;
        }
        else if (keep == polygon)
        {
            --keepIndex;
            polygon = m_polygons->getPrevPolygon(polygon);
        }
        else
        {
            const PolygonId removed = polygon;
            polygon = m_polygons->getPrevPolygon(polygon);
            m_polygons->freePolygon(removed);
        }
    }

    while (polygon.isValid())
    {
        const PolygonId removed = polygon;
        polygon = m_polygons->getPrevPolygon(polygon);
        m_polygons->freePolygon(removed);
    }
}
}   // namespace f4m_141f0bab0

// @f4 0x141f0f5d0
// hkcdPlanarGeometry::collectUsedMaterialIds   hkcdplanargeometry.cpp:1523
namespace f4m_141f0f5e0 {
// Marks in a bit field every material id that a polygon of the geometry uses.

typedef unsigned int hkUint32;

class hkMemoryAllocator;

// src: Havok (class name)
struct hkContainerHeapAllocator;

// src: Havok (class name)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (class name)
template <class Array>
struct hkBitFieldStorage
{
    Array m_words;   // src: Havok
    int m_numBits;   // src: Havok
};

// src: Havok (class name)
template <class Storage>
class hkBitFieldBase
{
public:
    // Sets one bit.
    void set(int index)
    {
        m_storage.m_words[index >> 5] |= (1 << (index & 31));
    }

    Storage m_storage;   // src: Havok
};

// src: Havok (class name)
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > >
{
};

// src: Havok (class name)
template <class TYPE, TYPE INVALID_VALUE, class DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

// src: Havok (class name)
template <class T>
class hkRefPtr
{
public:
    T* operator->() const { return m_pntr; }

    T* m_pntr;
};

// src: Havok (class name)
class hkBaseObject
{
public:
    virtual ~hkBaseObject();
};

// src: Havok (class name)
class hkReferencedObject : public hkBaseObject
{
public:
    hkUint32 m_memSizeAndRefCount;
};

namespace hkcdPlanarGeometryPrimitives
{
    // src: RTTI (hkcdPlanarGeometryPrimitives::Collection<28>)
    template <int NBITS>
    class Collection : public hkReferencedObject
    {
    public:
        enum
        {
            IS_FREE_FLAG = 0x80000000,   // src: reasoned name
            END_FLAG = 0x40000000,       // src: reasoned name
            PADDING = 4                  // src: reasoned name
        };

        // Returns the address of the allocated element after the given one, or 0 when there is none.
        // src: reasoned name
        hkUint32 getNextElement(hkUint32 elementAddr) const
        {
            const hkUint32 maxAddr = m_storage.getSize() - PADDING;
            do
            {
                const hkUint32* element = &m_storage[elementAddr];
                if (!(element[0] & IS_FREE_FLAG))
                {
                    while (!(m_storage[elementAddr++] & END_FLAG))
                    {
                    }
                }
                else
                {
                    elementAddr += element[2];
                }
            } while (elementAddr < maxAddr && (m_storage[elementAddr] & IS_FREE_FLAG));
            return (elementAddr < maxAddr) ? elementAddr : 0;
        }

        hkArray<hkUint32, hkContainerHeapAllocator> m_storage;  // src: reasoned name
    };
}

// src: RTTI (class name)
class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<28>
{
public:
    struct PolygonIdDiscriminant;
    typedef hkHandle<hkUint32, 0, PolygonIdDiscriminant> PolygonId;

    enum
    {
        INVALID_MATERIAL_ID = 0x0FFFFFFF,   // src: reasoned name
        MATERIAL_MASK = 0x1FFFFFFF          // src: reasoned name
    };

    // src: reasoned name
    PolygonId getFirstPolygonId() const
    {
        PolygonId id = { getNextElement(0) };
        return id;
    }

    // src: reasoned name
    PolygonId getNextPolygonId(PolygonId polygonId) const
    {
        PolygonId id = { getNextElement(polygonId.m_value) };
        return id;
    }

    // src: reasoned name
    hkUint32 getMaterialId(PolygonId polygonId) const
    {
        return m_storage[polygonId.m_value] & MATERIAL_MASK;
    }
};

class hkcdPlanarGeometryPlanesCollection;

// src: RTTI (class name)
class hkcdPlanarEntity : public hkReferencedObject
{
public:
    void* m_debugger;   // src: reasoned name
};

// src: RTTI (class name)
class hkcdPlanarGeometry : public hkcdPlanarEntity
{
public:
    void collectUsedMaterialIds(hkBitField& usedMatIdsOut) const;

    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;     // src: PC_PDB_2019
    hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;     // src: PC_PDB_2019
};

// src: PC_PDB_2019 0x141f0f5e0
void hkcdPlanarGeometry::collectUsedMaterialIds(hkBitField& usedMatIdsOut) const
{
    for (hkcdPlanarGeometryPolygonCollection::PolygonId polygonId = m_polys->getFirstPolygonId(); polygonId.m_value;
         polygonId = m_polys->getNextPolygonId(polygonId))
    {
        const hkUint32 materialId = m_polys->getMaterialId(polygonId);
        if (materialId < hkcdPlanarGeometryPolygonCollection::INVALID_MATERIAL_ID)
        {
            usedMatIdsOut.set(materialId);
        }
    }
}
}   // namespace f4m_141f0f5e0

// @f4 0x141f10ce0
// hkcdPlanarGeometry::computePolygonApproxVertices   hkcdplanargeometry.cpp:1112
namespace f4m_141f10cf0 {
class hkcdPlanarEntityDebugger;

// Planar entity base: keeps a debugger reference.
// src: PDB 1.10.155
struct hkcdPlanarEntity : public hkReferencedObject
{
	hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;
};

struct hkcdPlanarGeometryPlanesCollection;

// Polygons are kept in one int array: a fixed header, then the boundary planes
// with the approx vertex computed for each corner next to them.
// src: PDB 1.10.155
struct hkcdPlanarGeometryPolygonCollection : public hkReferencedObject
{
	struct PolygonIdDiscriminant {};
	struct VertexIdDiscriminant {};

	typedef hkHandle<hkUint32, 0, PolygonIdDiscriminant> PolygonId;
	typedef hkHandle<hkUint32, 0x1FFFFFFF, VertexIdDiscriminant> VertexId;

	struct Polygon
	{
		enum
		{
			POSITIVE_CELL_ID_OFFSET = 1,
			NEGATIVE_CELL_ID_OFFSET = 2,
			SUPPORT_PLANE_ID_OFFSET = 3,
			BOUNDARY_PLANES_OFFSET  = 4,
		};

		// Set in the vertex id slot that follows the last boundary plane.
		enum { END_OF_POLYGON_FLAG = 0x20000000 };

		hkcdPlanarGeometryPrimitives::PlaneId getSupportPlaneId() const
		{
			return hkcdPlanarGeometryPrimitives::PlaneId((int)(m_supportId & hkcdPlanarGeometryPrimitives::PLANE_ID_MASK));
		}

		hkcdPlanarGeometryPrimitives::PlaneId getBoundaryPlaneId(int i) const
		{
			return hkcdPlanarGeometryPrimitives::PlaneId((int)((&m_supportId)[2 * i + 1] & hkcdPlanarGeometryPrimitives::PLANE_ID_MASK));
		}

		VertexId getVertexId(int i) const
		{
			return VertexId((int)((&m_supportId)[2 * i + 2] & hkcdPlanarGeometryPrimitives::PLANE_ID_MASK));
		}

		void setVertexId(int i, VertexId vertexId)
		{
			hkUint32& slot = (&m_supportId)[2 * i + 2];
			slot = (slot & ~(hkUint32)hkcdPlanarGeometryPrimitives::PLANE_ID_MASK) | (vertexId.m_value & hkcdPlanarGeometryPrimitives::PLANE_ID_MASK);
		}

		hkUint32 m_materialId;
		hkUint32 m_posCellId;
		hkUint32 m_negCellId;
		hkUint32 m_supportId;
	};

	hkArray<int, hkContainerHeapAllocator> m_storage;
};

// src: PDB 1.10.155
struct hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
	// Returns the plane of the given id, negated when the id has the flipped bit set.
	__forceinline void getPlane(hkcdPlanarGeometryPrimitives::PlaneId planeId, hkcdPlanarGeometryPrimitives::Plane& planeOut) const
	{
		const hkcdPlanarGeometryPrimitives::Plane& plane = m_planes[(int)planeId.m_value & ~(int)hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG];
		if (planeId.m_value & hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG)
		{
			planeOut.setOpposite(plane);
		}
		else
		{
			planeOut = plane;
		}
	}

	hkVector4f m_offsetAndScale;
	hkArray<hkcdPlanarGeometryPrimitives::Plane, hkContainerHeapAllocator> m_planes;
	hkcdPlanarGeometryPredicates::OrientationCacheBase<12>* m_cache;
	void* m_criticalAccess;
};

// src: PDB 1.10.155
struct hkcdPlanarGeometry : public hkcdPlanarEntity
{
	typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;
	typedef hkcdPlanarGeometryPolygonCollection::VertexId VertexId;
	typedef hkcdPlanarGeometryPolygonCollection::Polygon Polygon;
	typedef hkcdPlanarGeometryPrimitives::Plane Plane;
	typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

	struct VertexStorage : public hkReferencedObject, public hkArray<hkVector4d, hkContainerHeapAllocator>
	{
	};

	// Fills in the approx position of every corner of the given polygon.
	void computePolygonApproxVertices(const PolygonId& polyId);

	hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
	hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;
	hkRefPtr<VertexStorage> m_vertices;
};

// src: PC_PDB_2019 0x141f10cf0
void hkcdPlanarGeometry::computePolygonApproxVertices(const PolygonId& polyId)
{
	Plane planes[3];

	int* const storage = m_polys.val()->m_storage.begin();
	Polygon* const poly = (Polygon*)(storage + (int)polyId.m_value);

	// Each corner of the polygon has its boundary plane id followed by the id of
	// the approx vertex computed for it; the flag in a vertex id slot ends the list.
	// Q14: the slot counter runs in ints and is halved afterwards.
	const int* vertexSlot = storage + ((int)polyId.m_value + Polygon::SUPPORT_PLANE_ID_OFFSET);
	int numBounds = 0;
	while ((*vertexSlot & Polygon::END_OF_POLYGON_FLAG) == 0)
	{
		vertexSlot += 2;
		numBounds += 2;
	}
	numBounds >>= 1;

	const hkcdPlanarGeometryPlanesCollection* const planeCollection = m_planes.val();
	const PlaneId supportPlaneId = poly->getSupportPlaneId();

	// The corner of the last boundary is shared with the first one.
	PlaneId prevPlaneId = poly->getBoundaryPlaneId(numBounds - 1);

	planeCollection->getPlane(supportPlaneId, planes[0]);

	for (int bound = 0; bound < numBounds; ++bound)
	{
		const PlaneId planeId = poly->getBoundaryPlaneId(bound);
		if (poly->getVertexId(bound).m_value == VertexId::InvalidValue)
		{
			planeCollection->getPlane(prevPlaneId, planes[1]);
			planeCollection->getPlane(planeId, planes[2]);

			hkVector4d& approxVertex = m_vertices.val()->expandOne();
			hkcdPlanarGeometryPredicates::approximateIntersectionFast(planes, approxVertex);

			poly->setVertexId(bound, VertexId(m_vertices.val()->getSize() - 1));
		}
		prevPlaneId = planeId;
	}
}
}   // namespace f4m_141f10cf0

// @f4 0x141f132c0
// hkcdPlanarGeometry::copyVerticesCacheFrom   hkcdplanargeometry.cpp:1017
namespace f4m_141f132d0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct Object_141f132d0;
struct Object2_141f132d0;
struct Object3_141f132d0;
struct hkcdPlanarGeometry;
struct Object5_141f132d0;
struct Object6_141f132d0;
struct Object7_141f132d0;

struct Object_141f132d0
{
    uint8_t pad0[0x58];
    Object2_141f132d0* m58; // +0x58
};

struct Object2_141f132d0
{
    virtual void vf0();
    virtual Object3_141f132d0* vf1(int);
};

struct Object3_141f132d0
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    int m18; // +0x18
    unsigned int m1c; // +0x1c
};

struct hkcdPlanarGeometry
{
    void copyVerticesCacheFrom(Object5_141f132d0* other);
    uint8_t pad0[0x28];
    void* m28; // +0x28
};

struct Object5_141f132d0
{
    uint8_t pad0[0x28];
    Object6_141f132d0* m28; // +0x28
};

struct Object6_141f132d0
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object7_141f132d0
{
    void* m0; // +0x0
    int m8; // +0x8
};


extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char DAT_142ea19f8[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkArrayBase_append(void*, void*, void*, int);
extern "C" __declspec(dllimport) Object_141f132d0* __stdcall TlsGetValue(int);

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

// src: PC_PDB_2019 0x141f132d0
void hkcdPlanarGeometry::copyVerticesCacheFrom(Object5_141f132d0* other)
{
    Object_141f132d0* result = (Object_141f132d0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Object3_141f132d0* result2 = (Object3_141f132d0*)result->m58->vf1(0x20);
    Object3_141f132d0* value4;
    if (result2 != 0)
    {
        result2->m8 = 0xffff0001;
        result2->m10 = 0;
        result2->m18 = 0;
        result2->m1c = 0x80000000;
        result2->m0 = DAT_142ea19f8;
        value4 = result2;
    }
    else
    {
        value4 = 0;
    }
    if (this->m28 != 0 && (void*)this->m28 != (void*)value4)
    {
        HkRemoveReference(this->m28);
    }
    this->m28 = value4;
    Object7_141f132d0* value5 = 0;
    if (other->m28 != 0)
    {
        value5 = (Object7_141f132d0*)&other->m28->m10;
    }
    hkArrayBase_append(&value4->m10, hkContainerHeapAllocator_s_alloc, value5->m0, value5->m8);
}
}   // namespace f4m_141f132d0

// @f4 0x141f133c0
// hkMemoryAllocator::_bufAlloc<hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> >   hkmemoryallocator.h:187
namespace f4m_141f133d0 {
struct Object {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int* value);
};

void* hkMemoryAllocator_bufAlloc(Object* object, int& value)
{
    int scaled = value * 4;
    void* result = object->unknown018(&scaled);
    value = scaled / 4;
    return result;
}
}   // namespace f4m_141f133d0

// @f4 0x141f134e0
// hkMath::countLeadingZeros<unsigned __int64>   hkmathfuncs.h:1117
namespace f4m_141f134f0 {
typedef uint32_t hkUint32;
typedef uint64_t hkUint64;

// 0x55 / 0x33 / 0x0f in every byte (hkMath's popcount masks)
extern __declspec(align(16)) const hkUint32 DAT_142dbc110[4];
extern __declspec(align(16)) const hkUint32 DAT_142dbc100[4];
extern __declspec(align(16)) const hkUint32 DAT_142dbc0f0[4];

namespace hkMath
{
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline int countBitsSet(hkUint32 x)
    {
        const __m128i m1 = *reinterpret_cast<const __m128i*>(DAT_142dbc110);
        const __m128i m2 = *reinterpret_cast<const __m128i*>(DAT_142dbc100);
        __m128i x0 = _mm_cvtsi32_si128(int(x));
        __m128i y = _mm_srli_epi16(x0, 1);
        x0 = _mm_and_si128(x0, m1);
        y = _mm_and_si128(y, m1);
        x0 = _mm_add_epi8(y, x0);
        y = _mm_srli_epi16(x0, 2);
        x0 = _mm_and_si128(x0, m2);
        y = _mm_and_si128(y, m2);
        x0 = _mm_add_epi8(y, x0);
        y = _mm_srli_epi16(x0, 4);
        x0 = _mm_add_epi8(y, x0);
        x0 = _mm_and_si128(x0, *reinterpret_cast<const __m128i*>(DAT_142dbc0f0));
        x0 = _mm_sad_epu8(x0, _mm_setzero_si128());
        __m128i v = _mm_add_epi32(_mm_shuffle_epi32(x0, 0x4e), x0);
        return _mm_cvtsi128_si32(v);
    }

    template<typename T>
    int countLeadingZeros(T x);

    template<>
    __forceinline int countLeadingZeros<hkUint32>(hkUint32 x)
    {
        x |= x >> 1;
        x |= x >> 2;
        x |= x >> 4;
        x |= x >> 8;
        x |= x >> 16;
        return 32 - countBitsSet(x);
    }

    // Number of leading zero bits of a 64-bit value (64 for zero).
    // src: PC_PDB_2019 0x141f134f0
    template<>
    int countLeadingZeros<hkUint64>(hkUint64 x)
    {
        const int lo = countLeadingZeros<hkUint32>(hkUint32(x));
        const int hi = countLeadingZeros<hkUint32>(hkUint32(x >> 32));
        return (hi < 32) ? hi : 32 + lo;
    }
}
}   // namespace f4m_141f134f0

// @f4 0x141f13660
// hkcdMathErrorBoundsCalculator::Vector::dot<3>   hkcdmatherrorboundscalculator.inl:263
namespace f4m_141f13670 {
// src: PC_PDB_2019 0x141f13670
void hkcdMathErrorBoundsCalculator_Vector_dot3(const hkcdMathErrorBoundsCalculator::Vector& vA, const hkcdMathErrorBoundsCalculator::Vector& vB, hkcdMathErrorBoundsCalculator::Scalar& dotAB)
{
	hkcdMathErrorBoundsCalculator::Vector mAB;
	mAB.setMul(vA, vB);
	hkcdMathErrorBoundsCalculator::Scalar d;

	mAB.getComponent<0>(dotAB);
	mAB.getComponent<1>(d);
	dotAB.setAdd(d, dotAB);
	mAB.getComponent<2>(d);
	dotAB.setAdd(d, dotAB);
}
}   // namespace f4m_141f13670

// @f4 0x141f13870
// hkInt128Vector4::dot<3>   hkint128vector4.inl:212
namespace f4m_141f13880 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    unsigned char m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    unsigned char m20; // +0x20
};

void hkSimdInt_setAdd(void*, void*, void*);
void hkSimdInt_setMul(void*, void*, void*);

void* hkInt128Vector4_dot(Object2* apArg1, void* apArg2, Object* apArg3)
{
    unsigned char tmp[32];
    hkSimdInt_setMul(apArg2, apArg1, apArg3);
    hkSimdInt_setMul(tmp, &apArg1->m10, &apArg3->m10);
    hkSimdInt_setAdd(apArg2, apArg2, tmp);
    hkSimdInt_setMul(tmp, &apArg1->m20, &apArg3->m20);
    hkSimdInt_setAdd(apArg2, apArg2, tmp);
    return apArg2;
}
}   // namespace f4m_141f13880

// @f4 0x141f138f0
// hkInt128Vector4::dot<3>   hkint128vector4.inl:200
namespace f4m_141f13900 {
extern void hkSimdInt_setAdd(uint64_t, uint64_t, uint64_t);
extern void hkSimdInt_setMul_2(uint64_t, uint64_t, uint64_t);

uint64_t hkInt128Vector4_dot_2(int64_t argument1,uint64_t argument2,uint64_t *argument3)
{
  uint8_t buffer48 [32];
  uint8_t buffer28 [32];

  hkSimdInt_setMul_2((uint64_t)(argument2), (uint64_t)(argument1), (uint64_t)(*argument3));
  hkSimdInt_setMul_2((uint64_t)(buffer48), (uint64_t)(argument1 + 0x10), (uint64_t)(argument3[1]));
  hkSimdInt_setMul_2((uint64_t)(buffer28), (uint64_t)(argument1 + 0x20), (uint64_t)(argument3[2]));
  hkSimdInt_setAdd((uint64_t)(argument2), (uint64_t)(argument2), (uint64_t)(buffer48));
  hkSimdInt_setAdd((uint64_t)(argument2), (uint64_t)(argument2), (uint64_t)(buffer28));
  return argument2;
}
}   // namespace f4m_141f13900

// @f4 0x141f13ac0
// hkAllocateStack<hkHandle<unsigned int,536870911,hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant> >   hkmemoryrouter.h:372
namespace f4m_141f13ad0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter TLS slot
class hkLifoAllocator {
public:
    virtual ~hkLifoAllocator();
    void fastBlockFree(void* p, int numBytesIn) {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (static_cast<char*>(p) + numBytes == m_cur) && (m_firstNonLifoEnd != p))
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }
    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 15) & ~15;
        void* cur = m_cur;
        void* next = static_cast<char*>(cur) + numBytes;
        if (numBytes <= m_slabSize && next <= m_end) {
            m_cur = next;
            return cur;
        }
        return allocateFromNewSlab(numBytes);
    }
protected:
    void slowBlockFree(void* p, int numBytes);
    void* allocateFromNewSlab(int nbytes);
public:
    void* m_impl;              // 08
    int m_slabSize;            // 10
    void* m_cur;               // 18
    void* m_end;               // 20
    void* m_firstNonLifoEnd;   // 28
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }
    hkLifoAllocator m_stack;
};
template <typename T>
T* hkAllocateStack(int n, const char* what = 0) {
    (void)what;
    hkLifoAllocator& a = hkMemoryRouter::getInstance().stack();
    return static_cast<T*>(a.fastBlockAlloc((n * static_cast<int>(sizeof(T)) + 127) & ~127));
}
class hkcdPlanarGeometryPolygonCollection { public: struct VertexIdDiscriminant; };
template <class T, T INVALID, class D> struct hkHandle { T m_value; };
typedef hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant> VertexId;

// src: PC_PDB_2019 0x141f13ad0
template VertexId* hkAllocateStack<VertexId>(int n, const char* what);
}   // namespace f4m_141f13ad0

// @f4 0x141f13b10
// hkAllocateStack<hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> >   hkmemoryrouter.h:372
namespace f4m_141f13b20 {
// src: PC_PDB_2019 0x14159bb20 (twin 0x141f13b20)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc_141f13b20 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
};

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc_141f13b20* self, int size);

void* hkAllocateStack_f(int n, const char*) {
    StackAlloc_141f13b20* s = reinterpret_cast<StackAlloc_141f13b20*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 4 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(s, sz);
}
}   // namespace f4m_141f13b20

// @f4 0x141f13b60
// hkAllocateStack<enum hkcdPlanarGeometryPredicates::Orientation>   hkmemoryrouter.h:372
namespace f4m_141f13b70 {
// src: PC_PDB_2019 0x14159bb20 (twin 0x141f13b70)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc_141f13b70 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
};

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc_141f13b70* self, int size);

void* hkAllocateStack_2(int n, const char*) {
    StackAlloc_141f13b70* s = reinterpret_cast<StackAlloc_141f13b70*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 4 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(s, sz);
}
}   // namespace f4m_141f13b70

// @f4 0x141f13bb0
// hkDeallocateStack<hkHandle<unsigned int,536870911,hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant> >   hkmemoryrouter.h:385
namespace f4m_141f13bc0 {
// src: PC_PDB_2019 0x14159bc10 (twin 0x141f13bc0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc_141f13bc0 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void hkLifoAllocator_slowBlockFree(StackAlloc_141f13bc0* self, void* ptr, int size);

void hkDeallocateStack_f(void* ptr, int n) {
    int sz = (n * 4 + 0x7f) & ~0x7f;
    StackAlloc_141f13bc0* s = reinterpret_cast<StackAlloc_141f13bc0*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace f4m_141f13bc0

// @f4 0x141f13c20
// hkDeallocateStack<hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> >   hkmemoryrouter.h:385
namespace f4m_141f13c30 {
// src: PC_PDB_2019 0x14159bc10 (twin 0x141f13c30)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc_141f13c30 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void hkLifoAllocator_slowBlockFree(StackAlloc_141f13c30* self, void* ptr, int size);

void hkDeallocateStack_2(void* ptr, int n) {
    int sz = (n * 4 + 0x7f) & ~0x7f;
    StackAlloc_141f13c30* s = reinterpret_cast<StackAlloc_141f13c30*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace f4m_141f13c30

// @f4 0x141f13c90
// hkDeallocateStack<enum hkcdPlanarGeometryPredicates::Orientation>   hkmemoryrouter.h:385
namespace f4m_141f13ca0 {
// src: PC_PDB_2019 0x14159bc10 (twin 0x141f13ca0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc_141f13ca0 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void hkLifoAllocator_slowBlockFree(StackAlloc_141f13ca0* self, void* ptr, int size);

void hkDeallocateStack_3(void* ptr, int n) {
    int sz = (n * 4 + 0x7f) & ~0x7f;
    StackAlloc_141f13ca0* s = reinterpret_cast<StackAlloc_141f13ca0*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace f4m_141f13ca0

// @f4 0x141f156d0
// hkInt128Vector4::setFlipSign<3>   hksseint128vector4.inl:32
namespace f4m_141f156e0 {
// src: PC_PDB_2019 0x141f156e0

void (hkInt128Vector4::* g_flip3)(
    hkInt128Vector4Parameter,
    hkVector4fComparisonParameter) = &hkInt128Vector4::setFlipSign<3>;
}   // namespace f4m_141f156e0

// @f4 0x141f15870
// hkInt128Vector4::setMul<3>   hkint128vector4.inl:174
namespace f4m_141f15880 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    unsigned char m20; // +0x20
};

void hkSimdInt_setMul_3(void*, void*, void*);

void hkInt128Vector4_setMul(Object2* apArg1, void* apArg2, Object* apArg3)
{
    hkSimdInt_setMul_3(apArg1, apArg2, apArg3->m0);
    hkSimdInt_setMul_3(&apArg1->m10, apArg2, apArg3->m8);
    hkSimdInt_setMul_3(&apArg1->m20, apArg2, apArg3->m10);
}
}   // namespace f4m_141f15880

// @f4 0x141f158c0
// hkInt128Vector4::setMul<3>   hkint128vector4.inl:123
namespace f4m_141f158d0 {
// src: PC_PDB_2019 0x141f158d0
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_3[16 * 4]; }
#define g_vectorfConstants g_vectorfConstants_f
#define g_vectordConstants g_vectordConstants_f

void (hkInt128Vector4::*force_setMul3)(const hkInt64Vector4&, const hkInt64Vector4&) = &hkInt128Vector4::setMul<3>;
}   // namespace f4m_141f158d0

// @f4 0x141f16420
// hkInt128Vector4::setSub<3>   hkint128vector4.inl:182
namespace f4m_141f16430 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    unsigned char m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    unsigned char m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    unsigned char m20; // +0x20
};

void hkSimdInt_setSub(void*, void*, void*);

void hkInt128Vector4_setSub(Object3* apArg1, Object2* apArg2, Object* apArg3)
{
    hkSimdInt_setSub(apArg1, apArg2, apArg3);
    hkSimdInt_setSub(&apArg1->m10, &apArg2->m10, &apArg3->m10);
    hkSimdInt_setSub(&apArg1->m20, &apArg2->m20, &apArg3->m20);
}
}   // namespace f4m_141f16430

// @f4 0x141f16470
// hkInt64Vector4::setUnsignedMul_128<2>   hksseint64vector4.inl:578
namespace f4m_141f16480 {
// The low 32 bits of each 64-bit lane.
static inline __m128i lowHalves(__m128i v)
{
    return _mm_srli_epi64(_mm_slli_epi64(v, 32), 32);
}

// Full 128-bit products of the unsigned 64-bit lanes 1 and 3 of origA and origB: lane 3 goes to zw, lane 1 to xy,
// each as (high, low).
// hkInt64Vector4::setUnsignedMul_128<2> (PC_PDB_2019): hkInt64Vector4 is only declared in the shared header, so the
// vectors are taken as their hkQuadUlong storage.
void hkInt64Vector4_setUnsignedMul_128(hkQuadUlong* result, const hkQuadUlong& origA, const hkQuadUlong& origB)
{
    const __m128i a = _mm_castpd_si128(_mm_unpackhi_pd(_mm_castsi128_pd(origA.zw), _mm_castsi128_pd(origA.xy)));
    const __m128i b = _mm_castpd_si128(_mm_unpackhi_pd(_mm_castsi128_pd(origB.zw), _mm_castsi128_pd(origB.xy)));

    const __m128i ll = _mm_mul_epu32(b, a);
    const __m128i aHi = _mm_srli_epi64(a, 32);
    const __m128i bHi = _mm_srli_epi64(b, 32);
    const __m128i hh = _mm_mul_epu32(bHi, aHi);
    const __m128i hl = _mm_mul_epu32(aHi, b);
    const __m128i lh = _mm_mul_epu32(bHi, a);

    const __m128i mid = _mm_add_epi64(_mm_add_epi64(lowHalves(lh), lowHalves(hl)), _mm_srli_epi64(ll, 32));
    const __m128i high = _mm_add_epi64(_mm_add_epi64(_mm_add_epi64(hh, _mm_srli_epi64(hl, 32)), _mm_srli_epi64(lh, 32)),
                                       _mm_srli_epi64(mid, 32));
    const __m128i low = _mm_or_si128(lowHalves(ll), _mm_slli_epi64(mid, 32));

    result->xy = _mm_castps_si128(_mm_shuffle_ps(_mm_castsi128_ps(high), _mm_castsi128_ps(low), 0xee));
    result->zw = _mm_castps_si128(_mm_shuffle_ps(_mm_castsi128_ps(high), _mm_castsi128_ps(low), 0x44));
}
}   // namespace f4m_141f16480

// @f4 0x141f16610
// hkInt128Vector4::subMul<3>   hkint128vector4.inl:190
namespace f4m_141f16620 {
extern void hkSimdInt_setMul_3(uint64_t, uint64_t, uint64_t);
extern void hkSimdInt_setSub(uint64_t, uint64_t, uint64_t);

void hkInt128Vector4_subMul(int64_t argument1,uint64_t argument2,uint64_t *argument3)
{
  uint8_t buffer48 [16];
  uint8_t buffer38 [16];
  uint8_t buffer28 [32];

  hkSimdInt_setMul_3((uint64_t)(buffer48), (uint64_t)(argument2), (uint64_t)(*argument3));
  hkSimdInt_setMul_3((uint64_t)(buffer38), (uint64_t)(argument2), (uint64_t)(argument3[1]));
  hkSimdInt_setMul_3((uint64_t)(buffer28), (uint64_t)(argument2), (uint64_t)(argument3[2]));
  hkSimdInt_setSub((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(buffer48));
  hkSimdInt_setSub((uint64_t)(argument1 + 0x10), (uint64_t)(argument1 + 0x10), (uint64_t)(buffer38));
  hkSimdInt_setSub((uint64_t)(argument1 + 0x20), (uint64_t)(argument1 + 0x20), (uint64_t)(buffer28));
  return;
}
}   // namespace f4m_141f16620

// @f4 0x141f166d0
// hkcdPlanarGeometryPredicates::OrientationCacheBase<12>::OrientationCacheBase<12>   hkcdplanargeometrypredicates.inl:392
namespace f4m_141f166e0 {
class Allocator;
struct HashSlot_141f17e60;
struct HashTable_141f17e60;

struct Scratch_141f166e0
{
    __m128i* data;                    
    int count;                        
    union {
        uint32_t initFlags;           
        int flags;                    
    };
    __m128i unk10;                    
    void* unk20;                      
};

extern __m128i DAT_142ea1ad0;
extern __m128i DAT_142ea1b10;
extern Allocator hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(HashSlot_141f17e60*,void*,HashTable_141f17e60*,int,int);

Scratch_141f166e0* hkcdPlanarGeometryPredicates_OrientationCacheBase_ctor(Scratch_141f166e0* scratch)
{
    uint32_t local;
    __m128i initialValue = DAT_142ea1ad0;
    scratch->initFlags = 0x80000000;
    (&scratch->data)[0] = 0;
    scratch->count = 0;
    scratch->unk20 = 0;
    __m128i pattern = DAT_142ea1b10;
    scratch->unk10 = initialValue;

    int masked = scratch->flags & 0x3fffffff;
    if (masked < 0x1000)
    {
        int doubled = masked + masked;
        int capacity = doubled > 0x1000 ? doubled : 0x1000;
        hkArrayUtil_reserve((HashSlot_141f17e60*)&local, reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc), (HashTable_141f17e60*)scratch, capacity, 16);
    }

    int index = scratch->count;
    int remaining = 0x1000 - index;
    __m128i* p = scratch->data + index;
    int64_t n = remaining;
    if (remaining > 0)
    {
        do
        {
            if (p)
                *p = pattern;
            ++p;
            --n;
        } while (n != 0);
    }
    scratch->count = 0x1000;
    return scratch;
}
}   // namespace f4m_141f166e0

// @f4 0x141f167b0
// hkArray<hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>,hkContainerHeapAllocator>::hkArray<hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscr   hkarray.inl:540
namespace f4m_141f167c0 {
// The heap every buffer's block comes from.
class Allocator;

extern Allocator hkContainerHeapAllocator_s_alloc;

// The heap's interface as this function uses it: a virtual buffer request that
// takes the wanted byte count and writes back the byte count it handed out.
class BufferHeap_141f167c0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* unk18(int& byteCount);
};

// A block of 32-bit items with its item count and its capacity, whose top bit
// says the block is not the array's to free.
struct ItemArray_141f167c0 {
    enum { kNotOwned = 0x80000000 };

    // Requests room for count items; count comes back as the room really given.
    static uint32_t* Allocate(BufferHeap_141f167c0& heap, int& count)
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
ItemArray_141f167c0* hkArray_ctor(ItemArray_141f167c0* array, int count)
{
    array->data = 0;
    array->size = 0;
    array->capacityAndFlags = static_cast<int>(ItemArray_141f167c0::kNotOwned);
    int size = count;
    uint32_t* block = count != 0
        ? ItemArray_141f167c0::Allocate(*reinterpret_cast<BufferHeap_141f167c0*>(&hkContainerHeapAllocator_s_alloc), count)
        : 0;
    array->size = size;
    array->data = block;
    array->capacityAndFlags = count != 0 ? count : static_cast<int>(ItemArray_141f167c0::kNotOwned);
    return array;
}
}   // namespace f4m_141f167c0

// @f4 0x141f16a50
// hkLocalBuffer<hkHandle<unsigned int,536870911,hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant> >::hkLocalBuffer<hkHandle<unsigned int,536870911,hkcdPlanarGeometryPolygonCollection::VertexIdD   hklocalbuffer.h:69
namespace f4m_141f16a60 {
// src: PC_PDB_2019 0x141f16a60
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
class hkLifoAllocator {
public:
  char pad[0x10];
  int m_slabSize;
  char* m_cur;
  char* m_end;
  void* callSlab(int size) { return allocateFromNewSlab(size); }
protected:
  void* allocateFromNewSlab(int size);
};
struct hkLocalBuffer { void* m_data; int m_size; };
hkLocalBuffer* hkLocalBuffer_ctor(hkLocalBuffer* self, int capacity, const char* what)
{
  hkLifoAllocator* a = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
  int sz = (capacity * 4 + 0x7f) & 0xffffff80;
  char* cur = a->m_cur;
  char* next = cur + sz;
  void* p;
  if (sz > a->m_slabSize || next > a->m_end)
    p = a->callSlab(sz);
  else {
    a->m_cur = next;
    p = cur;
  }
  self->m_data = p;
  self->m_size = capacity;
  return self;
}
}   // namespace f4m_141f16a60

// @f4 0x141f16ab0
// hkLocalBuffer<hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> >::hkLocalBuffer<hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> >   hklocalbuffer.h:69
namespace f4m_141f16ac0 {
// src: PC_PDB_2019 0x141f16ac0
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
class hkLifoAllocator {
public:
  char pad[0x10];
  int m_slabSize;
  char* m_cur;
  char* m_end;
  void* callSlab(int size) { return allocateFromNewSlab(size); }
protected:
  void* allocateFromNewSlab(int size);
};
struct hkLocalBuffer { void* m_data; int m_size; };
hkLocalBuffer* hkLocalBuffer_ctor_2(hkLocalBuffer* self, int capacity, const char* what)
{
  hkLifoAllocator* a = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
  int sz = (capacity * 4 + 0x7f) & 0xffffff80;
  char* cur = a->m_cur;
  char* next = cur + sz;
  void* p;
  if (sz > a->m_slabSize || next > a->m_end)
    p = a->callSlab(sz);
  else {
    a->m_cur = next;
    p = cur;
  }
  self->m_data = p;
  self->m_size = capacity;
  return self;
}
}   // namespace f4m_141f16ac0

// @f4 0x141f16b10
// hkLocalBuffer<enum hkcdPlanarGeometryPredicates::Orientation>::hkLocalBuffer<enum hkcdPlanarGeometryPredicates::Orientation>   hklocalbuffer.h:69
namespace f4m_141f16b20 {
// src: PC_PDB_2019 0x141f16b20
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
class hkLifoAllocator {
public:
  char pad[0x10];
  int m_slabSize;
  char* m_cur;
  char* m_end;
  void* callSlab(int size) { return allocateFromNewSlab(size); }
protected:
  void* allocateFromNewSlab(int size);
};
struct hkLocalBuffer { void* m_data; int m_size; };
hkLocalBuffer* hkLocalBuffer_ctor_3(hkLocalBuffer* self, int capacity, const char* what)
{
  hkLifoAllocator* a = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
  int sz = (capacity * 4 + 0x7f) & 0xffffff80;
  char* cur = a->m_cur;
  char* next = cur + sz;
  void* p;
  if (sz > a->m_slabSize || next > a->m_end)
    p = a->callSlab(sz);
  else {
    a->m_cur = next;
    p = cur;
  }
  self->m_data = p;
  self->m_size = capacity;
  return self;
}
}   // namespace f4m_141f16b20

// @f4 0x141f16ee0
// hkArray<hkHandle<unsigned int,536870911,hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant>,hkContainerHeapAllocator>::~hkArray<hkHandle<unsigned int,536870911,hkcdPlanarGeometryPolygonCollecti   hkarray.inl:533
namespace f4m_141f16ef0 {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void hkArray_dtor(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141f16ef0

// @f4 0x141f16f40
// hkArray<hkFindUniquePositionsUtil::Entry,hkContainerHeapAllocator>::~hkArray<hkFindUniquePositionsUtil::Entry,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141f16f50 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f16f50)

struct hkMemoryAllocator_141f16f50 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141f16f50 {
    uint64_t f;
};

template <typename T>
struct hkArray_141f16f50 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f16f50*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f16f50<Elem_141f16f50>;
}   // namespace f4m_141f16f50

// @f4 0x141f16fa0
// hkArray<hkIntVector,hkContainerHeapAllocator>::~hkArray<hkIntVector,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141f16fb0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f16fb0)

struct hkMemoryAllocator_141f16fb0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141f16fb0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141f16fb0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f16fb0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f16fb0<Elem_141f16fb0>;
}   // namespace f4m_141f16fb0

// @f4 0x141f17000
// hkArray<hkVector4d,hkContainerHeapAllocator>::~hkArray<hkVector4d,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141f17010 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f17010)

struct hkMemoryAllocator_141f17010 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141f17010 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141f17010 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f17010*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f17010<Elem_141f17010>;
}   // namespace f4m_141f17010

// @f4 0x141f17060
// hkArray<enum hkcdPlanarGeometryPredicates::Orientation,hkContainerHeapAllocator>::~hkArray<enum hkcdPlanarGeometryPredicates::Orientation,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141f17070 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f17070)

struct hkMemoryAllocator_141f17070 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141f17070 {
    uint32_t f;
};

template <typename T>
struct hkArray_141f17070 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f17070*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f17070<Elem_141f17070>;
}   // namespace f4m_141f17070

// @f4 0x141f17110
// hkInplaceArray<hkHandle<unsigned int,536870911,hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant>,128,hkContainerHeapAllocator>::~hkInplaceArray<hkHandle<unsigned int,536870911,hkcdPlanarGeome   hkarray.h:389
namespace f4m_141f17120 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f17120)

struct hkMemoryAllocator_141f17120 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141f17120 {
    uint32_t f;
};

template <typename T>
struct hkArray_141f17120 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f17120*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f17120<Elem_141f17120>;
}   // namespace f4m_141f17120

// @f4 0x141f17170
// hkInplaceArray<hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>,128,hkContainerHeapAllocator>::~hkInplaceArray<hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimi   hkarray.h:389
namespace f4m_141f17180 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f17180)

struct hkMemoryAllocator_141f17180 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141f17180 {
    uint32_t f;
};

template <typename T>
struct hkArray_141f17180 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f17180*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f17180<Elem_141f17180>;
}   // namespace f4m_141f17180

// @f4 0x141f171d0
// hkInplaceArray<enum hkcdPlanarGeometryPredicates::Orientation,128,hkContainerHeapAllocator>::~hkInplaceArray<enum hkcdPlanarGeometryPredicates::Orientation,128,hkContainerHeapAllocator>   hkarray.h:389
namespace f4m_141f171e0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f171e0)

struct hkMemoryAllocator_141f171e0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141f171e0 {
    uint32_t f;
};

template <typename T>
struct hkArray_141f171e0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f171e0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f171e0<Elem_141f171e0>;
}   // namespace f4m_141f171e0

// @f4 0x141f17230
// hkLocalBuffer<hkHandle<unsigned int,536870911,hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant> >::~hkLocalBuffer<hkHandle<unsigned int,536870911,hkcdPlanarGeometryPolygonCollection::VertexId   hklocalbuffer.h:76
namespace f4m_141f17240 {
extern DWORD hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator
{
public:
    class Implementation;
    Implementation* m_impl;
    void* m_slabAllocator;
    int m_slabSize;
    char* m_cur;
    char* m_end;
    char* m_firstNonLifoEnd;

protected:
    void slowBlockFree(void* p, int numBytes);

public:
    void blockFree(void* p, int numBytes)
    {
        int alignedSize = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize &&
            static_cast<char*>(p) + alignedSize == m_cur &&
            m_firstNonLifoEnd != p)
            m_cur = static_cast<char*>(p);
        else
            slowBlockFree(p, alignedSize);
    }
};

template <typename T>
class hkFixedArray
{
protected:
    T* m_data;
    int m_size;
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    ~hkLocalBuffer();
};

namespace hkcdPlanarGeometryPolygonCollection
{
    struct VertexIdDiscriminant
    {
    };
}

template <typename T, unsigned int N, typename D>
struct hkHandle
{
    unsigned int m_id;
};

// src: PC_PDB_2019 0x141f17240
template <>
hkLocalBuffer<hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant> >::~hkLocalBuffer()
{
    int numBytes = (m_size * static_cast<int>(sizeof(hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant>)) + 127) & ~127;
    hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant>* p = m_data;
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator->blockFree(p, numBytes);
}
}   // namespace f4m_141f17240

// @f4 0x141f172a0
// hkLocalBuffer<hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> >::~hkLocalBuffer<hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> >   hklocalbuffer.h:76
namespace f4m_141f172b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter TLS slot
class hkLifoAllocator {
public:
    virtual ~hkLifoAllocator();
    void fastBlockFree(void* p, int numBytesIn) {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (static_cast<char*>(p) + numBytes == m_cur) && (m_firstNonLifoEnd != p))
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }
protected:
    void slowBlockFree(void* p, int numBytes);
public:
    void* m_impl;              // 08
    int m_slabSize;            // 10
    void* m_cur;               // 18
    void* m_end;               // 20
    void* m_firstNonLifoEnd;   // 28
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }
    hkLifoAllocator m_stack;
};
template <typename T>
inline void hkDeallocateStack(T* p, int n) {
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * static_cast<int>(sizeof(T)) + 127) & ~127);
}
template <class T> class hkFixedArray { public: T* m_data; int m_size; };
template <class T>
class hkLocalBuffer : public hkFixedArray<T> {
public:
    ~hkLocalBuffer();
};
namespace hkcdPlanarGeometryPrimitives { struct PlaneIdDiscriminant {}; }
template <class T, T INVALID, class D> struct hkHandle { T m_value; };
typedef hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;

// src: PC_PDB_2019 0x141f172b0
template <>
hkLocalBuffer<PlaneId>::~hkLocalBuffer() {
    hkDeallocateStack(this->m_data, this->m_size);
}
}   // namespace f4m_141f172b0

// @f4 0x141f17310
// hkLocalBuffer<enum hkcdPlanarGeometryPredicates::Orientation>::~hkLocalBuffer<enum hkcdPlanarGeometryPredicates::Orientation>   hklocalbuffer.h:76
namespace f4m_141f17320 {
extern "C" __declspec(dllimport) void* TlsGetValue(uint32_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;

class hkcdPlanarGeometryPredicates {
public:
    enum Orientation : int;
};

class hkLifoAllocator {
public:
    void* m_field00;
    void* m_field08;
    int m_slabLimit;
    char* m_top;
    void* m_field20;
    char* m_bottom;

protected:
    template <class T> friend class hkLocalBuffer;
    void slowBlockFree(void* block, int size);
};

template <class T>
class hkFixedArray {
public:
    T* m_data;
    int m_size;
};

template <class T>
class hkLocalBuffer : public hkFixedArray<T> {
public:
    ~hkLocalBuffer();
};

// src: PC_PDB_2019 0x141f17320
template <>
hkLocalBuffer<hkcdPlanarGeometryPredicates::Orientation>::~hkLocalBuffer()
{
    int count = this->m_size;
    char* data = (char*)this->m_data;
    int bytes = (count * 4 + 127) & ~127;
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int alignedBytes = (bytes + 15) & ~15;
    if (bytes <= allocator->m_slabLimit && data + alignedBytes == allocator->m_top && allocator->m_bottom != data) {
        allocator->m_top = data;
    } else {
        allocator->slowBlockFree(data, alignedBytes);
    }
}
}   // namespace f4m_141f17320

// @f4 0x141f17380
// hkPointerMap<unsigned int,int,hkContainerHeapAllocator>::~hkPointerMap<unsigned int,int,hkContainerHeapAllocator>   hkpointermap.h:123
namespace f4m_141f17390 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor(void*);
void hkMapBase_clearAndDeallocate(void*, void*);

void hkPointerMap_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(apArg1);
}
}   // namespace f4m_141f17390

// @f4 0x141f173b0
// hkRefPtr<hkcdPlanarGeometry::VertexStorage>::~hkRefPtr<hkcdPlanarGeometry::VertexStorage>   hkrefptr.inl:61
namespace f4m_141f173c0 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_141f173c0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141f173c0();
};

hkRefPtr_141f173c0::~hkRefPtr_141f173c0() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_141f173c0

// @f4 0x141f17410
// hkRefPtr<hkcdPlanarGeometryPlanesCollection>::~hkRefPtr<hkcdPlanarGeometryPlanesCollection>   hkrefptr.inl:61
namespace f4m_141f17420 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void v1();
    virtual void v2();
    virtual void deleteThisReferencedObject() const;   // 18
    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long lOld, lNew;
            do {
                lOld = m_refCountWord;
                lNew = (((lOld - 1) ^ lOld) & 0xffff) ^ lOld;
            } while (_InterlockedCompareExchange(&m_refCountWord, lNew, lOld) != lOld);
            if (static_cast<uint16_t>(lNew) == 0)
                deleteThisReferencedObject();
        }
    }
    union {
        mutable volatile long m_refCountWord;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

template <class T>
class hkRefPtr {
public:
    ~hkRefPtr();
    T* m_pntr;
};

class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject {};

// src: PC_PDB_2019 0x141f17420
template <>
hkRefPtr<hkcdPlanarGeometryPlanesCollection>::~hkRefPtr() {
    if (m_pntr)
        m_pntr->removeReference();
    m_pntr = 0;
}
}   // namespace f4m_141f17420

// @f4 0x141f17470
// hkcdPlanarGeometry::VertexStorage::~VertexStorage   hkcdplanargeometry.h:38
namespace f4m_141f17480 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142ea19f8[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];

void* hkcdPlanarGeometry_VertexStorage_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142ea19f8;
    int value = (&apArg1->m1c)[0];
    apArg1->m18 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m10, (value & 0x3fffffff) * 0x20);
    }
    apArg1->m10 = 0;
    apArg1->m1c = 0x80000000;
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141f17480

// @f4 0x141f174e0
// hkFindUniquePositionsUtil::~hkFindUniquePositionsUtil
namespace f4m_141f174f0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    void* m20; // +0x20
    int m28; // +0x28
    int m2c; // +0x2c
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor(void*);
void hkMapBase_clearAndDeallocate(void*, void*);

void hkFindUniquePositionsUtil_dtor(Object* apArg1)
{
    int value = apArg1->m2c;
    apArg1->m28 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m20, (value & 0x3fffffff) * 8);
    }
    apArg1->m20 = 0;
    apArg1->m2c = 0x80000000;
    hkMapBase_clearAndDeallocate(&apArg1->m10, &hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(&apArg1->m10);
    int value5 = apArg1->mc;
    apArg1->m8 = 0;
    if (value5 >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m0, (value5 & 0x3fffffff) * 0x10);
    }
    apArg1->m0 = 0;
    apArg1->mc = 0x80000000;
}
}   // namespace f4m_141f174f0

// @f4 0x141f17590
// hkcdPlanarGeometryPredicates::OrientationCacheBase<12>::operator new   hkcdplanargeometrypredicates.h:65
namespace f4m_141f175a0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkcdPlanarGeometryPredicates_OrientationCacheBase_op_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x30));
  return;
}
}   // namespace f4m_141f175a0

// @f4 0x141f175c0
// hkcdPlanarGeometry::VertexStorage::operator new   hkcdplanargeometry.h:35
namespace f4m_141f175d0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkcdPlanarGeometry_VertexStorage_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141f175d0

// @f4 0x141f175f0
// hkcdPlanarGeometry::VertexStorage::operator delete   hkcdplanargeometry.h:35
namespace f4m_141f17600 {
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

void hkcdPlanarGeometry_VertexStorage_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141f17600

// @f4 0x141f17640
// hkcdPlanarGeometry::operator delete   hkcdplanargeometry.h:22
namespace f4m_141f17650 {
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

void hkcdPlanarGeometry_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141f17650

// @f4 0x141f176d0
// hkRefPtr<hkcdPlanarGeometry::VertexStorage>::operator=   hkrefptr.inl:109
namespace f4m_141f176e0 {
// src: PC_PDB_2019 0x141f176e0

// Havok's reference-counted base object. The reference count and the
// memory-size flags share one 32-bit word at +0x8.
class hkReferencedObject
{
public:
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

    void removeReference()
    {
        if (m_memSizeAndFlags == 0)
            return;

        long oldValue;
        long newValue;
        do
        {
            oldValue = m_referenceCountAndFlags;
            newValue = (long)(((unsigned long)oldValue & 0xffff0000UL) |
                              (((unsigned long)oldValue - 1) & 0xffffUL));
        } while (_InterlockedCompareExchange(&m_referenceCountAndFlags, newValue, oldValue) != oldValue);

        if ((unsigned short)newValue == 0)
            deleteThisReferencedObject();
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

namespace hkcdPlanarGeometry
{
    // The planar geometry's vertex storage; only the base reference handling is used here.
    struct VertexStorage : public hkReferencedObject
    {
    };
}

// A counted pointer to a Havok object.
template <typename T>
class hkRefPtr
{
public:
    void operator=(T* e);

    T* m_pntr;
};

template <typename T>
void hkRefPtr<T>::operator=(T* e)
{
    if (e != 0)
        e->addReference();
    if (m_pntr != 0)
        m_pntr->removeReference();
    m_pntr = e;
}

template class hkRefPtr<hkcdPlanarGeometry::VertexStorage>;
}   // namespace f4m_141f176e0

// @f4 0x141f17760
// hkRefPtr<hkcdPlanarGeometryPlanesCollection>::operator=   hkrefptr.inl:109
namespace f4m_141f17770 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj_141f17770 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141f17770
template <>
void hkRefPtr<Obj_141f17770>::operator=(Obj_141f17770* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141f17770

// @f4 0x141f17980
// hkcdPlanarGeometry::VertexStorage::`scalar deleting destructor'
namespace f4m_141f17990 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

struct Object3
{
    uint8_t pad0[0x58];
    Object4* m58; // +0x58
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142ea19f8[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

void* hkcdPlanarGeometry_VertexStorage_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ea19f8;
    int value = (&apArg1->m1c)[0];
    apArg1->m18 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m10, (value & 0x3fffffff) * 0x20);
    }
    apArg1->m10 = 0;
    apArg1->m1c = 0x80000000;
    apArg1->m0 = DAT_142c4a7c0;
    if ((apArg2 & 1) != 0)
    {
        int value3 = 0x20;
        if (apArg1->ma != 0xffff)
        {
            value3 = apArg1->ma;
        }
        Object3* result2 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result2->m58->vf2(apArg1, value3);
    }
    return apArg1;
}
}   // namespace f4m_141f17990

// @f4 0x141f17a30
// hkcdPlanarGeometry::`scalar deleting destructor'
namespace f4m_141f17a40 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkcdPlanarGeometry_dtor(void* self);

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

hkObj* target_141f17a40(hkObj* self, uint32_t flags) {
    hkcdPlanarGeometry_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141f17a40

// @f4 0x141f17a90
// hkArrayBase<hkVector4d>::_append   hkarray.inl:406
namespace f4m_141f17aa0 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    template<typename T>
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }
};

struct hkQuadDouble64
{
    __m128d xy;
    __m128d zw;
};

class __declspec(align(32)) hkVector4d
{
public:
    void operator=(const hkVector4d& v) { m_quad = v.m_quad; }
    hkQuadDouble64 m_quad;
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // src: PC_PDB_2019 0x141f17aa0
    void _append(hkMemoryAllocator& alloc, const T* a, int numtoinsert)
    {
        const int newsize = m_size + numtoinsert;
        if (newsize > getCapacity())
        {
            _reserve(alloc, newsize);
        }
        hkArrayUtil::copy<T>(m_data + m_size, a, numtoinsert);
        m_size = newsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkVector4d>::_append(hkMemoryAllocator& alloc, const hkVector4d* a, int numtoinsert);
}   // namespace f4m_141f17aa0

// @f4 0x141f17b40
// hkArrayBase<hkHandle<unsigned int,536870911,hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant> >::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141f17b50 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141f17b50)

struct hkMemoryAllocator_141f17b50 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141f17b50 {
    uint32_t f;
};

template <typename T>
struct hkArrayBase_141f17b50 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141f17b50& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141f17b50<Elem_141f17b50>;
}   // namespace f4m_141f17b50

// @f4 0x141f17ba0
// hkArrayBase<hkFindUniquePositionsUtil::Entry>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141f17bb0 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141f17bb0

// @f4 0x141f17c00
// hkArrayBase<hkIntVector>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141f17c10 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141f17c10)

struct hkMemoryAllocator_141f17c10 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141f17c10 {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase_141f17c10 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141f17c10& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141f17c10<Elem_141f17c10>;
}   // namespace f4m_141f17c10

// @f4 0x141f17c60
// hkArrayBase<hkVector4d>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141f17c70 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141f17c70)

struct hkMemoryAllocator_141f17c70 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141f17c70 {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase_141f17c70 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141f17c70& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141f17c70<Elem_141f17c70>;
}   // namespace f4m_141f17c70

// @f4 0x141f17cc0
// hkArrayBase<enum hkcdPlanarGeometryPredicates::Orientation>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141f17cd0 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141f17cd0)

struct hkMemoryAllocator_141f17cd0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141f17cd0 {
    uint32_t f;
};

template <typename T>
struct hkArrayBase_141f17cd0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141f17cd0& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141f17cd0<Elem_141f17cd0>;
}   // namespace f4m_141f17cd0

// @f4 0x141f17d20
// hkArrayBase<hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> >::_expandBy   hkarray.inl:351
namespace f4m_141f17d30 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Appends n uninitialized elements and returns the first (POD).
    // src: PC_PDB_2019 0x141f17d30
    T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

namespace hkcdPlanarGeometryPrimitives
{
    struct PlaneIdDiscriminant;
}

typedef hkHandle<unsigned int, 0x0FFFFFFF, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;

template PlaneId* hkArrayBase<PlaneId>::_expandBy(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_141f17d30

// @f4 0x141f17d90
// hkArrayBase<hkVector4d>::_expandOne   hkarray.inl:361
namespace f4m_141f17da0 {
struct EntryArray_141f1d1c0;

struct Object_141f17da0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct EntryArray_141f17da0
{
    Object_141f17da0* data;
    int32_t size;
    uint32_t flags;
};
void hkArrayUtil_reserveMore(void*, EntryArray_141f1d1c0*, uint32_t);

Object_141f17da0* hkArrayBase_expandOne(EntryArray_141f17da0* array, void* lock)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, reinterpret_cast<EntryArray_141f1d1c0*>(array), 0x20);

    return array->data + array->size++;
}
}   // namespace f4m_141f17da0

// @f4 0x141f17de0
// hkArrayBase<hkcdPlanarGeometryPrimitives::Plane>::_pushBack   hkarray.inl:274
namespace f4m_141f17df0 {
class hkMemoryAllocator;

struct hkContainerHeapAllocator
{
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

namespace hkcdPlanarGeometryPrimitives
{
    __declspec(align(16)) struct Plane
    {
        unsigned char m_data[64];
    };
}

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
public:
    void _pushBack(hkMemoryAllocator& alloc, const Element& t);
};

// src: PC_PDB_2019 0x141f17df0
template <>
void hkArrayBase<hkcdPlanarGeometryPrimitives::Plane>::_pushBack(hkMemoryAllocator& alloc, const hkcdPlanarGeometryPrimitives::Plane& t)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(hkcdPlanarGeometryPrimitives::Plane));
    }
    new (m_data + m_size) hkcdPlanarGeometryPrimitives::Plane(t);
    ++m_size;
}
}   // namespace f4m_141f17df0

// @f4 0x141f17e50
// hkArrayBase<hkHandle<unsigned int,536870911,hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant> >::_reserve   hkarray.inl:76
namespace f4m_141f17e60 {
struct HashSlot_141f17e60
{
    uint32_t value;
};

struct HashTable_141f17e60
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot_141f17e60* slot, void* key, HashTable_141f17e60* table, int capacity, int mode);

HashSlot_141f17e60* hkArrayBase_reserve(HashTable_141f17e60* table, HashSlot_141f17e60* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141f17e60

// @f4 0x141f17ea0
// hkArrayBase<hkIntVector>::_reserve   hkarray.inl:76
namespace f4m_141f17eb0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141f17eb0 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141f17eb0
template <>
hkResult hkArrayBase<Elem_141f17eb0>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141f17eb0)));
    }
    return hkResult(0);
}
}   // namespace f4m_141f17eb0

// @f4 0x141f17ef0
// hkArrayBase<hkVector4d>::_reserve   hkarray.inl:76
namespace f4m_141f17f00 {
struct HashSlot_141f17e60;
struct HashTable_141f17e60;

struct HashSlot_141f17f00
{
    uint32_t value;
};

struct HashTable_141f17f00
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_141f17e60*,void*,HashTable_141f17e60*,int,int);

HashSlot_141f17f00* hkArrayBase_reserve_2(HashTable_141f17f00* table, HashSlot_141f17f00* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141f17e60*)slot, key, (HashTable_141f17e60*)table, capacity, 0x20);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141f17f00

// @f4 0x141f17f40
// hkArrayBase<enum hkcdPlanarGeometryPredicates::Orientation>::_reserve   hkarray.inl:76
namespace f4m_141f17f50 {
struct HashSlot_141f17e60;
struct HashTable_141f17e60;

struct HashSlot_141f17f50
{
    uint32_t value;
};

struct HashTable_141f17f50
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_141f17e60*,void*,HashTable_141f17e60*,int,int);

HashSlot_141f17f50* hkArrayBase_reserve_3(HashTable_141f17f50* table, HashSlot_141f17f50* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141f17e60*)slot, key, (HashTable_141f17e60*)table, capacity, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141f17f50

// @f4 0x141f17fa0
// hkArrayBase<hkHandle<unsigned int,536870911,hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant> >::_setSize   hkarray.inl:310
namespace f4m_141f17fb0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141f17fb0 {
    uint8_t unk00[4];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141f17fb0
template <>
void hkArrayBase<Elem_141f17fb0>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141f17fb0)));
    }
    m_size = n;
}
}   // namespace f4m_141f17fb0

// @f4 0x141f18000
// hkArrayBase<hkIntVector>::_setSize   hkarray.inl:319
namespace f4m_141f18010 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copy-constructs n elements from tcopy (the non-POD path).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Resizes to n elements, filling new ones with a copy of fill.
    // src: PC_PDB_2019 0x141f18010
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        const int numToAdd = n - m_size;
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, numToAdd, fill);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


class hkIntVector
{
public:
    __m128i m_quad;
};

template void hkArrayBase<hkIntVector>::_setSize(hkMemoryAllocator& alloc, int n, hkIntVector const& fill);
}   // namespace f4m_141f18010

// @f4 0x141f18090
// hkArrayBase<hkVector4d>::_setSize   hkarray.inl:310
namespace f4m_141f180a0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141f180a0 {
    uint8_t unk00[32];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141f180a0
template <>
void hkArrayBase<Elem_141f180a0>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141f180a0)));
    }
    m_size = n;
}
}   // namespace f4m_141f180a0

// @f4 0x141f180f0
// hkArrayBase<enum hkcdPlanarGeometryPredicates::Orientation>::_setSize   hkarray.inl:310
namespace f4m_141f18100 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141f18100 {
    uint8_t unk00[4];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141f18100
template <>
void hkArrayBase<Elem_141f18100>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141f18100)));
    }
    m_size = n;
}
}   // namespace f4m_141f18100

// @f4 0x141f18150
// hkVector4d::_setTransformedPos   hkvector4d.inl:673
namespace f4m_141f18160 {
// src: PC_PDB_2019 0x141f18160
void _setTransformedPos(hkVector4d& out, const hkTransformd& t, const hkVector4d& v)
{
    out._setTransformedPos(t,v);
}
}   // namespace f4m_141f18160

// @f4 0x141f18230
// hkSimdInt<256>::addMul   hksimdint.inl:192
namespace f4m_141f18240 {
extern void hkSimdInt_setAdd(uint64_t, uint64_t, uint64_t);
extern void hkSimdInt_setMul(uint64_t);

void hkSimdInt_addMul(uint64_t argument1)
{
  uint8_t buffer28 [32];

  hkSimdInt_setMul((uint64_t)(buffer28));
  hkSimdInt_setAdd((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(buffer28));
  return;
}
}   // namespace f4m_141f18240

// @f4 0x141f18260
// hkcdPlanarGeometryPlanesCollection::addPlane   hkcdplanargeometryplanescollection.inl:59
namespace f4m_141f18270 {
class hkMemoryAllocator { public: virtual void Slot0(); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator singleton

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
};


template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void pushBack(const T& t)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
        T* p = m_data + m_size;
        if (p) *p = t;
        m_size++;
    }
};

template <typename T, int N, typename D>
struct hkHandle
{
    T m_value;
};

namespace hkcdPlanarGeometryPrimitives
{
    struct PlaneIdDiscriminant;
    __declspec(align(16)) struct Plane
    {
        __declspec(align(16)) __int64 m_iEqn[4];
        __declspec(align(16)) double m_dEqn[4];
    };
}

class hkcdPlanarGeometryPlanesCollection
{
public:
    hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>
        addPlane(const hkcdPlanarGeometryPrimitives::Plane& plane);

    char pad[0x20];
    hkArray<hkcdPlanarGeometryPrimitives::Plane> m_planes;
};

// src: PC_PDB_2019 0x141f18270
hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>
hkcdPlanarGeometryPlanesCollection::addPlane(const hkcdPlanarGeometryPrimitives::Plane& plane)
{
    hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> id;
    id.m_value = (unsigned int)m_planes.m_size;
    m_planes.pushBack(plane);
    return id;
}
}   // namespace f4m_141f18270

// @f4 0x141f18520
// hkcdPlanarGeometryPredicates::approximateIntersection   hkcdplanargeometrypredicates.inl:101
namespace f4m_141f18530 {
template <int N> class hkSimdInt;

template <>
class hkSimdInt<256>
{
public:
    static int computeDiv32(const hkSimdInt<256>& num, const hkSimdInt<256>& den);

    __m128i m_hi;
    __m128i m_lo;
};

class hkIntVector
{
public:
    __m128i m_quad;
};

struct hkcdPlanarGeometryPrimitives
{
    struct Plane
    {
        __m128i m_quad;
    };
};

class hkcdPlanarGeometryPredicates
{
public:
    static void approximateIntersection(const hkcdPlanarGeometryPrimitives::Plane (&planes)[3], hkIntVector& intersectionOut);
    static void computeIntersectionDeterminants(const hkcdPlanarGeometryPrimitives::Plane (&planes)[3],
        hkSimdInt<256>* detX, hkSimdInt<256>* detY, hkSimdInt<256>* detZ, hkSimdInt<256>* detW);
};

// src: PC_PDB_2019 0x141f18530
void hkcdPlanarGeometryPredicates::approximateIntersection(const hkcdPlanarGeometryPrimitives::Plane (&planes)[3], hkIntVector& intersectionOut)
{
    hkSimdInt<256> detX, detW, detZ, detY;
    computeIntersectionDeterminants(planes, &detX, &detY, &detZ, &detW);
    const int z = hkSimdInt<256>::computeDiv32(detZ, detW);
    const int x = hkSimdInt<256>::computeDiv32(detX, detW);
    const int y = hkSimdInt<256>::computeDiv32(detY, detW);
    intersectionOut.m_quad = _mm_set_epi32(z, z, y, x);
}
}   // namespace f4m_141f18530

// @f4 0x141f185c0
// hkcdPlanarGeometryPredicates::approximateIntersectionFast   hkcdplanargeometrypredicates.inl:117
namespace f4m_141f185d0 {
// src: PC_PDB_2019 0x141f185d0
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_3[16 * 4]; }
#define g_vectorfConstants g_vectorfConstants_f
#define g_vectordConstants g_vectordConstants_f

void (__cdecl *force_approxIsectFast)(const hkcdPlanarGeometryPredicates::Plane (&)[3], hkVector4d&) = &hkcdPlanarGeometryPredicates::approximateIntersectionFast;
}   // namespace f4m_141f185d0

// @f4 0x141f18880
// hkcdPlanarGeometryPredicates::approximateOrientation   hkcdplanargeometrypredicates.inl:245
namespace f4m_141f18890 {
// src: PC_PDB_2019 0x141f18890

extern "C" const __m128d DAT_143828850;

class __declspec(align(32)) hkSimdDouble64 {
public:
    __m128d m_real;
    inline hkSimdDouble64() {}
    inline hkSimdDouble64(__m128d x) : m_real(x) {}
};

struct __declspec(align(32)) hkQuadDouble64 {
    __m128d m_quad[2];
};

class __declspec(align(32)) hkVector4d {
public:
    hkQuadDouble64 m_quad;
};

namespace hkcdPlanarGeometryPrimitives {
    typedef struct {
        char m_iEqn[32];
        hkVector4d m_dEqn;
    } Plane;
}

typedef struct {
    enum Orientation {
        ORIENTATION_ON_PLANE = 0,
        ORIENTATION_FRONT = 1,
        ORIENTATION_BACK = 2
    };

    static Orientation approximateOrientation(hkVector4d const& p, hkcdPlanarGeometryPrimitives::Plane const& plane);
} hkcdPlanarGeometryPredicates;

hkcdPlanarGeometryPredicates::Orientation hkcdPlanarGeometryPredicates::approximateOrientation(
    hkVector4d const& p,
    hkcdPlanarGeometryPrimitives::Plane const& plane)
{
    hkQuadDouble64 q;
    q.m_quad[0] = p.m_quad.m_quad[0];
    q.m_quad[1] = _mm_move_sd(DAT_143828850, p.m_quad.m_quad[1]);
    __m128d r1 = _mm_mul_pd(plane.m_dEqn.m_quad.m_quad[1], q.m_quad[1]);
    __m128d r0 = _mm_mul_pd(plane.m_dEqn.m_quad.m_quad[0], q.m_quad[0]);
    __m128d sum = _mm_add_pd(r1, r0);
    hkSimdDouble64 d = _mm_add_pd(_mm_shuffle_pd(sum, sum, 1), sum);
    __m128d zero = _mm_setzero_pd();
    if (_mm_ucomilt_sd(d.m_real, zero)) return ORIENTATION_BACK;
    if (_mm_ucomineq_sd(d.m_real, zero)) return ORIENTATION_FRONT;
    return ORIENTATION_ON_PLANE;
}
}   // namespace f4m_141f18890

// @f4 0x141f18910
// hkcdPlanarGeometryPrimitives::Collection<28>::blockAlloc   hkcdplanargeometryprimitivescollection.inl:350
namespace f4m_141f18920 {
// hkcdPlanarGeometryPrimitives::Collection<28>::blockAlloc(hkUint32& allocSizeOut)
// src: PC_PDB_2019 0x141f18920 (function name)
// src: Havok 2013.2.0 SDK, Geometry/Collide/DataStructures/Planar/Memory/hkcdPlanarGeometryPrimitivesCollection.h and .inl (Collection and its Block: declarations and bodies)
// src: Havok 2014.1.0 SDK, Geometry/Collide/DataStructures/Planar/Memory/hkcdPlanarGeometryPrimitivesCollection.h and .inl (every line used here reads the same)
// src: Havok 2013.2.0 SDK, Common/Base/Types/hkBaseDefs.h (HK_NEXT_MULTIPLE_OF)

#define HK_NEXT_MULTIPLE_OF(ALIGNMENT, VALUE)  ( ((VALUE) + ((ALIGNMENT)-1)) & (~((ALIGNMENT)+(VALUE)*0-1)) )

namespace hkcdPlanarGeometryPrimitives
{
    template <int LogMaxN>
    class Collection : public hkReferencedObject
    {
        public:

            /// Constants. We store free blocks in lists as follows:
            ///        32 - LOG_MIN_BLOCK_SIZE master lists, each storing free blocks with sizes between [2^M, 2^(M + 1) - 1]
            ///        Each master list is divided into a set of sub-lists, the number of divisions being maximum 32.
            enum
            {
                LOG_MIN_BLOCK_SIZE    = 2,                                        ///< L = log_2(MIN_BLOCK_SIZE)
                LOG_MAX_BLOCK_SIZE    = LogMaxN,                                    ///< Cannot allocate more than this, as we would overwrite our block flags
                MIN_BLOCK_SIZE        = (1 << LOG_MIN_BLOCK_SIZE),                ///< Minimum block size is 4 ints.
                MAX_BLOCK_SIZE        = (1 << LOG_MAX_BLOCK_SIZE),                ///< Maximum block size in ints.
                LOG_MAX_DIVISIONS    = 5,                                        ///< log_2(MAX_DIVISIONS)
                MAX_DIVISIONS        = (1 << LOG_MAX_DIVISIONS),                    ///< We divide blocks into at most 32 subdivisions
                NUM_SECONDARY_BMPS    = LOG_MAX_BLOCK_SIZE - LOG_MIN_BLOCK_SIZE,    ///< The number of secondary bitmaps

                /// The first block is reserved for internal use, so we use address 0 to mark invalid addresses.
                INVALID_BLOCK_ADDR    = 0,

                /// Special block markers
                END_PAYLOAD_BIT        = LogMaxN            + 1,    ///< Marks the end of the used data in an allocated block.
                END_BLOCK_BIT        = END_PAYLOAD_BIT    + 1,    ///< Marks the end of the allocated block.
                FREE_BLOCK_BIT        = END_BLOCK_BIT        + 1,    ///< Marks a free block
                END_PAYLOAD_FLAG    = 1 << END_PAYLOAD_BIT,
                END_BLOCK_FLAG        = 1 << END_BLOCK_BIT,
                FREE_BLOCK_FLAG        = 1 << FREE_BLOCK_BIT,

                BLOCK_FLAGS_MASK    = (hkUint32)(-1 << END_PAYLOAD_BIT),
                PAYLOAD_MASK        = ~BLOCK_FLAGS_MASK,
            };

        protected:

            // A free memory block
            struct Block
            {
                /// Marks the block as allocated
                __forceinline void setAllocated();
                __forceinline int isAllocated() const;

                /// Marks the block as free
                __forceinline void setFree();
                __forceinline int isFree() const;

                /// Gets / Sets the size of the block
                __forceinline void setSize(int size);
                __forceinline hkUint32 getSize() const;

                // Gets / Sets the previous block address
                __forceinline hkUint32 getPrevBlockAddress() const;
                __forceinline void setPrevBlockAddress(hkUint32 prevAddr);

                // Gets / Sets the next block address
                __forceinline hkUint32 getNextBlockAddress() const;
                __forceinline void setNextBlockAddress(hkUint32 nextAddr);

                hkUint32 m_prevBlockAddr;        ///< Address of the previous free block in the list
                hkUint32 m_nextBlockAddr;        ///< Address of the next free block in the list
                hkUint32 m_size;                ///< Block size (in ints)
                hkUint32 m_endTerminator;        ///< Block end terminator
            };

        public:

            /// Allocates a block having the given size (in ints).
            hkUint32 blockAlloc(hkUint32& blockSize);

            /// Frees the given polygon
            __forceinline void blockFree(hkUint32 blockAddr);
            void blockFree(hkUint32 blockAddr, hkUint32 payloadLen);

            /// Creates the collection with the given initial size
            void create(int initialFreeSize);

            /// Deallocates all polygons
            void clear();

            /// Copies the given polygon collection over this
            void copy(const Collection& other);

            // Expands the available storage by at least the requested size.
            __forceinline void expandStorage(hkUint32 allocSize);

        protected:

            // Retrieves the free block at the given Id.
            __forceinline const Block* getFreeBlock(hkUint32 polyId) const;
            __forceinline Block* accessFreeBlock(hkUint32 polyId);

            /// Computes the primary and secondary map indices for allocating a block of size n.
            /// The size is augmented to a higher value such that the indices always point to blocks with size >= n.
            __forceinline void computeMapIndicesAlloc(hkUint32 allocSize, hkUint32& primaryIdxOut, hkUint32& secondaryIdxOut) const;

            /// Searches for a suitable free block
            __forceinline hkUint32 searchForSuitableBlock(hkUint32& primaryIdxOut, hkUint32& secondaryIdxOut) const;

            /// Computes the primary and secondary map indices for inserting a block of size n into the free lists.
            __forceinline void computeMapIndicesSearch(hkUint32 blockSize, hkUint32& primaryIdxOut, hkUint32& secondaryIdxOut) const;

            /// Inserts a free block into one of the lists
            __forceinline void insert(hkUint32 blockAddr);

            // Removes a free block from the given free list.
            __forceinline void remove(hkUint32 blockAddr, hkUint32 primaryIdx, hkUint32 secondaryIdx);

            // Returns true if the previous physical block relative to the given address is free
            __forceinline int isPrevPhysicalBlockFree(hkUint32 blockAddr) const;

            // Returns the size of the previous block. This function will succeed only if the block is free and assert otherwise!
            __forceinline hkUint32 getPrevFreePhysicalBlockSize(hkUint32 blockAddr) const;

            // Computes the size of the given allocated block
            __forceinline hkUint32 computeBlockSize(hkUint32 blockAddr) const;

            /// Computes the payload size of the given allocated block
            __forceinline hkUint32 computePayloadSize(hkUint32 blockAddr) const;

            /// Returns the next allocated block address
            __forceinline hkUint32 getNextAllocatedAddress(hkUint32 blockAddr) const;

            /// Returns the previous allocated block address
            __forceinline hkUint32 getPrevAllocatedAddress(int blockAddr) const;

        protected:

            hkArray<int> m_storage;    ///< The memory buffer

            /// Primary free blocks bit-field. If the I-th bit is set, we have available
            /// free blocks with sizes in [2^(I + L), 2^(I + L + 1) - 1]
            hkUint32 m_primaryBitmap;

            /// Secondary free blocks bit-fields. If the I-th bit of the M-th bitmap is set, we have available
            /// free blocks with sizes[2^(M + L) + I * 2^(M + L - G), 2^(M + L) + (I + 1) * 2^(M + L - G) - 1],
            /// where G = min(M, LOG_MAX_DIVISIONS)
            hkUint32 m_secondaryBitmaps[NUM_SECONDARY_BMPS];

            /// Heads of the free block lists
            hkUint32 m_freeBlocks[NUM_SECONDARY_BMPS][MAX_DIVISIONS];
    };
}

template <int LogMaxN>
__forceinline typename hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block*
    hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::accessFreeBlock(hkUint32 polyId)
{
    return reinterpret_cast<Block*>(&m_storage[polyId]);
}


template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::setSize(int size)
{
    // Store the size twice, once in m_size and another time in this[size - 1],
    // so we can retrieve it when accessing a block from the left
    m_size = size;
    reinterpret_cast<int*>(this)[size - 2] = size;
    reinterpret_cast<int*>(this)[size - 1] |= END_BLOCK_FLAG;
}

template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::setAllocated()
{
    m_prevBlockAddr &= ~FREE_BLOCK_FLAG;
    reinterpret_cast<int*>(this)[m_size - 1] &= ~FREE_BLOCK_FLAG;
}

template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::setFree()
{
    m_prevBlockAddr |= FREE_BLOCK_FLAG;
    reinterpret_cast<int*>(this)[m_size - 1] |= FREE_BLOCK_FLAG;
}

template <int LogMaxN>
__forceinline int hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::isFree() const
{
    const hkUint32 f = (m_prevBlockAddr & FREE_BLOCK_FLAG);
    return f;
}


template <int LogMaxN>
__forceinline hkUint32 hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::getSize() const
{
    return m_size;
}


template <int LogMaxN>
__forceinline hkUint32 hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::getNextBlockAddress() const
{
    return m_nextBlockAddr;
}

template <int LogMaxN>
__forceinline hkUint32 hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::getPrevBlockAddress() const
{
    return m_prevBlockAddr & PAYLOAD_MASK;
}

template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::setNextBlockAddress(hkUint32 nextAddr)
{
    m_nextBlockAddr = nextAddr;
}


template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::setPrevBlockAddress(hkUint32 prevAddr)
{
    m_prevBlockAddr = (prevAddr & PAYLOAD_MASK) | (m_prevBlockAddr & BLOCK_FLAGS_MASK);
}


template <int LogMaxN>
__forceinline int hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::isPrevPhysicalBlockFree(hkUint32 blockAddr) const
{
    // Check the last entry of the previous block
    const hkUint32 prevBlockEnd = m_storage[blockAddr - 1];
    return (int)(prevBlockEnd & FREE_BLOCK_FLAG);
}


template <int LogMaxN>
__forceinline hkUint32 hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::getPrevFreePhysicalBlockSize(hkUint32 blockAddr) const
{
    return m_storage[blockAddr - 2];
}


template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::computeMapIndicesSearch(hkUint32 blockSize, hkUint32& primaryIdxOut, hkUint32& secondaryIdxOut) const
{
    const hkUint32 M    = 31 - hkMath::countLeadingZeros(blockSize);                                    // Compute M such that allocSize is in [2^M, 2^(M + 1) - 1]
    hkUint32 n            = blockSize & (~(1 << M));                                                        // Cancel-out the base alloc size, i.e. 2^M
    const hkUint32 G    = hkMath::min2<hkUint32, hkUint32>(M - LOG_MIN_BLOCK_SIZE, LOG_MAX_DIVISIONS);    // Compute the granularity for this size
    const hkUint32 K    = n >> (M - G);                                                                    // Compute K such that n is in [k * 2^(M - G), (k + 1) * 2^(M - G + 1) - 1]

    // Store output
    primaryIdxOut    = M - LOG_MIN_BLOCK_SIZE;
    secondaryIdxOut    = K;
}


template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::computeMapIndicesAlloc(hkUint32 allocSize, hkUint32& primaryIdxOut, hkUint32& secondaryIdxOut) const
{
    const hkUint32 M    = 31 - hkMath::countLeadingZeros(allocSize);                                    // Compute M such that allocSize is in [2^M, 2^(M + 1) - 1]
    hkUint32 n            = allocSize & (~(1 << M));                                                        // Cancel-out the base alloc size, i.e. 2^M
    const hkUint32 G    = hkMath::min2<hkUint32, hkUint32>(M - LOG_MIN_BLOCK_SIZE, LOG_MAX_DIVISIONS);    // Compute the granularity for this size
    n                    = HK_NEXT_MULTIPLE_OF(1 << (M - G), n);                                            // Augment n to the next multiple of 2^(M - G) so we are certain the block size is >= n
    const hkUint32 K    = n >> (M - G);                                                                    // Compute K such that n is in [k * 2^(M - G), (k + 1) * 2^(M - G + 1) - 1]

    // Propagate "carry" bit from K and store output
    primaryIdxOut    = M + (K >> G) - LOG_MIN_BLOCK_SIZE;
    secondaryIdxOut    = K & (~(1 << G));
}


template <int LogMaxN>
__forceinline hkUint32 hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::searchForSuitableBlock(hkUint32& primaryIdx, hkUint32& secondaryIdx) const
{
    // Search for a block with size >= requested size among all secondary lists.
    hkUint32 secondaryMap = m_secondaryBitmaps[primaryIdx] & (-1 << secondaryIdx);
    if ( !secondaryMap )
    {
        // No block exists. Search in the next largest first-level list.
        const hkUint32 primaryMap = m_primaryBitmap & (-1 << (primaryIdx + 1));
        if ( !primaryMap )
        {
            // No free blocks available, memory has been exhausted!
            return INVALID_BLOCK_ADDR;
        }

        primaryIdx        = hkMath::countTrailingZeros(primaryMap);
        secondaryMap    = m_secondaryBitmaps[primaryIdx];
    }

    // Sanity check - second level bitmap should be non-null
    secondaryIdx = hkMath::countTrailingZeros(secondaryMap);

    // Return the first block in the free list.
    return m_freeBlocks[primaryIdx][secondaryIdx];
}


template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::expandStorage(hkUint32 allocSize)
{
    // Need to grow the array
    hkUint32 blockAddr = m_storage.getSize() - MIN_BLOCK_SIZE;
    m_storage.setSize(blockAddr);                                // Remove last guard block
    m_storage.setSize(blockAddr + allocSize + MIN_BLOCK_SIZE, 0);
    m_storage.setSize(m_storage.getCapacity(), 0);                // Take advantage of all the allocated space
    const hkUint32 lastAddr    = m_storage.getSize() - MIN_BLOCK_SIZE;
    const hkUint32 freeSize    = lastAddr - blockAddr;

    // Set-up the blocks
    Block* freeBlock    = accessFreeBlock(blockAddr);
    Block* lastBlock    = accessFreeBlock(lastAddr);

    // Configure blocks
    freeBlock->setSize(freeSize);            lastBlock->setSize(MIN_BLOCK_SIZE);
    freeBlock->setFree();                    lastBlock->setAllocated();
    freeBlock->setNextBlockAddress(0);        lastBlock->setNextBlockAddress(0);
    freeBlock->setPrevBlockAddress(0);        lastBlock->setPrevBlockAddress(0);

    // Try to merge with the previous block
    if ( isPrevPhysicalBlockFree(blockAddr) )
    {
        // Get previous block
        const hkUint32 prevBlockSize    = getPrevFreePhysicalBlockSize(blockAddr);
        const hkUint32 prevBlockAddr    = blockAddr - prevBlockSize;
        Block* prevBlock        = accessFreeBlock(prevBlockAddr);

        // Remove previous block from the free lists
        hkUint32 primaryIdx, secondaryIdx;
        computeMapIndicesSearch(prevBlockSize, primaryIdx, secondaryIdx);
        remove(prevBlockAddr, primaryIdx, secondaryIdx);

        // Remove all start & end block markers from the two blocks
        m_storage[blockAddr - 1] = m_storage[blockAddr] = 0;

        // Configure prevBlock to expand over the newly allocated block
        prevBlock->setSize(prevBlockSize + freeSize);
        prevBlock->setFree();
        prevBlock->setNextBlockAddress(0);
        prevBlock->setPrevBlockAddress(0);

        blockAddr = prevBlockAddr;
    }

    // Insert the block into the free list
    insert(blockAddr);
}


template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::insert(hkUint32 blockAddr)
{
    // Get block and compute the indices in the lists
    Block* block        = accessFreeBlock(blockAddr);
    const hkUint32 blockSize    = block->getSize();
    hkUint32 primaryIdx, secondaryIdx;
    computeMapIndicesSearch(blockSize, primaryIdx, secondaryIdx);

    // Insert
    {
        // Add block to the head of its list. List heads are always valid (i.e. either at
        // address 0 or another valid block). If the list head is 0, we can always change its prev
        // to point anywhere, as the other block's next will point to 0, i.e. invalid entry.
        hkUint32& headAddr    = m_freeBlocks[primaryIdx][secondaryIdx];
        Block* head    = accessFreeBlock(headAddr);

        block->setNextBlockAddress(headAddr);
        block->setPrevBlockAddress(INVALID_BLOCK_ADDR);
        head->setPrevBlockAddress(blockAddr);
        headAddr = blockAddr;

        // Mark the bitmaps appropriately
        m_primaryBitmap                    |= (1 << primaryIdx);
        m_secondaryBitmaps[primaryIdx]    |= (1 << secondaryIdx);
    }
}


template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::remove(hkUint32 blockAddr, hkUint32 primaryIdx, hkUint32 secondaryIdx)
{
    // Get block and the pointers to the prev and next free blocks
    Block* block            = accessFreeBlock(blockAddr);
    const hkUint32 nextBlockAddr    = block->getNextBlockAddress();
    const hkUint32 prevBlockAddr    = block->getPrevBlockAddress();

    // Remove block from the list
    Block* next = accessFreeBlock(nextBlockAddr);
    Block* prev = accessFreeBlock(prevBlockAddr);
    next->setPrevBlockAddress(prevBlockAddr);
    prev->setNextBlockAddress(nextBlockAddr);

    // If this block is the head of the free list, set new head.
    if ( m_freeBlocks[primaryIdx][secondaryIdx] == blockAddr )
    {
        m_freeBlocks[primaryIdx][secondaryIdx] = nextBlockAddr;

        // If the new head is null, clear the bitmap.
        if ( nextBlockAddr == INVALID_BLOCK_ADDR )
        {
            m_secondaryBitmaps[primaryIdx] &= ~(1 << secondaryIdx);

            // If the second bitmap is now empty, clear the fl bitmap.
            if ( !m_secondaryBitmaps[primaryIdx] )
            {
                m_primaryBitmap &= ~(1 << primaryIdx);
            }
        }
    }
}


template <>
hkUint32 hkcdPlanarGeometryPrimitives::Collection<28>::blockAlloc(hkUint32& allocSizeOut)
{
    // Search for a big enough free block
    const hkUint32 allocSize = allocSizeOut;
    hkUint32 primaryIdx = 0, secondaryIdx = 0;
    computeMapIndicesAlloc(allocSize, primaryIdx, secondaryIdx);
    hkUint32 blockAddr = searchForSuitableBlock(primaryIdx, secondaryIdx);

    // Expand storage if necessary
    if ( blockAddr == INVALID_BLOCK_ADDR )
    {
        const hkUint32 M            = (primaryIdx + LOG_MIN_BLOCK_SIZE);
        const hkUint32 G            = hkMath::min2<hkUint32, hkUint32>(primaryIdx, LOG_MAX_DIVISIONS);
        const hkUint32 expandSize    = (1 << M) + secondaryIdx * (1 << (M - G));

        expandStorage(expandSize);
        blockAddr = searchForSuitableBlock(primaryIdx, secondaryIdx);
    }

    // We found a block, mark it as used

    // Get block
    Block* block        = accessFreeBlock(blockAddr);
    const hkUint32 blockSize    = block->getSize();

    // Remove it from the free list
    remove(blockAddr, primaryIdx, secondaryIdx);

    // Trim any trailing free block space at the end of block
    allocSizeOut = blockSize;
    if ( blockSize >= allocSize + MIN_BLOCK_SIZE )
    {
        // Calculate the amount of space left in the remaining block.
        const hkUint32 remainingSize        = blockSize - allocSize;
        const hkUint32 remainingBlockAddr    = blockAddr + allocSize;
        Block* remainingBlock        = accessFreeBlock(remainingBlockAddr);

        // Configure blocks
        block->setSize(allocSize);
        remainingBlock->setSize(remainingSize);
        remainingBlock->setFree();
        remainingBlock->setNextBlockAddress(0);
        remainingBlock->setPrevBlockAddress(0);

        // Insert the remaining block into the free list
        allocSizeOut = allocSize;
        insert(remainingBlockAddr);
    }

    // Mark the block as allocated
    block->setAllocated();
    return blockAddr;
}
}   // namespace f4m_141f18920

// @f4 0x141f19380
// hkcdPlanarGeometryPrimitives::Collection<28>::blockFree   hkcdplanargeometryprimitivescollection.inl:505
namespace f4m_141f19390 {
// hkcdPlanarGeometryPrimitives::Collection<28>::blockFree(hkUint32 blockAddr, hkUint32 payloadLen)
// src: PC_PDB_2019 0x141f19390 (function name)
// src: Havok 2013.2.0 SDK, Geometry/Collide/DataStructures/Planar/Memory/hkcdPlanarGeometryPrimitivesCollection.h and .inl (Collection and its Block: declarations and bodies)
// src: Havok 2014.1.0 SDK, Geometry/Collide/DataStructures/Planar/Memory/hkcdPlanarGeometryPrimitivesCollection.h and .inl (every line used here reads the same)

namespace hkcdPlanarGeometryPrimitives
{
    template <int LogMaxN>
    class Collection : public hkReferencedObject
    {
        public:

            /// Constants. We store free blocks in lists as follows:
            ///        32 - LOG_MIN_BLOCK_SIZE master lists, each storing free blocks with sizes between [2^M, 2^(M + 1) - 1]
            ///        Each master list is divided into a set of sub-lists, the number of divisions being maximum 32.
            enum
            {
                LOG_MIN_BLOCK_SIZE    = 2,                                        ///< L = log_2(MIN_BLOCK_SIZE)
                LOG_MAX_BLOCK_SIZE    = LogMaxN,                                    ///< Cannot allocate more than this, as we would overwrite our block flags
                MIN_BLOCK_SIZE        = (1 << LOG_MIN_BLOCK_SIZE),                ///< Minimum block size is 4 ints.
                MAX_BLOCK_SIZE        = (1 << LOG_MAX_BLOCK_SIZE),                ///< Maximum block size in ints.
                LOG_MAX_DIVISIONS    = 5,                                        ///< log_2(MAX_DIVISIONS)
                MAX_DIVISIONS        = (1 << LOG_MAX_DIVISIONS),                    ///< We divide blocks into at most 32 subdivisions
                NUM_SECONDARY_BMPS    = LOG_MAX_BLOCK_SIZE - LOG_MIN_BLOCK_SIZE,    ///< The number of secondary bitmaps

                /// The first block is reserved for internal use, so we use address 0 to mark invalid addresses.
                INVALID_BLOCK_ADDR    = 0,

                /// Special block markers
                END_PAYLOAD_BIT        = LogMaxN            + 1,    ///< Marks the end of the used data in an allocated block.
                END_BLOCK_BIT        = END_PAYLOAD_BIT    + 1,    ///< Marks the end of the allocated block.
                FREE_BLOCK_BIT        = END_BLOCK_BIT        + 1,    ///< Marks a free block
                END_PAYLOAD_FLAG    = 1 << END_PAYLOAD_BIT,
                END_BLOCK_FLAG        = 1 << END_BLOCK_BIT,
                FREE_BLOCK_FLAG        = 1 << FREE_BLOCK_BIT,

                BLOCK_FLAGS_MASK    = (hkUint32)(-1 << END_PAYLOAD_BIT),
                PAYLOAD_MASK        = ~BLOCK_FLAGS_MASK,
            };

        protected:

            // A free memory block
            struct Block
            {
                /// Marks the block as allocated
                __forceinline void setAllocated();
                __forceinline int isAllocated() const;

                /// Marks the block as free
                __forceinline void setFree();
                __forceinline int isFree() const;

                /// Gets / Sets the size of the block
                __forceinline void setSize(int size);
                __forceinline hkUint32 getSize() const;

                // Gets / Sets the previous block address
                __forceinline hkUint32 getPrevBlockAddress() const;
                __forceinline void setPrevBlockAddress(hkUint32 prevAddr);

                // Gets / Sets the next block address
                __forceinline hkUint32 getNextBlockAddress() const;
                __forceinline void setNextBlockAddress(hkUint32 nextAddr);

                hkUint32 m_prevBlockAddr;        ///< Address of the previous free block in the list
                hkUint32 m_nextBlockAddr;        ///< Address of the next free block in the list
                hkUint32 m_size;                ///< Block size (in ints)
                hkUint32 m_endTerminator;        ///< Block end terminator
            };

        public:

            /// Allocates a block having the given size (in ints).
            hkUint32 blockAlloc(hkUint32& blockSize);

            /// Frees the given polygon
            __forceinline void blockFree(hkUint32 blockAddr);
            void blockFree(hkUint32 blockAddr, hkUint32 payloadLen);

            /// Creates the collection with the given initial size
            void create(int initialFreeSize);

            /// Deallocates all polygons
            void clear();

            /// Copies the given polygon collection over this
            void copy(const Collection& other);

            // Expands the available storage by at least the requested size.
            __forceinline void expandStorage(hkUint32 allocSize);

        protected:

            // Retrieves the free block at the given Id.
            __forceinline const Block* getFreeBlock(hkUint32 polyId) const;
            __forceinline Block* accessFreeBlock(hkUint32 polyId);

            /// Computes the primary and secondary map indices for allocating a block of size n.
            /// The size is augmented to a higher value such that the indices always point to blocks with size >= n.
            __forceinline void computeMapIndicesAlloc(hkUint32 allocSize, hkUint32& primaryIdxOut, hkUint32& secondaryIdxOut) const;

            /// Searches for a suitable free block
            __forceinline hkUint32 searchForSuitableBlock(hkUint32& primaryIdxOut, hkUint32& secondaryIdxOut) const;

            /// Computes the primary and secondary map indices for inserting a block of size n into the free lists.
            __forceinline void computeMapIndicesSearch(hkUint32 blockSize, hkUint32& primaryIdxOut, hkUint32& secondaryIdxOut) const;

            /// Inserts a free block into one of the lists
            __forceinline void insert(hkUint32 blockAddr);

            // Removes a free block from the given free list.
            __forceinline void remove(hkUint32 blockAddr, hkUint32 primaryIdx, hkUint32 secondaryIdx);

            // Returns true if the previous physical block relative to the given address is free
            __forceinline int isPrevPhysicalBlockFree(hkUint32 blockAddr) const;

            // Returns the size of the previous block. This function will succeed only if the block is free and assert otherwise!
            __forceinline hkUint32 getPrevFreePhysicalBlockSize(hkUint32 blockAddr) const;

            // Computes the size of the given allocated block
            __forceinline hkUint32 computeBlockSize(hkUint32 blockAddr) const;

            /// Computes the payload size of the given allocated block
            __forceinline hkUint32 computePayloadSize(hkUint32 blockAddr) const;

            /// Returns the next allocated block address
            __forceinline hkUint32 getNextAllocatedAddress(hkUint32 blockAddr) const;

            /// Returns the previous allocated block address
            __forceinline hkUint32 getPrevAllocatedAddress(int blockAddr) const;

        protected:

            hkArray<int> m_storage;    ///< The memory buffer

            /// Primary free blocks bit-field. If the I-th bit is set, we have available
            /// free blocks with sizes in [2^(I + L), 2^(I + L + 1) - 1]
            hkUint32 m_primaryBitmap;

            /// Secondary free blocks bit-fields. If the I-th bit of the M-th bitmap is set, we have available
            /// free blocks with sizes[2^(M + L) + I * 2^(M + L - G), 2^(M + L) + (I + 1) * 2^(M + L - G) - 1],
            /// where G = min(M, LOG_MAX_DIVISIONS)
            hkUint32 m_secondaryBitmaps[NUM_SECONDARY_BMPS];

            /// Heads of the free block lists
            hkUint32 m_freeBlocks[NUM_SECONDARY_BMPS][MAX_DIVISIONS];
    };
}

template <int LogMaxN>
__forceinline typename hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block*
    hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::accessFreeBlock(hkUint32 polyId)
{
    return reinterpret_cast<Block*>(&m_storage[polyId]);
}


template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::setSize(int size)
{
    // Store the size twice, once in m_size and another time in this[size - 1],
    // so we can retrieve it when accessing a block from the left
    m_size = size;
    reinterpret_cast<int*>(this)[size - 2] = size;
    reinterpret_cast<int*>(this)[size - 1] |= END_BLOCK_FLAG;
}

template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::setFree()
{
    m_prevBlockAddr |= FREE_BLOCK_FLAG;
    reinterpret_cast<int*>(this)[m_size - 1] |= FREE_BLOCK_FLAG;
}

template <int LogMaxN>
__forceinline int hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::isFree() const
{
    const hkUint32 f = (m_prevBlockAddr & FREE_BLOCK_FLAG);
    return f;
}


template <int LogMaxN>
__forceinline hkUint32 hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::getSize() const
{
    return m_size;
}


template <int LogMaxN>
__forceinline hkUint32 hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::getNextBlockAddress() const
{
    return m_nextBlockAddr;
}

template <int LogMaxN>
__forceinline hkUint32 hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::getPrevBlockAddress() const
{
    return m_prevBlockAddr & PAYLOAD_MASK;
}

template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::setNextBlockAddress(hkUint32 nextAddr)
{
    m_nextBlockAddr = nextAddr;
}


template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::setPrevBlockAddress(hkUint32 prevAddr)
{
    m_prevBlockAddr = (prevAddr & PAYLOAD_MASK) | (m_prevBlockAddr & BLOCK_FLAGS_MASK);
}


template <int LogMaxN>
__forceinline int hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::isPrevPhysicalBlockFree(hkUint32 blockAddr) const
{
    // Check the last entry of the previous block
    const hkUint32 prevBlockEnd = m_storage[blockAddr - 1];
    return (int)(prevBlockEnd & FREE_BLOCK_FLAG);
}


template <int LogMaxN>
__forceinline hkUint32 hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::getPrevFreePhysicalBlockSize(hkUint32 blockAddr) const
{
    return m_storage[blockAddr - 2];
}


template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::computeMapIndicesSearch(hkUint32 blockSize, hkUint32& primaryIdxOut, hkUint32& secondaryIdxOut) const
{
    const hkUint32 M    = 31 - hkMath::countLeadingZeros(blockSize);                                    // Compute M such that allocSize is in [2^M, 2^(M + 1) - 1]
    hkUint32 n            = blockSize & (~(1 << M));                                                        // Cancel-out the base alloc size, i.e. 2^M
    const hkUint32 G    = hkMath::min2<hkUint32, hkUint32>(M - LOG_MIN_BLOCK_SIZE, LOG_MAX_DIVISIONS);    // Compute the granularity for this size
    const hkUint32 K    = n >> (M - G);                                                                    // Compute K such that n is in [k * 2^(M - G), (k + 1) * 2^(M - G + 1) - 1]

    // Store output
    primaryIdxOut    = M - LOG_MIN_BLOCK_SIZE;
    secondaryIdxOut    = K;
}


template <int LogMaxN>
__forceinline hkUint32 hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::computeBlockSize(hkUint32 blockAddr) const
{
    hkUint32 nextBlockAddr = blockAddr;
    while ( !(m_storage[nextBlockAddr++] & END_BLOCK_FLAG) ) {}
    return nextBlockAddr - blockAddr;
}


template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::insert(hkUint32 blockAddr)
{
    // Get block and compute the indices in the lists
    Block* block        = accessFreeBlock(blockAddr);
    const hkUint32 blockSize    = block->getSize();
    hkUint32 primaryIdx, secondaryIdx;
    computeMapIndicesSearch(blockSize, primaryIdx, secondaryIdx);

    // Insert
    {
        // Add block to the head of its list. List heads are always valid (i.e. either at
        // address 0 or another valid block). If the list head is 0, we can always change its prev
        // to point anywhere, as the other block's next will point to 0, i.e. invalid entry.
        hkUint32& headAddr    = m_freeBlocks[primaryIdx][secondaryIdx];
        Block* head    = accessFreeBlock(headAddr);

        block->setNextBlockAddress(headAddr);
        block->setPrevBlockAddress(INVALID_BLOCK_ADDR);
        head->setPrevBlockAddress(blockAddr);
        headAddr = blockAddr;

        // Mark the bitmaps appropriately
        m_primaryBitmap                    |= (1 << primaryIdx);
        m_secondaryBitmaps[primaryIdx]    |= (1 << secondaryIdx);
    }
}


template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::remove(hkUint32 blockAddr, hkUint32 primaryIdx, hkUint32 secondaryIdx)
{
    // Get block and the pointers to the prev and next free blocks
    Block* block            = accessFreeBlock(blockAddr);
    const hkUint32 nextBlockAddr    = block->getNextBlockAddress();
    const hkUint32 prevBlockAddr    = block->getPrevBlockAddress();

    // Remove block from the list
    Block* next = accessFreeBlock(nextBlockAddr);
    Block* prev = accessFreeBlock(prevBlockAddr);
    next->setPrevBlockAddress(prevBlockAddr);
    prev->setNextBlockAddress(nextBlockAddr);

    // If this block is the head of the free list, set new head.
    if ( m_freeBlocks[primaryIdx][secondaryIdx] == blockAddr )
    {
        m_freeBlocks[primaryIdx][secondaryIdx] = nextBlockAddr;

        // If the new head is null, clear the bitmap.
        if ( nextBlockAddr == INVALID_BLOCK_ADDR )
        {
            m_secondaryBitmaps[primaryIdx] &= ~(1 << secondaryIdx);

            // If the second bitmap is now empty, clear the fl bitmap.
            if ( !m_secondaryBitmaps[primaryIdx] )
            {
                m_primaryBitmap &= ~(1 << primaryIdx);
            }
        }
    }
}


template <>
void hkcdPlanarGeometryPrimitives::Collection<28>::blockFree(hkUint32 blockAddr, hkUint32 payloadLen)
{
    // Clear the end plane marker
    m_storage[blockAddr + payloadLen - 1] &= ~END_PAYLOAD_FLAG;

    // Get block and compute its size
    Block* block    = accessFreeBlock(blockAddr);
    hkUint32 blockSize    = computeBlockSize(blockAddr);

    // Init block
    block->setSize(blockSize);
    block->setFree();
    block->setNextBlockAddress(0);
    block->setPrevBlockAddress(0);

    // Try to merge with the previous block
    if ( isPrevPhysicalBlockFree(blockAddr) )
    {
        // Get previous block
        const hkUint32 prevBlockSize    = getPrevFreePhysicalBlockSize(blockAddr);
        const hkUint32 prevBlockAddr    = blockAddr - prevBlockSize;
        Block* prevBlock        = accessFreeBlock(prevBlockAddr);

        // Remove previous block from the free lists
        hkUint32 primaryIdx, secondaryIdx;
        computeMapIndicesSearch(prevBlockSize, primaryIdx, secondaryIdx);
        remove(prevBlockAddr, primaryIdx, secondaryIdx);

        // Remove all start & end block markers from the two blocks
        m_storage[blockAddr - 1] = m_storage[blockAddr] = 0;

        // Configure prevBlock to expand over the newly allocated block
        prevBlock->setSize(prevBlockSize + blockSize);
        prevBlock->setFree();
        prevBlock->setNextBlockAddress(0);
        prevBlock->setPrevBlockAddress(0);

        blockSize  += prevBlockSize;
        blockAddr    = prevBlockAddr;
        block        = accessFreeBlock(blockAddr);
    }

    //    Try to merge with the next block
    const hkUint32 nextBlockAddr    = blockAddr + blockSize;
    Block* nextBlock        = accessFreeBlock(nextBlockAddr);
    if ( nextBlock->isFree() )
    {
        // Get next block size
        const hkUint32 nextBlockSize = nextBlock->getSize();

        // Remove previous block from the free lists
        hkUint32 primaryIdx, secondaryIdx;
        computeMapIndicesSearch(nextBlockSize, primaryIdx, secondaryIdx);
        remove(nextBlockAddr, primaryIdx, secondaryIdx);

        // Remove all start & end block markers from the two blocks
        m_storage[nextBlockAddr - 1] = m_storage[nextBlockAddr] = 0;

        // Configure prevBlock to expand over the newly allocated block
        block->setSize(blockSize + nextBlockSize);
        block->setFree();
        block->setNextBlockAddress(0);
        block->setPrevBlockAddress(0);
    }

    // Insert into the free list
    insert(blockAddr);
}
}   // namespace f4m_141f19390

// @f4 0x141f198f0
// hkArray<hkHandle<unsigned int,536870911,hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant>,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141f19900 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f19900)

struct hkMemoryAllocator_141f19900 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141f19900 {
    uint32_t f;
};

template <typename T>
struct hkArray_141f19900 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f19900*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f19900<Elem_141f19900>;
}   // namespace f4m_141f19900

// @f4 0x141f19950
// hkArray<hkFindUniquePositionsUtil::Entry,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141f19960 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// Heap allocator instance used by hkContainerHeapAllocator.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkFindUniquePositionsUtil {
    struct Entry {
        int m_positionIndex;
        int m_nextEntryIndex;
    };
};

template <class T> class hkArrayBase {
public:
    T* m_data;              // +0x00
    int m_size;             // +0x08
    int m_capacityAndFlags; // +0x0C
};

struct hkContainerHeapAllocator {};

template <class T, class Allocator> class hkArray : public hkArrayBase<T> {
public:
    void clearAndDeallocate();
};

// Empties the array and frees its buffer unless the storage is not owned.
template <>
void hkArray<hkFindUniquePositionsUtil::Entry, hkContainerHeapAllocator>::clearAndDeallocate()
// src: PC_PDB_2019 0x141f19960
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(hkFindUniquePositionsUtil::Entry)));
    }
    m_data = 0;
    m_capacityAndFlags = static_cast<int>(0x80000000);
}
}   // namespace f4m_141f19960

// @f4 0x141f199b0
// hkArray<hkIntVector,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141f199c0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f199c0)

struct hkMemoryAllocator_141f199c0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141f199c0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141f199c0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f199c0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f199c0<Elem_141f199c0>;
}   // namespace f4m_141f199c0

// @f4 0x141f19a10
// hkArray<hkVector4d,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141f19a20 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f19a20)

struct hkMemoryAllocator_141f19a20 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141f19a20 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141f19a20 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f19a20*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f19a20<Elem_141f19a20>;
}   // namespace f4m_141f19a20

// @f4 0x141f19a70
// hkArray<enum hkcdPlanarGeometryPredicates::Orientation,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141f19a80 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f19a80)

struct hkMemoryAllocator_141f19a80 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141f19a80 {
    uint32_t f;
};

template <typename T>
struct hkArray_141f19a80 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f19a80*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f19a80<Elem_141f19a80>;
}   // namespace f4m_141f19a80

// @f4 0x141f19ae0
// hkcdPlanarGeometryPredicates::computeApproxDet3   hkcdplanargeometrypredicates.inl:257
namespace f4m_141f19af0 {
// An out-of-line copy of the prelude's inline hkcdPlanarGeometryPredicates::computeApproxDet3 (the real name already
// belongs to the inline in the shared header).
// src: PC_PDB_2019 0x141f19af0
hkBool32 hkcdPlanarGeometryPredicates_computeApproxDet3(const hkcdPlanarGeometryPrimitives::Plane& planeA, const hkcdPlanarGeometryPrimitives::Plane& planeB,
                       const hkcdPlanarGeometryPrimitives::Plane& planeC, hkVector4dComparison& det3LessZero,
                       hkVector4dComparison& det3EqualZero)
{
    hkVector4d nBC;             nBC.setCross(planeB.getApproxEquation(), planeC.getApproxEquation());
    const hkSimdDouble64 det3   = nBC.dot<3>(planeA.getApproxEquation());
    hkSimdDouble64 absDet3;     absDet3.setAbs(det3);

    det3LessZero    = det3.lessZero();
    det3EqualZero.set<hkVector4ComparisonMask::MASK_NONE>();
    return absDet3.isGreaterEqual(hkSimdDouble64::fromFloat((19.0f * 0.000000059604644775390625f)));
}
}   // namespace f4m_141f19af0

// @f4 0x141f19bc0
// hkcdPlanarGeometryPredicates::computeApproxDet4   hkcdplanargeometrypredicates.inl:298
namespace f4m_141f19bd0 {
// src: PC_PDB_2019 0x141f19bd0
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_3[16 * 4]; }
#define g_vectorfConstants g_vectorfConstants_f
#define g_vectordConstants g_vectordConstants_f

hkBool32 (*force_computeApproxDet4)(const hkcdPlanarGeometryPredicates::Plane&, const hkcdPlanarGeometryPredicates::Plane&, const hkcdPlanarGeometryPredicates::Plane&, const hkcdPlanarGeometryPredicates::Plane&, hkVector4dComparison&, hkVector4dComparison&) = &hkcdPlanarGeometryPredicates::computeApproxDet4;
}   // namespace f4m_141f19bd0

// @f4 0x141f1a780
// hkcdPlanarGeometryPredicates::computeExactDet3   hkcdplanargeometrypredicates.inl:278
namespace f4m_141f1a790 {
// src: PC_PDB_2019 0x141f1a790
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_3[16 * 4]; }
#define g_vectorfConstants g_vectorfConstants_f
#define g_vectordConstants g_vectordConstants_f

void (*force_computeExactDet3)(const hkcdPlanarGeometryPredicates::Plane&, const hkcdPlanarGeometryPredicates::Plane&, const hkcdPlanarGeometryPredicates::Plane&, hkVector4dComparison&, hkVector4dComparison&) = &hkcdPlanarGeometryPredicates::computeExactDet3;
}   // namespace f4m_141f1a790

// @f4 0x141f1aa20
// hkcdPlanarGeometryPredicates::computeExactDet4   hkcdplanargeometrypredicates.inl:331
namespace f4m_141f1aa30 {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison
struct _Emit_0x141f1aa30 : hkcdPlanarGeometryPredicates {
    typedef void (*Fn)(const hkcdPlanarGeometryPrimitives::Plane&, const hkcdPlanarGeometryPrimitives::Plane&, const hkcdPlanarGeometryPrimitives::Plane&, const hkcdPlanarGeometryPrimitives::Plane&, hkVector4dComparison&, hkVector4dComparison&);
    static Fn get() { return &hkcdPlanarGeometryPredicates::computeExactDet4; }
};
void (* const _p_0x141f1aa30)(const hkcdPlanarGeometryPrimitives::Plane&, const hkcdPlanarGeometryPrimitives::Plane&, const hkcdPlanarGeometryPrimitives::Plane&, const hkcdPlanarGeometryPrimitives::Plane&, hkVector4dComparison&, hkVector4dComparison&) = _Emit_0x141f1aa30::get();
}   // namespace f4m_141f1aa30

// @f4 0x141f1b220
// hkcdPlanarGeometryPredicates::computeIntersectionDeterminants   hkcdplanargeometrypredicates.inl:149
namespace f4m_141f1b230 {
// src: PC_PDB_2019 0x141f1b230
#define HK_DISABLE_MATH_CONSTRUCTORS
extern "C" __declspec(align(16)) const hkInt64 hkVector4dComparison_maskToComparison_2[8];

namespace
{
    typedef hkcdMathErrorBoundsCalculator::Vector ErrorVector;
    typedef hkcdMathErrorBoundsCalculator::Scalar ErrorScalar;

    __forceinline void computeUlp(hkSimdDouble64Parameter xIn, hkSimdDouble64& ulpOut)
    {
        const hkInt64 MB = 52;
        __declspec(align(32)) hkInt64 x;

        xIn.store<1, HK_IO_SIMD_ALIGNED>((hkDouble64*)&x);
        x = x & 0x7FF0000000000000L;
        x = x - (MB << MB);
        x = (x < 0) ? 0 : x;

        ulpOut.load<1, HK_IO_SIMD_ALIGNED>((hkDouble64*)&x);
    }

    __forceinline void computeUlp(hkVector4dParameter xIn, hkVector4d& ulpOut)
    {
        __declspec(align(32)) hkUint64 buf[4];

        hkInt64Vector4 x;
        xIn.store<4, HK_IO_NATIVE_ALIGNED>((hkDouble64*)buf);
        x.load<4, HK_IO_SIMD_ALIGNED>(buf);

        hkInt64Vector4 mMask;
        mMask.setAll(0x7FF0000000000000L);
        x.setAnd(x, mMask);

        const hkUint64 MB = 52;
        hkInt64Vector4 mBits;
        mBits.setAll(MB << MB);
        x.setSub(x, mBits);

        mBits.setZero();
        hkVector4fComparison negative = x.lessZero();
        x.setSelect(negative, mBits, x);

        x.store<4, HK_IO_SIMD_ALIGNED>(buf);
        ulpOut.load<4, HK_IO_NATIVE_ALIGNED>((hkDouble64*)buf);
    }

    __forceinline void setScalarAdd(ErrorScalar& result, const ErrorScalar& lhs, const ErrorScalar& rhs)
    {
        result.m_val.setAdd(lhs.m_val, rhs.m_val);
        computeUlp(result.m_val, result.m_err);
        result.m_err.add(lhs.m_err);
        result.m_err.add(rhs.m_err);
    }

    __forceinline void setScalarMul(ErrorScalar& result, const ErrorScalar& lhs, const ErrorScalar& rhs)
    {
        result.m_val.setMul(lhs.m_val, rhs.m_val);

        hkSimdDouble64 errorLhs;
        errorLhs.setAbs(lhs.m_val);
        errorLhs.mul(rhs.m_err);

        hkSimdDouble64 errorRhs;
        errorRhs.setAbs(rhs.m_val);
        errorRhs.mul(lhs.m_err);

        hkSimdDouble64 combinedError;
        combinedError.setMul(lhs.m_err, rhs.m_err);
        combinedError.add(errorLhs);
        combinedError.add(errorRhs);

        computeUlp(result.m_val, result.m_err);
        result.m_err.add(combinedError);
    }

    __forceinline void setVector(ErrorVector& result, hkVector4dParameter value)
    {
        result.m_val = value;
        computeUlp(result.m_val, result.m_err);
    }

    __forceinline void setVector(ErrorVector& result,
                                 const ErrorScalar& x,
                                 const ErrorScalar& y,
                                 const ErrorScalar& z,
                                 const ErrorScalar& w)
    {
        result.m_val.set(x.m_val, y.m_val, z.m_val, w.m_val);
        result.m_err.set(x.m_err, y.m_err, z.m_err, w.m_err);
    }

    __forceinline void setVectorAdd(ErrorVector& result, const ErrorVector& lhs, const ErrorVector& rhs)
    {
        result.m_val.setAdd(lhs.m_val, rhs.m_val);
        computeUlp(result.m_val, result.m_err);
        result.m_err.add(lhs.m_err);
        result.m_err.add(rhs.m_err);
    }

    __forceinline void setVectorMul(ErrorVector& result, const ErrorVector& lhs, const ErrorVector& rhs)
    {
        result.m_val.setMul(lhs.m_val, rhs.m_val);

        hkVector4d errorLhs;
        errorLhs.setAbs(lhs.m_val);
        errorLhs.mul(rhs.m_err);

        hkVector4d errorRhs;
        errorRhs.setAbs(rhs.m_val);
        errorRhs.mul(lhs.m_err);

        hkVector4d combinedError;
        combinedError.setMul(lhs.m_err, rhs.m_err);
        combinedError.add(errorLhs);
        combinedError.add(errorRhs);

        computeUlp(result.m_val, result.m_err);
        result.m_err.add(combinedError);
    }

    template <hkVectorPermutation::Permutation permutation>
    __forceinline void setVectorPermutation(ErrorVector& result, const ErrorVector& value)
    {
        result.m_val.setPermutation<permutation>(value.m_val);
        result.m_err.setPermutation<permutation>(value.m_err);
    }

    __forceinline void setVectorNeg(ErrorVector& result, const ErrorVector& value)
    {
        result.m_val.setNeg<4>(value.m_val);
        result.m_err = value.m_err;
    }

    __forceinline void setVectorSub(ErrorVector& result, const ErrorVector& lhs, const ErrorVector& rhs)
    {
        ErrorVector negated;
        setVectorNeg(negated, rhs);
        setVectorAdd(result, lhs, negated);
    }

    __forceinline void setVectorCross(ErrorVector& result, const ErrorVector& lhs, const ErrorVector& rhs)
    {
        ErrorVector lhsYzx;
        setVectorPermutation<hkVectorPermutation::YZXW>(lhsYzx, lhs);
        ErrorVector lhsZxy;
        setVectorPermutation<hkVectorPermutation::ZXYW>(lhsZxy, lhs);
        ErrorVector rhsYzx;
        setVectorPermutation<hkVectorPermutation::YZXW>(rhsYzx, rhs);
        ErrorVector rhsZxy;
        setVectorPermutation<hkVectorPermutation::ZXYW>(rhsZxy, rhs);

        ErrorVector positive;
        setVectorMul(positive, lhsYzx, rhsZxy);
        ErrorVector negative;
        setVectorMul(negative, lhsZxy, rhsYzx);
        setVectorSub(result, positive, negative);
    }

    __forceinline void dot3(const ErrorVector& lhs, const ErrorVector& rhs, ErrorScalar& result)
    {
        ErrorVector products;
        setVectorMul(products, lhs, rhs);

        ErrorScalar component;
        products.getComponent<0>(result);
        products.getComponent<1>(component);
        setScalarAdd(result, component, result);
        products.getComponent<2>(component);
        setScalarAdd(result, component, result);
    }

    __forceinline void setVectorFlipSign(ErrorVector& result,
                                         const ErrorVector& value,
                                         hkVector4dComparisonParameter mask)
    {
        result.m_val.setFlipSign(value.m_val, mask);
        result.m_err = value.m_err;
    }
}

void hkcdPlanarGeometryPredicates_computeIntersectionDeterminants(const hkVector4d& planeEqnA,
                   const hkVector4d& planeEqnB,
                   const hkVector4d& planeEqnC,
                   hkcdMathErrorBoundsCalculator::Vector& determinantsOut)
{
    typedef hkcdMathErrorBoundsCalculator::Vector Vec;
    typedef hkcdMathErrorBoundsCalculator::Scalar Num;

    Vec eqnA, eqnB, eqnC;
    setVector(eqnA, planeEqnA);
    setVector(eqnB, planeEqnB);
    setVector(eqnC, planeEqnC);

    Vec xA, xB, temp;
    {
        setVectorPermutation<hkVectorPermutation::WYZX>(xA, eqnA);
        setVectorPermutation<hkVectorPermutation::WYZX>(xB, eqnB);
        setVectorPermutation<hkVectorPermutation::WYZX>(temp, eqnC);
        setVectorCross(xB, xB, temp);
    }
    Vec yA, yB;
    {
        setVectorPermutation<hkVectorPermutation::XWZY>(yA, eqnA);
        setVectorPermutation<hkVectorPermutation::XWZY>(yB, eqnB);
        setVectorPermutation<hkVectorPermutation::XWZY>(temp, eqnC);
        setVectorCross(yB, yB, temp);
    }
    Vec zA, zB;
    {
        setVectorPermutation<hkVectorPermutation::XYWZ>(zA, eqnA);
        setVectorPermutation<hkVectorPermutation::XYWZ>(zB, eqnB);
        setVectorPermutation<hkVectorPermutation::XYWZ>(temp, eqnC);
        setVectorCross(zB, zB, temp);
    }

    setVectorCross(temp, eqnB, eqnC);

    {
        Num dx;
        dot3(xA, xB, dx);
        Num dy;
        dot3(yA, yB, dy);
        Num dz;
        dot3(zA, zB, dz);
        Num dw;
        dot3(eqnA, temp, dw);
        setVector(temp, dx, dy, dz, dw);
    }

    hkVector4dComparison maskXYZ;
    maskXYZ.set<hkVector4ComparisonMask::MASK_XYZ>();
    setVectorFlipSign(determinantsOut, temp, maskXYZ);
}
}   // namespace f4m_141f1b230

// @f4 0x141f1c830
// hkcdPlanarGeometryPrimitives::Collection<28>::computeMapIndicesAlloc   hkcdplanargeometryprimitivescollection.inl:100
namespace f4m_141f1c840 {
#define g_vectordConstants g_1438287f0

namespace hkcdPlanarGeometryPrimitives
{
    template <int N>
    class Collection
    {
    protected:
        void computeMapIndicesAlloc(unsigned int allocSize, unsigned int& primaryIdxOut, unsigned int& secondaryIdxOut) const;
    };
}

// src: PC_PDB_2019 0x141f1c840
void hkcdPlanarGeometryPrimitives::Collection<28>::computeMapIndicesAlloc(unsigned int allocSize, unsigned int& primaryIdxOut, unsigned int& secondaryIdxOut) const
{
    const unsigned int msb = 31 - hkMath::countLeadingZeros(allocSize);

    unsigned int largestBlock = 5;
    if (msb - 2 < largestBlock)
        largestBlock = msb - 2;

    const unsigned int remaining = msb - largestBlock;
    const unsigned int spanSize = 1u << remaining;

    unsigned int block = (((~(1u << msb) & allocSize) - 1) + spanSize) & ~(spanSize - 1);
    block >>= remaining;

    primaryIdxOut = (block >> largestBlock) + (msb - 2);
    secondaryIdxOut = ~(1u << largestBlock) & block;
}
}   // namespace f4m_141f1c840

// @f4 0x141f1ca70
// hkSimdInt<256>::countLeadingZeros   hksimdint.inl:212
namespace f4m_141f1ca80 {
template <int BitWidth>
class hkSimdInt;

template <>
class hkSimdInt<128>
{
public:
    int countLeadingZeros() const;

private:
    __m128i m_value;
};

template <>
class hkSimdInt<256>
{
public:
    int countLeadingZeros() const;

private:
    hkSimdInt<128> m_hi;
    hkSimdInt<128> m_lo;
};

// src: PC_PDB_2019 0x141f1ca80
int hkSimdInt<256>::countLeadingZeros() const
{
    const int highZeros = m_hi.countLeadingZeros();
    if (highZeros < 128)
        return highZeros;
    return 128 + m_lo.countLeadingZeros();
}
}   // namespace f4m_141f1ca80

// @f4 0x141f1caa0
// hkSimdInt<128>::countLeadingZeros   hkssesimdint128.inl:345
namespace f4m_141f1cab0 {
namespace hkMath
{
__forceinline int countBitsSet(uint32_t number)
{
    const __m128i mask1 = _mm_set1_epi8(0x55);
    const __m128i mask2 = _mm_set1_epi8(0x33);
    const __m128i mask4 = _mm_set1_epi8(0x0F);

    __m128i cnt = _mm_cvtsi32_si128((int)number);
    cnt = _mm_add_epi8(_mm_and_si128(cnt, mask1), _mm_and_si128(_mm_srli_epi16(cnt, 1), mask1));
    cnt = _mm_add_epi8(_mm_and_si128(cnt, mask2), _mm_and_si128(_mm_srli_epi16(cnt, 2), mask2));
    cnt = _mm_and_si128(_mm_add_epi8(cnt, _mm_srli_epi16(cnt, 4)), mask4);

    __m128i sum = _mm_sad_epu8(cnt, _mm_setzero_si128());
    sum = _mm_add_epi32(_mm_shuffle_epi32(sum, 0x4e), sum);
    return _mm_cvtsi128_si32(sum);
}

template <typename T> __forceinline int countLeadingZeros(T x);
template <> __forceinline int countLeadingZeros<uint32_t>(uint32_t x)
{
    x |= (x >> 1);
    x |= (x >> 2);
    x |= (x >> 4);
    x |= (x >> 8);
    x |= (x >> 16);
    return 32 - countBitsSet(x);
}
template <> __forceinline int countLeadingZeros<uint64_t>(uint64_t x)
{
    const int loBits = countLeadingZeros<uint32_t>((uint32_t)(x & 0xFFFFFFFF));
    const int hiBits = countLeadingZeros<uint32_t>((uint32_t)((x >> 32) & 0xFFFFFFFF));
    return (hiBits < 32) ? hiBits : (32 + loBits);
}
}

template <int N> class hkSimdInt;
template <> class hkSimdInt<128>
{
public:
    __m128i m_quad;
    template <int I> inline uint64_t getDoubleWord() const { return (uint64_t)m_quad.m128i_i64[I]; }
    int countLeadingZeros() const;
};

// src: hkPlanarPrelude.h
int hkSimdInt<128>::countLeadingZeros() const
{
    const int nz1 = (int)hkMath::countLeadingZeros<uint64_t>(getDoubleWord<1>());
    const int nz0 = (int)hkMath::countLeadingZeros<uint64_t>(getDoubleWord<0>());
    return nz1 + (nz1 >> 6) * nz0;
}
}   // namespace f4m_141f1cab0

// @f4 0x141f1ccf0
// hkcdPlanarGeometryPrimitives::Collection<28>::create   hkcdplanargeometryprimitivescollection.inl:412
namespace f4m_141f1cd00 {
// src: PC_PDB_2019 0x141f1cd00

extern "C" char hkContainerHeapAllocator_s_alloc[64];
struct HkHeapAlloc_14382a4d0 { hkMemoryAllocator& get(const void*) { return *(hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc; } };

namespace hkcdPlanarGeometryPrimitives
{
	
	template <int LogMaxN>
	class Collection : public hkReferencedObject
	{
		public:
			static const struct hkInternalClassMember Members[]; static const hkClass& __cdecl staticClass(); struct DefaultStruct;

			
			
			
			enum
			{
				LOG_MIN_BLOCK_SIZE	= 2,										
				LOG_MAX_BLOCK_SIZE	= LogMaxN,									
				MIN_BLOCK_SIZE		= (1 << LOG_MIN_BLOCK_SIZE),				
				MAX_BLOCK_SIZE		= (1 << LOG_MAX_BLOCK_SIZE),				
				LOG_MAX_DIVISIONS	= 5,										
				MAX_DIVISIONS		= (1 << LOG_MAX_DIVISIONS),					
				NUM_SECONDARY_BMPS	= LOG_MAX_BLOCK_SIZE - LOG_MIN_BLOCK_SIZE,	

				
				INVALID_BLOCK_ADDR	= 0,

				
				END_PAYLOAD_BIT		= LogMaxN			+ 1,	
				END_BLOCK_BIT		= END_PAYLOAD_BIT	+ 1,	
				FREE_BLOCK_BIT		= END_BLOCK_BIT		+ 1,	
				END_PAYLOAD_FLAG	= 1 << END_PAYLOAD_BIT,
				END_BLOCK_FLAG		= 1 << END_BLOCK_BIT,
				FREE_BLOCK_FLAG		= 1 << FREE_BLOCK_BIT,

				BLOCK_FLAGS_MASK	= (hkUint32)(-1 << END_PAYLOAD_BIT),
				PAYLOAD_MASK		= ~BLOCK_FLAGS_MASK,
			};

		protected:

			
			struct Block
			{
				
				__forceinline void setAllocated();
				__forceinline int isAllocated() const;

				
				__forceinline void setFree();
				__forceinline int isFree() const;

				
				__forceinline void setSize(int size);
				__forceinline hkUint32 getSize() const;

				
				__forceinline hkUint32 getPrevBlockAddress() const;
				__forceinline void setPrevBlockAddress(hkUint32 prevAddr);

				
				__forceinline hkUint32 getNextBlockAddress() const;
				__forceinline void setNextBlockAddress(hkUint32 nextAddr);

				hkUint32 m_prevBlockAddr;		
				hkUint32 m_nextBlockAddr;		
				hkUint32 m_size;				
				hkUint32 m_endTerminator;		
			};

		public:

			
			__forceinline Collection() {}

			
			Collection(class hkFinishLoadedObjectFlag flag)
			:	hkReferencedObject(flag)
			,	m_storage(flag)
			{}

			
			hkUint32 blockAlloc(hkUint32& blockSize);

			
			__forceinline void blockFree(hkUint32 blockAddr);
			void blockFree(hkUint32 blockAddr, hkUint32 payloadLen);

			
			__forceinline void create(int initialFreeSize);

			
			void clear();

			
			void copy(const Collection& other);

			
			__forceinline void expandStorage(hkUint32 allocSize);

		protected:

			
			__forceinline const Block* getFreeBlock(hkUint32 polyId) const;
			__forceinline Block* accessFreeBlock(hkUint32 polyId);

			
			
			__forceinline void computeMapIndicesAlloc(hkUint32 allocSize, hkUint32& primaryIdxOut, hkUint32& secondaryIdxOut) const;

			
			__forceinline hkUint32 searchForSuitableBlock(hkUint32& primaryIdxOut, hkUint32& secondaryIdxOut) const;

			
			__forceinline void computeMapIndicesSearch(hkUint32 blockSize, hkUint32& primaryIdxOut, hkUint32& secondaryIdxOut) const;

			
			__forceinline void insert(hkUint32 blockAddr);

			
			__forceinline void remove(hkUint32 blockAddr, hkUint32 primaryIdx, hkUint32 secondaryIdx);

			
			__forceinline int isPrevPhysicalBlockFree(hkUint32 blockAddr) const;

			
			__forceinline hkUint32 getPrevFreePhysicalBlockSize(hkUint32 blockAddr) const;

			
			__forceinline hkUint32 computeBlockSize(hkUint32 blockAddr) const;

			
			__forceinline hkUint32 computePayloadSize(hkUint32 blockAddr) const;

			
			__forceinline hkUint32 getNextAllocatedAddress(hkUint32 blockAddr) const;

			
			__forceinline hkUint32 getPrevAllocatedAddress(int blockAddr) const;

		protected:

			hkArray<int, HkHeapAlloc_14382a4d0> m_storage;	

			
			
			hkUint32 m_primaryBitmap;

			
			
			
			hkUint32 m_secondaryBitmaps[NUM_SECONDARY_BMPS];

			
			hkUint32 m_freeBlocks[NUM_SECONDARY_BMPS][MAX_DIVISIONS];		
	};
}












template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::setAllocated()
{
	m_prevBlockAddr &= ~FREE_BLOCK_FLAG;
	reinterpret_cast<int*>(this)[m_size - 1] &= ~FREE_BLOCK_FLAG;
}

template <int LogMaxN>
__forceinline int hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::isAllocated() const
{
	return !isFree();
}




template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::setFree()
{
	m_prevBlockAddr |= FREE_BLOCK_FLAG;
	reinterpret_cast<int*>(this)[m_size - 1] |= FREE_BLOCK_FLAG;
}

template <int LogMaxN>
__forceinline int hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::isFree() const
{
	const hkUint32 f = (m_prevBlockAddr & FREE_BLOCK_FLAG);
	;
	return f;
}




template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::setSize(int size)
{
	
	
	m_size = size;
	reinterpret_cast<int*>(this)[size - 2] = size;
	reinterpret_cast<int*>(this)[size - 1] |= END_BLOCK_FLAG;
}

template <int LogMaxN>
__forceinline hkUint32 hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::getSize() const
{
	;
	;
	return m_size;
}




template <int LogMaxN>
__forceinline hkUint32 hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::getPrevBlockAddress() const
{
	return m_prevBlockAddr & PAYLOAD_MASK;
}

template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::setPrevBlockAddress(hkUint32 prevAddr)
{
	m_prevBlockAddr = (prevAddr & PAYLOAD_MASK) | (m_prevBlockAddr & BLOCK_FLAGS_MASK);
}




template <int LogMaxN>
__forceinline hkUint32 hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::getNextBlockAddress() const
{
	return m_nextBlockAddr;
}

template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::setNextBlockAddress(hkUint32 nextAddr)
{
	m_nextBlockAddr = nextAddr;
}





template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::computeMapIndicesAlloc(hkUint32 allocSize, hkUint32& primaryIdxOut, hkUint32& secondaryIdxOut) const
{
	const hkUint32 M	= 31 - hkMath::countLeadingZeros(allocSize);									
	hkUint32 n			= allocSize & (~(1 << M));														
	const hkUint32 G	= hkMath::min2<hkUint32, hkUint32>(M - LOG_MIN_BLOCK_SIZE, LOG_MAX_DIVISIONS);	
	n					= ( ((n) + ((1 << (M - G))-1)) & (~((1 << (M - G))+(n)*0-1)) );											
	const hkUint32 K	= n >> (M - G);																	
	;														

	
	primaryIdxOut	= M + (K >> G) - LOG_MIN_BLOCK_SIZE;
	secondaryIdxOut	= K & (~(1 << G));
}




template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::computeMapIndicesSearch(hkUint32 blockSize, hkUint32& primaryIdxOut, hkUint32& secondaryIdxOut) const
{
	const hkUint32 M	= 31 - hkMath::countLeadingZeros(blockSize);									
	hkUint32 n			= blockSize & (~(1 << M));														
	const hkUint32 G	= hkMath::min2<hkUint32, hkUint32>(M - LOG_MIN_BLOCK_SIZE, LOG_MAX_DIVISIONS);	
	const hkUint32 K	= n >> (M - G);																	
	;														

	
	primaryIdxOut	= M - LOG_MIN_BLOCK_SIZE;
	secondaryIdxOut	= K;
}




template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::insert(hkUint32 blockAddr)
{
	
	Block* block		= accessFreeBlock(blockAddr);
	const hkUint32 blockSize	= block->getSize();
	hkUint32 primaryIdx, secondaryIdx;
	computeMapIndicesSearch(blockSize, primaryIdx, secondaryIdx);

	
	{
		
		
		
		hkUint32& headAddr	= m_freeBlocks[primaryIdx][secondaryIdx];
		Block* head	= accessFreeBlock(headAddr);

		block->setNextBlockAddress(headAddr);
		block->setPrevBlockAddress(INVALID_BLOCK_ADDR);
		head->setPrevBlockAddress(blockAddr);
		headAddr = blockAddr;

		
		m_primaryBitmap					|= (1 << primaryIdx);
		m_secondaryBitmaps[primaryIdx]	|= (1 << secondaryIdx);
	}
}




template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::remove(hkUint32 blockAddr, hkUint32 primaryIdx, hkUint32 secondaryIdx)
{
	
	Block* block			= accessFreeBlock(blockAddr);
	const hkUint32 nextBlockAddr	= block->getNextBlockAddress();
	const hkUint32 prevBlockAddr	= block->getPrevBlockAddress();

	
	Block* next = accessFreeBlock(nextBlockAddr);
	Block* prev = accessFreeBlock(prevBlockAddr);
	next->setPrevBlockAddress(prevBlockAddr);
	prev->setNextBlockAddress(nextBlockAddr);

	
	if ( m_freeBlocks[primaryIdx][secondaryIdx] == blockAddr )
	{
		m_freeBlocks[primaryIdx][secondaryIdx] = nextBlockAddr;

		
		if ( nextBlockAddr == INVALID_BLOCK_ADDR )
		{
			m_secondaryBitmaps[primaryIdx] &= ~(1 << secondaryIdx);

			
			if ( !m_secondaryBitmaps[primaryIdx] )
			{
				m_primaryBitmap &= ~(1 << primaryIdx);
			}
		}
	}
}




template <int LogMaxN>
__forceinline hkUint32 hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::searchForSuitableBlock(hkUint32& primaryIdx, hkUint32& secondaryIdx) const
{
	
	hkUint32 secondaryMap = m_secondaryBitmaps[primaryIdx] & (-1 << secondaryIdx);
	if ( !secondaryMap )
	{
		
		const hkUint32 primaryMap = m_primaryBitmap & (-1 << (primaryIdx + 1));
		if ( !primaryMap )
		{
			
			return INVALID_BLOCK_ADDR;
		}

		primaryIdx		= hkMath::countTrailingZeros(primaryMap);
		secondaryMap	= m_secondaryBitmaps[primaryIdx];
	}

	
	;
	secondaryIdx = hkMath::countTrailingZeros(secondaryMap);

	
	;
	return m_freeBlocks[primaryIdx][secondaryIdx];
}




template <int LogMaxN>
__forceinline const typename hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block*
	hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::getFreeBlock(hkUint32 polyId) const
{
	return reinterpret_cast<const Block*>(&m_storage[polyId]);
}

template <int LogMaxN>
__forceinline typename hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block*
	hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::accessFreeBlock(hkUint32 polyId)
{
	return reinterpret_cast<Block*>(&m_storage[polyId]);
}




template <int LogMaxN>
__forceinline int hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::isPrevPhysicalBlockFree(hkUint32 blockAddr) const
{
	
	const hkUint32 prevBlockEnd = m_storage[blockAddr - 1];
	;
	return (int)(prevBlockEnd & FREE_BLOCK_FLAG);
}




template <int LogMaxN>
__forceinline hkUint32 hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::getPrevFreePhysicalBlockSize(hkUint32 blockAddr) const
{
	;
	;
	return m_storage[blockAddr - 2];
}




template <int LogMaxN>
__forceinline hkUint32 hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::computeBlockSize(hkUint32 blockAddr) const
{
	hkUint32 nextBlockAddr = blockAddr;
	while ( !(m_storage[nextBlockAddr++] & END_BLOCK_FLAG) ) {}
	return nextBlockAddr - blockAddr;
}




template <int LogMaxN>
__forceinline hkUint32 hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::computePayloadSize(hkUint32 blockAddr) const
{
	hkUint32 nextBlockAddr = blockAddr;
	while ( !(m_storage[nextBlockAddr++] & END_PAYLOAD_FLAG) ) {}
	return nextBlockAddr - blockAddr;
}




template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::expandStorage(hkUint32 allocSize)
{
	
	hkUint32 blockAddr = m_storage.getSize() - MIN_BLOCK_SIZE;
	m_storage.setSize(blockAddr);								
	m_storage.setSize(blockAddr + allocSize + MIN_BLOCK_SIZE, 0);
	m_storage.setSize(m_storage.getCapacity(), 0);				
	const hkUint32 lastAddr	= m_storage.getSize() - MIN_BLOCK_SIZE;
	const hkUint32 freeSize	= lastAddr - blockAddr;

	
	Block* freeBlock	= accessFreeBlock(blockAddr);
	Block* lastBlock	= accessFreeBlock(lastAddr);

	
	freeBlock->setSize(freeSize);			lastBlock->setSize(MIN_BLOCK_SIZE);
	freeBlock->setFree();					lastBlock->setAllocated();
	freeBlock->setNextBlockAddress(0);		lastBlock->setNextBlockAddress(0);
	freeBlock->setPrevBlockAddress(0);		lastBlock->setPrevBlockAddress(0);

	
	if ( isPrevPhysicalBlockFree(blockAddr) )
	{
		
		const hkUint32 prevBlockSize	= getPrevFreePhysicalBlockSize(blockAddr);
		const hkUint32 prevBlockAddr	= blockAddr - prevBlockSize;
		Block* prevBlock		= accessFreeBlock(prevBlockAddr);
		;						
		;	

		
		hkUint32 primaryIdx, secondaryIdx;
		computeMapIndicesSearch(prevBlockSize, primaryIdx, secondaryIdx);
		remove(prevBlockAddr, primaryIdx, secondaryIdx);

		
		m_storage[blockAddr - 1] = m_storage[blockAddr] = 0;

		
		prevBlock->setSize(prevBlockSize + freeSize);
		prevBlock->setFree();
		prevBlock->setNextBlockAddress(0);
		prevBlock->setPrevBlockAddress(0);

		blockAddr = prevBlockAddr;
	}

	
	insert(blockAddr);
}




template <int LogMaxN>
hkUint32 hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::blockAlloc(hkUint32& allocSizeOut)
{
	
	const hkUint32 allocSize = allocSizeOut;
	hkUint32 primaryIdx = 0, secondaryIdx = 0;
	computeMapIndicesAlloc(allocSize, primaryIdx, secondaryIdx);
	hkUint32 blockAddr = searchForSuitableBlock(primaryIdx, secondaryIdx);

	
	if ( blockAddr == INVALID_BLOCK_ADDR )
	{
		const hkUint32 M			= (primaryIdx + LOG_MIN_BLOCK_SIZE);
		const hkUint32 G			= hkMath::min2<hkUint32, hkUint32>(primaryIdx, LOG_MAX_DIVISIONS);
		const hkUint32 expandSize	= (1 << M) + secondaryIdx * (1 << (M - G));
		;

		expandStorage(expandSize);
		blockAddr = searchForSuitableBlock(primaryIdx, secondaryIdx);
	}

	
	;

	
	Block* block		= accessFreeBlock(blockAddr);
	const hkUint32 blockSize	= block->getSize();
	;

	
	remove(blockAddr, primaryIdx, secondaryIdx);
	;

	
	allocSizeOut = blockSize;
	if ( blockSize >= allocSize + MIN_BLOCK_SIZE )
	{
		
		const hkUint32 remainingSize		= blockSize - allocSize;
		const hkUint32 remainingBlockAddr	= blockAddr + allocSize;
		Block* remainingBlock		= accessFreeBlock(remainingBlockAddr);

		
		block->setSize(allocSize);
		remainingBlock->setSize(remainingSize);
		remainingBlock->setFree();
		remainingBlock->setNextBlockAddress(0);
		remainingBlock->setPrevBlockAddress(0);

		
		allocSizeOut = allocSize;
		insert(remainingBlockAddr);
	}

	
	block->setAllocated();
	return blockAddr;
}




template <int LogMaxN>
void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::create(int initialFreeSize)
{
	
	m_storage.setSize(0);
	m_storage.setSize((MIN_BLOCK_SIZE << 1) + initialFreeSize, 0);
	const hkUint32 firstBlockAddr	= 0;
	const hkUint32 midBlockAddr	= firstBlockAddr + MIN_BLOCK_SIZE;
	const hkUint32 lastBlockAddr	= midBlockAddr + initialFreeSize;

	
	
	Block* firstBlock	= accessFreeBlock(firstBlockAddr);
	Block* midBlock		= accessFreeBlock(midBlockAddr);
	Block* lastBlock	= accessFreeBlock(lastBlockAddr);

	
	firstBlock->setSize(MIN_BLOCK_SIZE);	midBlock->setSize(initialFreeSize);	lastBlock->setSize(MIN_BLOCK_SIZE);
	firstBlock->setAllocated();				midBlock->setFree();				lastBlock->setAllocated();
	firstBlock->setNextBlockAddress(0);		midBlock->setNextBlockAddress(0);	lastBlock->setNextBlockAddress(0);
	firstBlock->setPrevBlockAddress(0);		midBlock->setPrevBlockAddress(0);	lastBlock->setPrevBlockAddress(0);

	
	insert(midBlockAddr);
}




template <int LogMaxN>
void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::clear()
{
	
	m_storage.setSize(0);
	m_storage.setSize((MIN_BLOCK_SIZE << 1), 0);
	Block* firstBlock	= accessFreeBlock(0);
	Block* lastBlock	= accessFreeBlock(MIN_BLOCK_SIZE);

	
	firstBlock->setSize(MIN_BLOCK_SIZE);	lastBlock->setSize(MIN_BLOCK_SIZE);
	firstBlock->setAllocated();				lastBlock->setAllocated();
	firstBlock->setNextBlockAddress(0);		lastBlock->setNextBlockAddress(0);
	firstBlock->setPrevBlockAddress(0);		lastBlock->setPrevBlockAddress(0);

	
	m_primaryBitmap	= 0;
	for (int i = 0; i < NUM_SECONDARY_BMPS; i++)
	{
		m_secondaryBitmaps[i] = 0;
		for (int j = 0; j < MAX_DIVISIONS; j++)
		{
			m_freeBlocks[i][j] = INVALID_BLOCK_ADDR;
		}
	}
}




template <int LogMaxN>
void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::copy(const Collection& other)
{
	
	m_storage.setSize(0);
	m_storage.append(other.m_storage);





	
	m_primaryBitmap	= other.m_primaryBitmap;
	for (int i = 0; i < NUM_SECONDARY_BMPS; i++)
	{
		m_secondaryBitmaps[i] = other.m_secondaryBitmaps[i];
		for (int j = 0; j < MAX_DIVISIONS; j++)
		{
			m_freeBlocks[i][j] = other.m_freeBlocks[i][j];
		}
	}
}




template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::blockFree(hkUint32 blockAddr)
{
	
	;
	blockFree(blockAddr, computePayloadSize(blockAddr));
}

template <int LogMaxN>
void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::blockFree(hkUint32 blockAddr, hkUint32 payloadLen)
{
	
	;
	;
	m_storage[blockAddr + payloadLen - 1] &= ~END_PAYLOAD_FLAG;

	
	Block* block	= accessFreeBlock(blockAddr);
	hkUint32 blockSize	= computeBlockSize(blockAddr);
	;

	
	block->setSize(blockSize);
	block->setFree();
	block->setNextBlockAddress(0);
	block->setPrevBlockAddress(0);

	
	if ( isPrevPhysicalBlockFree(blockAddr) )
	{
		
		const hkUint32 prevBlockSize	= getPrevFreePhysicalBlockSize(blockAddr);
		const hkUint32 prevBlockAddr	= blockAddr - prevBlockSize;
		Block* prevBlock		= accessFreeBlock(prevBlockAddr);
		;						
		;	

		
		hkUint32 primaryIdx, secondaryIdx;
		computeMapIndicesSearch(prevBlockSize, primaryIdx, secondaryIdx);
		remove(prevBlockAddr, primaryIdx, secondaryIdx);

		
		m_storage[blockAddr - 1] = m_storage[blockAddr] = 0;

		
		prevBlock->setSize(prevBlockSize + blockSize);
		prevBlock->setFree();
		prevBlock->setNextBlockAddress(0);
		prevBlock->setPrevBlockAddress(0);

		blockSize  += prevBlockSize;
		blockAddr	= prevBlockAddr;
		block		= accessFreeBlock(blockAddr);
	}

	
	const hkUint32 nextBlockAddr	= blockAddr + blockSize;
	Block* nextBlock		= accessFreeBlock(nextBlockAddr);
	if ( nextBlock->isFree() )
	{
		
		const hkUint32 nextBlockSize = nextBlock->getSize();

		
		hkUint32 primaryIdx, secondaryIdx;
		computeMapIndicesSearch(nextBlockSize, primaryIdx, secondaryIdx);
		remove(nextBlockAddr, primaryIdx, secondaryIdx);

		
		m_storage[nextBlockAddr - 1] = m_storage[nextBlockAddr] = 0;

		
		block->setSize(blockSize + nextBlockSize);
		block->setFree();
		block->setNextBlockAddress(0);
		block->setPrevBlockAddress(0);
	}

	
	insert(blockAddr);
}




template <int LogMaxN>
__forceinline hkUint32 hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::getNextAllocatedAddress(hkUint32 blockAddr) const
{
	const hkUint32 maxAddr	= m_storage.getSize() - MIN_BLOCK_SIZE;

	
	do
	{
		const Block* block = getFreeBlock(blockAddr);
		if ( block->isAllocated() )
		{
			while ( !(m_storage[blockAddr++] & END_BLOCK_FLAG) ) {}
		}
		else
		{
			
			const hkUint32 blockSize = block->getSize();
			blockAddr += blockSize;
		}
	} while ( (blockAddr < maxAddr) && getFreeBlock(blockAddr)->isFree() );

	return (blockAddr < maxAddr) ? blockAddr : (int)INVALID_BLOCK_ADDR;
}




template <int LogMaxN>
__forceinline hkUint32 hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::getPrevAllocatedAddress(int blockAddr) const
{
	
	do
	{
		if ( isPrevPhysicalBlockFree((hkUint32)blockAddr) )
		{
			
			const hkUint32 prevBlockSize = getPrevFreePhysicalBlockSize(blockAddr);
			blockAddr -= prevBlockSize;
		}
		else
		{
			;
			;
			blockAddr -= 2;	
			while ( !((blockAddr < INVALID_BLOCK_ADDR) || (m_storage[blockAddr] & END_BLOCK_FLAG)) )
			{
				blockAddr--;
			}
			;
			blockAddr++;
		}
	} while ( (blockAddr > INVALID_BLOCK_ADDR) && getFreeBlock(blockAddr)->isFree() );

	return blockAddr;
}

void (hkcdPlanarGeometryPrimitives::Collection<28>::* g_create)(int) = &hkcdPlanarGeometryPrimitives::Collection<28>::create;
}   // namespace f4m_141f1cd00

// @f4 0x141f1cf60
// hkVector4d::distanceTo   hkvector4d.inl:1085
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141f1cf70 {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

// src: PC_PDB_2019 0x141f1cf70
hkSimdDouble64& hkVector4dDistanceTo(const hkVector4d& point, hkSimdDouble64& result, const hkVector4d& other)
{
    result = point.distanceTo(other);
    return result;
}
}   // namespace f4m_141f1cf70
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141f1cff0
// hkVector4d::distanceToSquared   hkvector4d.inl:541
namespace f4m_141f1d000 {
class hkQuadDouble64
{
public:
    __m128d m_lo;
    __m128d m_hi;
};

class hkSimdDouble64
{
public:
    hkSimdDouble64() {}
    hkSimdDouble64(__m128d real) : m_real(real) {}
    __m128d m_real;
};

class hkVector4d
{
public:
    hkQuadDouble64 m_quad;

    hkSimdDouble64 distanceToSquared(const hkVector4d& p) const;
};

// src: PC_PDB_2019 0x141f1d000
hkSimdDouble64 hkVector4d::distanceToSquared(const hkVector4d& p) const
{
    __declspec(align(32)) double w[4];
    w[0] = 0.0;
    w[1] = 0.0;
    w[2] = 0.0;
    w[3] = 0.0;
    __m128d lo = _mm_sub_pd(m_quad.m_lo, p.m_quad.m_lo);
    __m128d hi = _mm_sub_pd(m_quad.m_hi, p.m_quad.m_hi);
    lo = _mm_mul_pd(lo, lo);
    hi = _mm_mul_pd(hi, hi);
    __m128d r = _mm_unpacklo_pd(lo, lo);
    __m128d y = _mm_unpackhi_pd(lo, lo);
    __m128d z = _mm_unpacklo_pd(hi, hi);
    r = _mm_add_pd(r, y);
    r = _mm_add_pd(r, z);
    return hkSimdDouble64(r);
}
}   // namespace f4m_141f1d000

// @f4 0x141f1d140
// hkArray<hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>,hkContainerHeapAllocator>::expandBy   hkarray.h:352
namespace f4m_141f1d150 {
// src: placeholder name hkArray_expandBy (the real member is an hkArray method; shape and callee from local disassembly)
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct hkResult { int res; hkResult(int r) : res(r) {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator &allocator, void *array, int numElem, int sizeElem); };
struct hkElemStub_141f1d150 { char bytes[4]; };
struct hkArrayStub_141f1d150 {
    hkElemStub_141f1d150 *data; int size; int capacityAndFlags;
    hkElemStub_141f1d150 *hkArray_expandBy(int n);
};
hkElemStub_141f1d150 *hkArrayStub_141f1d150::hkArray_expandBy(int n)
{
    int oldSize = size;
    int newSize = oldSize + n;
    int cap = capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int want = cap * 2;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newSize < want ? want : newSize, 4);
    }
    hkElemStub_141f1d150 *p = data + oldSize;
    size += n;
    return p;
}
}   // namespace f4m_141f1d150

// @f4 0x141f1d1b0
// hkArray<hkVector4d,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_141f1d1c0 {
struct Entry_141f1d1c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct EntryArray_141f1d1c0
{
    Entry_141f1d1c0* data;
    int32_t size;
    uint32_t flags;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lock, EntryArray_141f1d1c0* array, uint32_t count);

Entry_141f1d1c0* hkArray_expandOne(EntryArray_141f1d1c0* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x20);

    return array->data + array->size++;
}
}   // namespace f4m_141f1d1c0

// @f4 0x141f1d200
// hkcdPlanarGeometryPrimitives::Collection<28>::expandStorage   hkcdplanargeometryprimitivescollection.inl:295
namespace f4m_141f1d210 {
// src: PC_PDB_2019 0x141f1d210

extern "C" char hkContainerHeapAllocator_s_alloc[64];
struct HkHeapAlloc_14382a4d0 { hkMemoryAllocator& get(const void*) { return *(hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc; } };

namespace hkcdPlanarGeometryPrimitives
{
	/// Low-level memory management for a collection of primitives
	template <int LogMaxN>
	class Collection : public hkReferencedObject
	{
		public:
			static const struct hkInternalClassMember Members[]; static const hkClass& __cdecl staticClass(); struct DefaultStruct;

			/// Constants. We store free blocks in lists as follows:
			///		32 - LOG_MIN_BLOCK_SIZE master lists, each storing free blocks with sizes between [2^M, 2^(M + 1) - 1]
			///		Each master list is divided into a set of sub-lists, the number of divisions being maximum 32.
			enum
			{
				LOG_MIN_BLOCK_SIZE	= 2,										///< L = log_2(MIN_BLOCK_SIZE)
				LOG_MAX_BLOCK_SIZE	= LogMaxN,									///< Cannot allocate more than this, as we would overwrite our block flags
				MIN_BLOCK_SIZE		= (1 << LOG_MIN_BLOCK_SIZE),				///< Minimum block size is 4 ints.
				MAX_BLOCK_SIZE		= (1 << LOG_MAX_BLOCK_SIZE),				///< Maximum block size in ints.
				LOG_MAX_DIVISIONS	= 5,										///< log_2(MAX_DIVISIONS)
				MAX_DIVISIONS		= (1 << LOG_MAX_DIVISIONS),					///< We divide blocks into at most 32 subdivisions
				NUM_SECONDARY_BMPS	= LOG_MAX_BLOCK_SIZE - LOG_MIN_BLOCK_SIZE,	///< The number of secondary bitmaps

				/// The first block is reserved for internal use, so we use address 0 to mark invalid addresses.
				INVALID_BLOCK_ADDR	= 0,

				/// Special block markers
				END_PAYLOAD_BIT		= LogMaxN			+ 1,	///< Marks the end of the used data in an allocated block.
				END_BLOCK_BIT		= END_PAYLOAD_BIT	+ 1,	///< Marks the end of the allocated block.
				FREE_BLOCK_BIT		= END_BLOCK_BIT		+ 1,	///< Marks a free block
				END_PAYLOAD_FLAG	= 1 << END_PAYLOAD_BIT,
				END_BLOCK_FLAG		= 1 << END_BLOCK_BIT,
				FREE_BLOCK_FLAG		= 1 << FREE_BLOCK_BIT,

				BLOCK_FLAGS_MASK	= (hkUint32)(-1 << END_PAYLOAD_BIT),
				PAYLOAD_MASK		= ~BLOCK_FLAGS_MASK,
			};

		protected:

			// A free memory block
			struct Block
			{
				/// Marks the block as allocated
				__forceinline void setAllocated();
				__forceinline int isAllocated() const;

				/// Marks the block as free
				__forceinline void setFree();
				__forceinline int isFree() const;

				/// Gets / Sets the size of the block
				__forceinline void setSize(int size);
				__forceinline hkUint32 getSize() const;

				// Gets / Sets the previous block address
				__forceinline hkUint32 getPrevBlockAddress() const;
				__forceinline void setPrevBlockAddress(hkUint32 prevAddr);

				// Gets / Sets the next block address
				__forceinline hkUint32 getNextBlockAddress() const;
				__forceinline void setNextBlockAddress(hkUint32 nextAddr);

				hkUint32 m_prevBlockAddr;		///< Address of the previous free block in the list
				hkUint32 m_nextBlockAddr;		///< Address of the next free block in the list
				hkUint32 m_size;				///< Block size (in ints)
				hkUint32 m_endTerminator;		///< Block end terminator
			};

		public:

			/// Constructor
			__forceinline Collection() {}

			/// Serialization constructor
			Collection(class hkFinishLoadedObjectFlag flag)
			:	hkReferencedObject(flag)
			,	m_storage(flag)
			{}

			/// Allocates a block having the given size (in ints).
			hkUint32 blockAlloc(hkUint32& blockSize);

			/// Frees the given polygon
			__forceinline void blockFree(hkUint32 blockAddr);
			void blockFree(hkUint32 blockAddr, hkUint32 payloadLen);

			/// Creates the collection with the given initial size
			void create(int initialFreeSize);

			/// Deallocates all polygons
			void clear();

			/// Copies the given polygon collection over this
			void copy(const Collection& other);

			// Expands the available storage by at least the requested size.
			__forceinline void expandStorage(hkUint32 allocSize);

		protected:

			// Retrieves the free block at the given Id.
			__forceinline const Block* getFreeBlock(hkUint32 polyId) const;
			__forceinline Block* accessFreeBlock(hkUint32 polyId);

			/// Computes the primary and secondary map indices for allocating a block of size n.
			/// The size is augmented to a higher value such that the indices always point to blocks with size >= n.
			__forceinline void computeMapIndicesAlloc(hkUint32 allocSize, hkUint32& primaryIdxOut, hkUint32& secondaryIdxOut) const;

			/// Searches for a suitable free block
			__forceinline hkUint32 searchForSuitableBlock(hkUint32& primaryIdxOut, hkUint32& secondaryIdxOut) const;

			/// Computes the primary and secondary map indices for inserting a block of size n into the free lists.
			__forceinline void computeMapIndicesSearch(hkUint32 blockSize, hkUint32& primaryIdxOut, hkUint32& secondaryIdxOut) const;

			/// Inserts a free block into one of the lists
			__forceinline void insert(hkUint32 blockAddr);

			// Removes a free block from the given free list.
			__forceinline void remove(hkUint32 blockAddr, hkUint32 primaryIdx, hkUint32 secondaryIdx);

			// Returns true if the previous physical block relative to the given address is free
			__forceinline int isPrevPhysicalBlockFree(hkUint32 blockAddr) const;

			// Returns the size of the previous block. This function will succeed only if the block is free and assert otherwise!
			__forceinline hkUint32 getPrevFreePhysicalBlockSize(hkUint32 blockAddr) const;

			// Computes the size of the given allocated block
			__forceinline hkUint32 computeBlockSize(hkUint32 blockAddr) const;

			/// Computes the payload size of the given allocated block
			__forceinline hkUint32 computePayloadSize(hkUint32 blockAddr) const;

			/// Returns the next allocated block address
			__forceinline hkUint32 getNextAllocatedAddress(hkUint32 blockAddr) const;

			/// Returns the previous allocated block address
			__forceinline hkUint32 getPrevAllocatedAddress(int blockAddr) const;

		protected:

			hkArray<int, HkHeapAlloc_14382a4d0> m_storage;	///< The memory buffer

			/// Primary free blocks bit-field. If the I-th bit is set, we have available
			/// free blocks with sizes in [2^(I + L), 2^(I + L + 1) - 1]
			hkUint32 m_primaryBitmap;

			/// Secondary free blocks bit-fields. If the I-th bit of the M-th bitmap is set, we have available
			/// free blocks with sizes[2^(M + L) + I * 2^(M + L - G), 2^(M + L) + (I + 1) * 2^(M + L - G) - 1],
			/// where G = min(M, LOG_MAX_DIVISIONS)
			hkUint32 m_secondaryBitmaps[NUM_SECONDARY_BMPS];

			/// Heads of the free block lists
			hkUint32 m_freeBlocks[NUM_SECONDARY_BMPS][MAX_DIVISIONS];		//+overridetype(hkUint32[NUM_SECONDARY_BMPS*MAX_DIVISIONS])
	};
}

/*
 *
 * Confidential Information of Telekinesys Research Limited (t/a Havok). Not for disclosure or distribution without Havok's
 * prior written consent. This software contains code, techniques and know-how which is confidential and proprietary to Havok.
 * Product and Trade Secret source code contains trade secrets of Havok. Havok Software (C) Copyright 1999-2014 Telekinesys Research Limited t/a Havok. All Rights Reserved. Use of this software is subject to the terms of an end user license agreement.
 *
 */

//
//	Marks the block as allocated

template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::setAllocated()
{
	m_prevBlockAddr &= ~FREE_BLOCK_FLAG;
	reinterpret_cast<int*>(this)[m_size - 1] &= ~FREE_BLOCK_FLAG;
}

template <int LogMaxN>
__forceinline int hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::isAllocated() const
{
	return !isFree();
}

//
//	Marks the block as free

template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::setFree()
{
	m_prevBlockAddr |= FREE_BLOCK_FLAG;
	reinterpret_cast<int*>(this)[m_size - 1] |= FREE_BLOCK_FLAG;
}

template <int LogMaxN>
__forceinline int hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::isFree() const
{
	const hkUint32 f = (m_prevBlockAddr & FREE_BLOCK_FLAG);
	;
	return f;
}

//
//	Gets / Sets the size of the block

template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::setSize(int size)
{
	// Store the size twice, once in m_size and another time in this[size - 1],
	// so we can retrieve it when accessing a block from the left
	m_size = size;
	reinterpret_cast<int*>(this)[size - 2] = size;
	reinterpret_cast<int*>(this)[size - 1] |= END_BLOCK_FLAG;
}

template <int LogMaxN>
__forceinline hkUint32 hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::getSize() const
{
	;
	;
	return m_size;
}

//
//	Gets / Sets the previous block address

template <int LogMaxN>
__forceinline hkUint32 hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::getPrevBlockAddress() const
{
	return m_prevBlockAddr & PAYLOAD_MASK;
}

template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::setPrevBlockAddress(hkUint32 prevAddr)
{
	m_prevBlockAddr = (prevAddr & PAYLOAD_MASK) | (m_prevBlockAddr & BLOCK_FLAGS_MASK);
}

//
//	Gets / Sets the next block address

template <int LogMaxN>
__forceinline hkUint32 hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::getNextBlockAddress() const
{
	return m_nextBlockAddr;
}

template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::setNextBlockAddress(hkUint32 nextAddr)
{
	m_nextBlockAddr = nextAddr;
}

//
//	Computes the primary and secondary map indices for allocating a block of size n.
//	The size is augmented to a higher value such that the indices always point to blocks with size >= n.

template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::computeMapIndicesAlloc(hkUint32 allocSize, hkUint32& primaryIdxOut, hkUint32& secondaryIdxOut) const
{
	const hkUint32 M	= 31 - hkMath::countLeadingZeros(allocSize);									// Compute M such that allocSize is in [2^M, 2^(M + 1) - 1]
	hkUint32 n			= allocSize & (~(1 << M));														// Cancel-out the base alloc size, i.e. 2^M
	const hkUint32 G	= hkMath::min2<hkUint32, hkUint32>(M - LOG_MIN_BLOCK_SIZE, LOG_MAX_DIVISIONS);	// Compute the granularity for this size
	n					= ( ((n) + ((1 << (M - G))-1)) & (~((1 << (M - G))+(n)*0-1)) );											// Augment n to the next multiple of 2^(M - G) so we are certain the block size is >= n
	const hkUint32 K	= n >> (M - G);																	// Compute K such that n is in [k * 2^(M - G), (k + 1) * 2^(M - G + 1) - 1]
	;														// At this point K <= 2^G

	// Propagate "carry" bit from K and store output
	primaryIdxOut	= M + (K >> G) - LOG_MIN_BLOCK_SIZE;
	secondaryIdxOut	= K & (~(1 << G));
}

//
//	Computes the primary and secondary map indices for inserting a block of size n into the free lists.

template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::computeMapIndicesSearch(hkUint32 blockSize, hkUint32& primaryIdxOut, hkUint32& secondaryIdxOut) const
{
	const hkUint32 M	= 31 - hkMath::countLeadingZeros(blockSize);									// Compute M such that allocSize is in [2^M, 2^(M + 1) - 1]
	hkUint32 n			= blockSize & (~(1 << M));														// Cancel-out the base alloc size, i.e. 2^M
	const hkUint32 G	= hkMath::min2<hkUint32, hkUint32>(M - LOG_MIN_BLOCK_SIZE, LOG_MAX_DIVISIONS);	// Compute the granularity for this size
	const hkUint32 K	= n >> (M - G);																	// Compute K such that n is in [k * 2^(M - G), (k + 1) * 2^(M - G + 1) - 1]
	;														// At this point K < 2^G

	// Store output
	primaryIdxOut	= M - LOG_MIN_BLOCK_SIZE;
	secondaryIdxOut	= K;
}

//
//	Inserts a free block into one of the lists

template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::insert(hkUint32 blockAddr)
{
	// Get block and compute the indices in the lists
	Block* block		= accessFreeBlock(blockAddr);
	const hkUint32 blockSize	= block->getSize();
	hkUint32 primaryIdx, secondaryIdx;
	computeMapIndicesSearch(blockSize, primaryIdx, secondaryIdx);

	// Insert
	{
		// Add block to the head of its list. List heads are always valid (i.e. either at
		// address 0 or another valid block). If the list head is 0, we can always change its prev
		// to point anywhere, as the other block's next will point to 0, i.e. invalid entry.
		hkUint32& headAddr	= m_freeBlocks[primaryIdx][secondaryIdx];
		Block* head	= accessFreeBlock(headAddr);

		block->setNextBlockAddress(headAddr);
		block->setPrevBlockAddress(INVALID_BLOCK_ADDR);
		head->setPrevBlockAddress(blockAddr);
		headAddr = blockAddr;

		// Mark the bitmaps appropriately
		m_primaryBitmap					|= (1 << primaryIdx);
		m_secondaryBitmaps[primaryIdx]	|= (1 << secondaryIdx);
	}
}

//
//	Removes a free block from the given free list.

template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::remove(hkUint32 blockAddr, hkUint32 primaryIdx, hkUint32 secondaryIdx)
{
	// Get block and the pointers to the prev and next free blocks
	Block* block			= accessFreeBlock(blockAddr);
	const hkUint32 nextBlockAddr	= block->getNextBlockAddress();
	const hkUint32 prevBlockAddr	= block->getPrevBlockAddress();

	// Remove block from the list
	Block* next = accessFreeBlock(nextBlockAddr);
	Block* prev = accessFreeBlock(prevBlockAddr);
	next->setPrevBlockAddress(prevBlockAddr);
	prev->setNextBlockAddress(nextBlockAddr);

	// If this block is the head of the free list, set new head.
	if ( m_freeBlocks[primaryIdx][secondaryIdx] == blockAddr )
	{
		m_freeBlocks[primaryIdx][secondaryIdx] = nextBlockAddr;

		// If the new head is null, clear the bitmap.
		if ( nextBlockAddr == INVALID_BLOCK_ADDR )
		{
			m_secondaryBitmaps[primaryIdx] &= ~(1 << secondaryIdx);

			// If the second bitmap is now empty, clear the fl bitmap.
			if ( !m_secondaryBitmaps[primaryIdx] )
			{
				m_primaryBitmap &= ~(1 << primaryIdx);
			}
		}
	}
}

//
//	Searches for a suitable free block

template <int LogMaxN>
__forceinline hkUint32 hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::searchForSuitableBlock(hkUint32& primaryIdx, hkUint32& secondaryIdx) const
{
	// Search for a block with size >= requested size among all secondary lists.
	hkUint32 secondaryMap = m_secondaryBitmaps[primaryIdx] & (-1 << secondaryIdx);
	if ( !secondaryMap )
	{
		// No block exists. Search in the next largest first-level list.
		const hkUint32 primaryMap = m_primaryBitmap & (-1 << (primaryIdx + 1));
		if ( !primaryMap )
		{
			// No free blocks available, memory has been exhausted!
			return INVALID_BLOCK_ADDR;
		}

		primaryIdx		= hkMath::countTrailingZeros(primaryMap);
		secondaryMap	= m_secondaryBitmaps[primaryIdx];
	}

	// Sanity check - second level bitmap should be non-null
	;
	secondaryIdx = hkMath::countTrailingZeros(secondaryMap);

	// Return the first block in the free list.
	;
	return m_freeBlocks[primaryIdx][secondaryIdx];
}

//
//	Retrieves the free block at the given Id.

template <int LogMaxN>
__forceinline const typename hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block*
	hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::getFreeBlock(hkUint32 polyId) const
{
	return reinterpret_cast<const Block*>(&m_storage[polyId]);
}

template <int LogMaxN>
__forceinline typename hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block*
	hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::accessFreeBlock(hkUint32 polyId)
{
	return reinterpret_cast<Block*>(&m_storage[polyId]);
}

//
//	Returns true if the previous physical block relative to the given address is free

template <int LogMaxN>
__forceinline int hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::isPrevPhysicalBlockFree(hkUint32 blockAddr) const
{
	// Check the last entry of the previous block
	const hkUint32 prevBlockEnd = m_storage[blockAddr - 1];
	;
	return (int)(prevBlockEnd & FREE_BLOCK_FLAG);
}

//
//	Returns the size of the previous block. This function will succeed only if the block is free and assert otherwise!

template <int LogMaxN>
__forceinline hkUint32 hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::getPrevFreePhysicalBlockSize(hkUint32 blockAddr) const
{
	;
	;
	return m_storage[blockAddr - 2];
}

//
//	Computes the size of the current allocated block

template <int LogMaxN>
__forceinline hkUint32 hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::computeBlockSize(hkUint32 blockAddr) const
{
	hkUint32 nextBlockAddr = blockAddr;
	while ( !(m_storage[nextBlockAddr++] & END_BLOCK_FLAG) ) {}
	return nextBlockAddr - blockAddr;
}

//
//	Computes the payload size of the given allocated block

template <int LogMaxN>
__forceinline hkUint32 hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::computePayloadSize(hkUint32 blockAddr) const
{
	hkUint32 nextBlockAddr = blockAddr;
	while ( !(m_storage[nextBlockAddr++] & END_PAYLOAD_FLAG) ) {}
	return nextBlockAddr - blockAddr;
}

//
//	Expands the available storage by at least the requested size. Returns the id of the free block

template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::expandStorage(hkUint32 allocSize)
{
	// Need to grow the array
	hkUint32 blockAddr = m_storage.getSize() - MIN_BLOCK_SIZE;
	m_storage.setSize(blockAddr);								// Remove last guard block
	m_storage.setSize(blockAddr + allocSize + MIN_BLOCK_SIZE, 0);
	m_storage.setSize(m_storage.getCapacity(), 0);				// Take advantage of all the allocated space
	const hkUint32 lastAddr	= m_storage.getSize() - MIN_BLOCK_SIZE;
	const hkUint32 freeSize	= lastAddr - blockAddr;

	// Set-up the blocks
	Block* freeBlock	= accessFreeBlock(blockAddr);
	Block* lastBlock	= accessFreeBlock(lastAddr);

	// Configure blocks
	freeBlock->setSize(freeSize);			lastBlock->setSize(MIN_BLOCK_SIZE);
	freeBlock->setFree();					lastBlock->setAllocated();
	freeBlock->setNextBlockAddress(0);		lastBlock->setNextBlockAddress(0);
	freeBlock->setPrevBlockAddress(0);		lastBlock->setPrevBlockAddress(0);

	// Try to merge with the previous block
	if ( isPrevPhysicalBlockFree(blockAddr) )
	{
		// Get previous block
		const hkUint32 prevBlockSize	= getPrevFreePhysicalBlockSize(blockAddr);
		const hkUint32 prevBlockAddr	= blockAddr - prevBlockSize;
		Block* prevBlock		= accessFreeBlock(prevBlockAddr);
		;						// Prev block is not free though marked as such!
		;	// Make sure the block size matches ours!

		// Remove previous block from the free lists
		hkUint32 primaryIdx, secondaryIdx;
		computeMapIndicesSearch(prevBlockSize, primaryIdx, secondaryIdx);
		remove(prevBlockAddr, primaryIdx, secondaryIdx);

		// Remove all start & end block markers from the two blocks
		m_storage[blockAddr - 1] = m_storage[blockAddr] = 0;

		// Configure prevBlock to expand over the newly allocated block
		prevBlock->setSize(prevBlockSize + freeSize);
		prevBlock->setFree();
		prevBlock->setNextBlockAddress(0);
		prevBlock->setPrevBlockAddress(0);

		blockAddr = prevBlockAddr;
	}

	// Insert the block into the free list
	insert(blockAddr);
}

//
//	Allocates a polygon having the given number of boundary planes

template <int LogMaxN>
hkUint32 hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::blockAlloc(hkUint32& allocSizeOut)
{
	// Search for a big enough free block
	const hkUint32 allocSize = allocSizeOut;
	hkUint32 primaryIdx = 0, secondaryIdx = 0;
	computeMapIndicesAlloc(allocSize, primaryIdx, secondaryIdx);
	hkUint32 blockAddr = searchForSuitableBlock(primaryIdx, secondaryIdx);

	// Expand storage if necessary
	if ( blockAddr == INVALID_BLOCK_ADDR )
	{
		const hkUint32 M			= (primaryIdx + LOG_MIN_BLOCK_SIZE);
		const hkUint32 G			= hkMath::min2<hkUint32, hkUint32>(primaryIdx, LOG_MAX_DIVISIONS);
		const hkUint32 expandSize	= (1 << M) + secondaryIdx * (1 << (M - G));
		;

		expandStorage(expandSize);
		blockAddr = searchForSuitableBlock(primaryIdx, secondaryIdx);
	}

	// We found a block, mark it as used
	;

	// Get block
	Block* block		= accessFreeBlock(blockAddr);
	const hkUint32 blockSize	= block->getSize();
	;

	// Remove it from the free list
	remove(blockAddr, primaryIdx, secondaryIdx);
	;

	// Trim any trailing free block space at the end of block
	allocSizeOut = blockSize;
	if ( blockSize >= allocSize + MIN_BLOCK_SIZE )
	{
		// Calculate the amount of space left in the remaining block.
		const hkUint32 remainingSize		= blockSize - allocSize;
		const hkUint32 remainingBlockAddr	= blockAddr + allocSize;
		Block* remainingBlock		= accessFreeBlock(remainingBlockAddr);

		// Configure blocks
		block->setSize(allocSize);
		remainingBlock->setSize(remainingSize);
		remainingBlock->setFree();
		remainingBlock->setNextBlockAddress(0);
		remainingBlock->setPrevBlockAddress(0);

		// Insert the remaining block into the free list
		allocSizeOut = allocSize;
		insert(remainingBlockAddr);
	}

	// Mark the block as allocated
	block->setAllocated();
	return blockAddr;
}

//
//	Creates the collection with the given initial size

template <int LogMaxN>
void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::create(int initialFreeSize)
{
	// Alloc storage
	m_storage.setSize(0);
	m_storage.setSize((MIN_BLOCK_SIZE << 1) + initialFreeSize, 0);
	const hkUint32 firstBlockAddr	= 0;
	const hkUint32 midBlockAddr	= firstBlockAddr + MIN_BLOCK_SIZE;
	const hkUint32 lastBlockAddr	= midBlockAddr + initialFreeSize;

	// Initialize it. We will create two allocated blocks, marking the beginning and end of the
	// entire memory buffer.
	Block* firstBlock	= accessFreeBlock(firstBlockAddr);
	Block* midBlock		= accessFreeBlock(midBlockAddr);
	Block* lastBlock	= accessFreeBlock(lastBlockAddr);

	// Configure blocks
	firstBlock->setSize(MIN_BLOCK_SIZE);	midBlock->setSize(initialFreeSize);	lastBlock->setSize(MIN_BLOCK_SIZE);
	firstBlock->setAllocated();				midBlock->setFree();				lastBlock->setAllocated();
	firstBlock->setNextBlockAddress(0);		midBlock->setNextBlockAddress(0);	lastBlock->setNextBlockAddress(0);
	firstBlock->setPrevBlockAddress(0);		midBlock->setPrevBlockAddress(0);	lastBlock->setPrevBlockAddress(0);

	// Insert the midBlock into the free lists
	insert(midBlockAddr);
}

//
//	Deallocates all polygons

template <int LogMaxN>
void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::clear()
{
	// We will create two allocated blocks, marking the beginning and end of the entire memory buffer.
	m_storage.setSize(0);
	m_storage.setSize((MIN_BLOCK_SIZE << 1), 0);
	Block* firstBlock	= accessFreeBlock(0);
	Block* lastBlock	= accessFreeBlock(MIN_BLOCK_SIZE);

	// Configure blocks
	firstBlock->setSize(MIN_BLOCK_SIZE);	lastBlock->setSize(MIN_BLOCK_SIZE);
	firstBlock->setAllocated();				lastBlock->setAllocated();
	firstBlock->setNextBlockAddress(0);		lastBlock->setNextBlockAddress(0);
	firstBlock->setPrevBlockAddress(0);		lastBlock->setPrevBlockAddress(0);

	// No free blocks
	m_primaryBitmap	= 0;
	for (int i = 0; i < NUM_SECONDARY_BMPS; i++)
	{
		m_secondaryBitmaps[i] = 0;
		for (int j = 0; j < MAX_DIVISIONS; j++)
		{
			m_freeBlocks[i][j] = INVALID_BLOCK_ADDR;
		}
	}
}

//
//	Copies the given polygon collection over this

template <int LogMaxN>
void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::copy(const Collection& other)
{
	// Copy storage
	m_storage.setSize(0);
	m_storage.append(other.m_storage);

// 	hkStringBuf str;
// 	str.printf("Copy poly size: %d", other.m_storage.getSize());
// 	HK_REPORT(str);

	// Copy bitmaps and free lists
	m_primaryBitmap	= other.m_primaryBitmap;
	for (int i = 0; i < NUM_SECONDARY_BMPS; i++)
	{
		m_secondaryBitmaps[i] = other.m_secondaryBitmaps[i];
		for (int j = 0; j < MAX_DIVISIONS; j++)
		{
			m_freeBlocks[i][j] = other.m_freeBlocks[i][j];
		}
	}
}

//
//	Frees the given polygon

template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::blockFree(hkUint32 blockAddr)
{
	// Get the polygon and compute the payload size
	;
	blockFree(blockAddr, computePayloadSize(blockAddr));
}

template <int LogMaxN>
void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::blockFree(hkUint32 blockAddr, hkUint32 payloadLen)
{
	// Clear the end plane marker
	;
	;
	m_storage[blockAddr + payloadLen - 1] &= ~END_PAYLOAD_FLAG;

	// Get block and compute its size
	Block* block	= accessFreeBlock(blockAddr);
	hkUint32 blockSize	= computeBlockSize(blockAddr);
	;

	// Init block
	block->setSize(blockSize);
	block->setFree();
	block->setNextBlockAddress(0);
	block->setPrevBlockAddress(0);

	// Try to merge with the previous block
	if ( isPrevPhysicalBlockFree(blockAddr) )
	{
		// Get previous block
		const hkUint32 prevBlockSize	= getPrevFreePhysicalBlockSize(blockAddr);
		const hkUint32 prevBlockAddr	= blockAddr - prevBlockSize;
		Block* prevBlock		= accessFreeBlock(prevBlockAddr);
		;						// Prev block is not free though marked as such!
		;	// Make sure the block size matches ours!

		// Remove previous block from the free lists
		hkUint32 primaryIdx, secondaryIdx;
		computeMapIndicesSearch(prevBlockSize, primaryIdx, secondaryIdx);
		remove(prevBlockAddr, primaryIdx, secondaryIdx);

		// Remove all start & end block markers from the two blocks
		m_storage[blockAddr - 1] = m_storage[blockAddr] = 0;

		// Configure prevBlock to expand over the newly allocated block
		prevBlock->setSize(prevBlockSize + blockSize);
		prevBlock->setFree();
		prevBlock->setNextBlockAddress(0);
		prevBlock->setPrevBlockAddress(0);

		blockSize  += prevBlockSize;
		blockAddr	= prevBlockAddr;
		block		= accessFreeBlock(blockAddr);
	}

	//	Try to merge with the next block
	const hkUint32 nextBlockAddr	= blockAddr + blockSize;
	Block* nextBlock		= accessFreeBlock(nextBlockAddr);
	if ( nextBlock->isFree() )
	{
		// Get next block size
		const hkUint32 nextBlockSize = nextBlock->getSize();

		// Remove previous block from the free lists
		hkUint32 primaryIdx, secondaryIdx;
		computeMapIndicesSearch(nextBlockSize, primaryIdx, secondaryIdx);
		remove(nextBlockAddr, primaryIdx, secondaryIdx);

		// Remove all start & end block markers from the two blocks
		m_storage[nextBlockAddr - 1] = m_storage[nextBlockAddr] = 0;

		// Configure prevBlock to expand over the newly allocated block
		block->setSize(blockSize + nextBlockSize);
		block->setFree();
		block->setNextBlockAddress(0);
		block->setPrevBlockAddress(0);
	}

	// Insert into the free list
	insert(blockAddr);
}

//
//	Returns the next allocated block address

template <int LogMaxN>
__forceinline hkUint32 hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::getNextAllocatedAddress(hkUint32 blockAddr) const
{
	const hkUint32 maxAddr	= m_storage.getSize() - MIN_BLOCK_SIZE;

	// Go from block to block and stop when we find something that's marked as allocated
	do
	{
		const Block* block = getFreeBlock(blockAddr);
		if ( block->isAllocated() )
		{
			while ( !(m_storage[blockAddr++] & END_BLOCK_FLAG) ) {}
		}
		else
		{
			// This is a free block, we can get the size
			const hkUint32 blockSize = block->getSize();
			blockAddr += blockSize;
		}
	} while ( (blockAddr < maxAddr) && getFreeBlock(blockAddr)->isFree() );

	return (blockAddr < maxAddr) ? blockAddr : (int)INVALID_BLOCK_ADDR;
}

//
//	Returns the previous allocated block address

template <int LogMaxN>
__forceinline hkUint32 hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::getPrevAllocatedAddress(int blockAddr) const
{
	// Go from block to block and stop when we find something that's marked as allocated
	do
	{
		if ( isPrevPhysicalBlockFree((hkUint32)blockAddr) )
		{
			// The previous block is free, we can get its size
			const hkUint32 prevBlockSize = getPrevFreePhysicalBlockSize(blockAddr);
			blockAddr -= prevBlockSize;
		}
		else
		{
			;
			;
			blockAddr -= 2;	// This is the end block marker of the prev block
			while ( !((blockAddr < INVALID_BLOCK_ADDR) || (m_storage[blockAddr] & END_BLOCK_FLAG)) )
			{
				blockAddr--;
			}
			;
			blockAddr++;
		}
	} while ( (blockAddr > INVALID_BLOCK_ADDR) && getFreeBlock(blockAddr)->isFree() );

	return blockAddr;
}

/*
 * Havok SDK - NO SOURCE PC DOWNLOAD, BUILD(#20140907)
 * 
 * Confidential Information of Havok.  (C) Copyright 1999-2014
 * Telekinesys Research Limited t/a Havok. All Rights Reserved. The Havok
 * Logo, and the Havok buzzsaw logo are trademarks of Havok.  Title, ownership
 * rights, and intellectual property rights in the Havok software remain in
 * Havok and/or its suppliers.
 * 
 * Use of this software for evaluation purposes is subject to and indicates
 * acceptance of the End User licence Agreement for this product. A copy of
 * the license is included with this software and is also available at www.havok.com/tryhavok.
 * 
 */


/*
 * Havok SDK - NO SOURCE PC DOWNLOAD, BUILD(#20140907)
 * 
 * Confidential Information of Havok.  (C) Copyright 1999-2014
 * Telekinesys Research Limited t/a Havok. All Rights Reserved. The Havok
 * Logo, and the Havok buzzsaw logo are trademarks of Havok.  Title, ownership
 * rights, and intellectual property rights in the Havok software remain in
 * Havok and/or its suppliers.
 * 
 * Use of this software for evaluation purposes is subject to and indicates
 * acceptance of the End User licence Agreement for this product. A copy of
 * the license is included with this software and is also available at www.havok.com/tryhavok.
 * 
 */
template void hkcdPlanarGeometryPrimitives::Collection<28>::expandStorage(hkUint32);
}   // namespace f4m_141f1d210

// @f4 0x141f1d670
// hkcdPlanarGeometryPolygonCollection::freePolygon   hkcdplanargeometrypolygoncollection.inl:146
namespace f4m_141f1d680 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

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
    void freeCell_141f1d680(CellId cell);
};

// src: PC_PDB_2019 0x141f1d680
void hkcdConvexCellsCollection::freeCell_141f1d680(CellId cell)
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
}   // namespace f4m_141f1d680

// @f4 0x141f1db10
// hkcdPlanarGeometryPlanesCollection::getPlane   hkcdplanargeometryplanescollection.inl:13
namespace f4m_141f1db20 {
// src: Havok 2014.1 SDK (hk2014_1_0_r1), Source/Geometry/Collide/DataStructures/Planar/Memory/hkcdPlanarGeometryPlanesCollection.inl:13
// getPlane. Types from the shared hkPlanarPrelude.h; the collection class is not in any shared header, so only what getPlane
// touches is declared here, at the offsets the game uses: the planes array at +0x20 (the game's `add rax, [rcx + 0x20]`).
// Written as a free function taking the object pointer: the same call a const member makes (this in rcx, the plane id in edx,
// the output reference in r8), and it keeps the target out of line, which the game's copy is.

typedef hkcdPlanarGeometryPrimitives::Plane Plane;

class hkcdPlanarGeometryPlanesCollection
{
public:
    typedef hkHandle<hkUint32, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;

    char m_pad[0x20];          // hkReferencedObject (0x10) and m_offsetAndScale (0x10), untouched by getPlane
    hkArray<Plane> m_planes;   // +0x20
};

void hkcdPlanarGeometryPlanesCollection_getPlane(const hkcdPlanarGeometryPlanesCollection* self, hkcdPlanarGeometryPlanesCollection::PlaneId planeId,
                   Plane& planeOut)
{
    const int idx = planeId.value() & (~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG);
    const Plane& p = self->m_planes[idx];

    if (planeId.value() & hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG)
    {
        planeOut.setOpposite(p);
    }
    else
    {
        planeOut = p;
    }
}
}   // namespace f4m_141f1db20

// @f4 0x141f1dfb0
// hkSimdInt<128>::increment   hkssesimdint128.inl:71
namespace f4m_141f1dfc0 {
extern const __m128i DAT_142c49190;

void hkSimdInt_increment(__m128i* value)
{
    __m128i sign = DAT_142c49190;
    __m128i v = *value;

    __m128i carry = _mm_srli_si128(sign, 12);
    carry = _mm_srli_epi32(carry, 31);
    carry = _mm_add_epi64(carry, v);

    __m128i xored = _mm_xor_si128(v, sign);
    __m128i carryXor = _mm_xor_si128(carry, sign);

    __m128i gt1 = _mm_cmpgt_epi32(xored, carryXor);
    __m128i gt2 = _mm_cmpgt_epi32(carryXor, xored);

    __m128i shuffled2 = _mm_shuffle_epi32(gt2, 0xf5);
    __m128i shuffled1 = _mm_shuffle_epi32(gt1, 0xb1);
    __m128i combined = _mm_or_si128(shuffled1, gt1);
    __m128i masked = _mm_andnot_si128(shuffled2, combined);

    __m128i shifted = _mm_srli_epi64(masked, 0x3f);
    shifted = _mm_slli_si128(shifted, 8);
    __m128i result = _mm_add_epi64(shifted, carry);

    *value = result;
}
}   // namespace f4m_141f1dfc0

// @f4 0x141f1e010
// hkcdPlanarGeometryPrimitives::Collection<28>::insert   hkcdplanargeometryprimitivescollection.inl:135
namespace f4m_141f1e020 {
// hkcdPlanarGeometryPrimitives::Collection<28>::insert(hkUint32 blockAddr)
// src: PC_PDB_2019 0x141f1e020 (function name)
// src: Havok 2013.2.0 SDK, Geometry/Collide/DataStructures/Planar/Memory/hkcdPlanarGeometryPrimitivesCollection.h and .inl (Collection and its Block: declarations and bodies)
// src: Havok 2014.1.0 SDK, Geometry/Collide/DataStructures/Planar/Memory/hkcdPlanarGeometryPrimitivesCollection.h and .inl (every line used here reads the same)

namespace hkcdPlanarGeometryPrimitives
{
    template <int LogMaxN>
    class Collection : public hkReferencedObject
    {
        public:

            /// Constants. We store free blocks in lists as follows:
            ///        32 - LOG_MIN_BLOCK_SIZE master lists, each storing free blocks with sizes between [2^M, 2^(M + 1) - 1]
            ///        Each master list is divided into a set of sub-lists, the number of divisions being maximum 32.
            enum
            {
                LOG_MIN_BLOCK_SIZE    = 2,                                        ///< L = log_2(MIN_BLOCK_SIZE)
                LOG_MAX_BLOCK_SIZE    = LogMaxN,                                    ///< Cannot allocate more than this, as we would overwrite our block flags
                MIN_BLOCK_SIZE        = (1 << LOG_MIN_BLOCK_SIZE),                ///< Minimum block size is 4 ints.
                MAX_BLOCK_SIZE        = (1 << LOG_MAX_BLOCK_SIZE),                ///< Maximum block size in ints.
                LOG_MAX_DIVISIONS    = 5,                                        ///< log_2(MAX_DIVISIONS)
                MAX_DIVISIONS        = (1 << LOG_MAX_DIVISIONS),                    ///< We divide blocks into at most 32 subdivisions
                NUM_SECONDARY_BMPS    = LOG_MAX_BLOCK_SIZE - LOG_MIN_BLOCK_SIZE,    ///< The number of secondary bitmaps

                /// The first block is reserved for internal use, so we use address 0 to mark invalid addresses.
                INVALID_BLOCK_ADDR    = 0,

                /// Special block markers
                END_PAYLOAD_BIT        = LogMaxN            + 1,    ///< Marks the end of the used data in an allocated block.
                END_BLOCK_BIT        = END_PAYLOAD_BIT    + 1,    ///< Marks the end of the allocated block.
                FREE_BLOCK_BIT        = END_BLOCK_BIT        + 1,    ///< Marks a free block
                END_PAYLOAD_FLAG    = 1 << END_PAYLOAD_BIT,
                END_BLOCK_FLAG        = 1 << END_BLOCK_BIT,
                FREE_BLOCK_FLAG        = 1 << FREE_BLOCK_BIT,

                BLOCK_FLAGS_MASK    = (hkUint32)(-1 << END_PAYLOAD_BIT),
                PAYLOAD_MASK        = ~BLOCK_FLAGS_MASK,
            };

        protected:

            // A free memory block
            struct Block
            {
                /// Marks the block as allocated
                __forceinline void setAllocated();
                __forceinline int isAllocated() const;

                /// Marks the block as free
                __forceinline void setFree();
                __forceinline int isFree() const;

                /// Gets / Sets the size of the block
                __forceinline void setSize(int size);
                __forceinline hkUint32 getSize() const;

                // Gets / Sets the previous block address
                __forceinline hkUint32 getPrevBlockAddress() const;
                __forceinline void setPrevBlockAddress(hkUint32 prevAddr);

                // Gets / Sets the next block address
                __forceinline hkUint32 getNextBlockAddress() const;
                __forceinline void setNextBlockAddress(hkUint32 nextAddr);

                hkUint32 m_prevBlockAddr;        ///< Address of the previous free block in the list
                hkUint32 m_nextBlockAddr;        ///< Address of the next free block in the list
                hkUint32 m_size;                ///< Block size (in ints)
                hkUint32 m_endTerminator;        ///< Block end terminator
            };

        public:

            /// Allocates a block having the given size (in ints).
            hkUint32 blockAlloc(hkUint32& blockSize);

            /// Frees the given polygon
            __forceinline void blockFree(hkUint32 blockAddr);
            void blockFree(hkUint32 blockAddr, hkUint32 payloadLen);

            /// Creates the collection with the given initial size
            void create(int initialFreeSize);

            /// Deallocates all polygons
            void clear();

            /// Copies the given polygon collection over this
            void copy(const Collection& other);

            // Expands the available storage by at least the requested size.
            __forceinline void expandStorage(hkUint32 allocSize);

        protected:

            // Retrieves the free block at the given Id.
            __forceinline const Block* getFreeBlock(hkUint32 polyId) const;
            __forceinline Block* accessFreeBlock(hkUint32 polyId);

            /// Computes the primary and secondary map indices for allocating a block of size n.
            /// The size is augmented to a higher value such that the indices always point to blocks with size >= n.
            __forceinline void computeMapIndicesAlloc(hkUint32 allocSize, hkUint32& primaryIdxOut, hkUint32& secondaryIdxOut) const;

            /// Searches for a suitable free block
            __forceinline hkUint32 searchForSuitableBlock(hkUint32& primaryIdxOut, hkUint32& secondaryIdxOut) const;

            /// Computes the primary and secondary map indices for inserting a block of size n into the free lists.
            __forceinline void computeMapIndicesSearch(hkUint32 blockSize, hkUint32& primaryIdxOut, hkUint32& secondaryIdxOut) const;

            /// Inserts a free block into one of the lists
            void insert(hkUint32 blockAddr);

            // Removes a free block from the given free list.
            __forceinline void remove(hkUint32 blockAddr, hkUint32 primaryIdx, hkUint32 secondaryIdx);

            // Returns true if the previous physical block relative to the given address is free
            __forceinline int isPrevPhysicalBlockFree(hkUint32 blockAddr) const;

            // Returns the size of the previous block. This function will succeed only if the block is free and assert otherwise!
            __forceinline hkUint32 getPrevFreePhysicalBlockSize(hkUint32 blockAddr) const;

            // Computes the size of the given allocated block
            __forceinline hkUint32 computeBlockSize(hkUint32 blockAddr) const;

            /// Computes the payload size of the given allocated block
            __forceinline hkUint32 computePayloadSize(hkUint32 blockAddr) const;

            /// Returns the next allocated block address
            __forceinline hkUint32 getNextAllocatedAddress(hkUint32 blockAddr) const;

            /// Returns the previous allocated block address
            __forceinline hkUint32 getPrevAllocatedAddress(int blockAddr) const;

        protected:

            hkArray<int> m_storage;    ///< The memory buffer

            /// Primary free blocks bit-field. If the I-th bit is set, we have available
            /// free blocks with sizes in [2^(I + L), 2^(I + L + 1) - 1]
            hkUint32 m_primaryBitmap;

            /// Secondary free blocks bit-fields. If the I-th bit of the M-th bitmap is set, we have available
            /// free blocks with sizes[2^(M + L) + I * 2^(M + L - G), 2^(M + L) + (I + 1) * 2^(M + L - G) - 1],
            /// where G = min(M, LOG_MAX_DIVISIONS)
            hkUint32 m_secondaryBitmaps[NUM_SECONDARY_BMPS];

            /// Heads of the free block lists
            hkUint32 m_freeBlocks[NUM_SECONDARY_BMPS][MAX_DIVISIONS];
    };
}

template <int LogMaxN>
__forceinline typename hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block*
    hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::accessFreeBlock(hkUint32 polyId)
{
    return reinterpret_cast<Block*>(&m_storage[polyId]);
}


template <int LogMaxN>
__forceinline hkUint32 hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::getSize() const
{
    return m_size;
}


template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::setNextBlockAddress(hkUint32 nextAddr)
{
    m_nextBlockAddr = nextAddr;
}


template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::setPrevBlockAddress(hkUint32 prevAddr)
{
    m_prevBlockAddr = (prevAddr & PAYLOAD_MASK) | (m_prevBlockAddr & BLOCK_FLAGS_MASK);
}


template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::computeMapIndicesSearch(hkUint32 blockSize, hkUint32& primaryIdxOut, hkUint32& secondaryIdxOut) const
{
    const hkUint32 M    = 31 - hkMath::countLeadingZeros(blockSize);                                    // Compute M such that allocSize is in [2^M, 2^(M + 1) - 1]
    hkUint32 n            = blockSize & (~(1 << M));                                                        // Cancel-out the base alloc size, i.e. 2^M
    const hkUint32 G    = hkMath::min2<hkUint32, hkUint32>(M - LOG_MIN_BLOCK_SIZE, LOG_MAX_DIVISIONS);    // Compute the granularity for this size
    const hkUint32 K    = n >> (M - G);                                                                    // Compute K such that n is in [k * 2^(M - G), (k + 1) * 2^(M - G + 1) - 1]

    // Store output
    primaryIdxOut    = M - LOG_MIN_BLOCK_SIZE;
    secondaryIdxOut    = K;
}


template <>
void hkcdPlanarGeometryPrimitives::Collection<28>::insert(hkUint32 blockAddr)
{
    // Get block and compute the indices in the lists
    Block* block        = accessFreeBlock(blockAddr);
    const hkUint32 blockSize    = block->getSize();
    hkUint32 primaryIdx, secondaryIdx;
    computeMapIndicesSearch(blockSize, primaryIdx, secondaryIdx);

    // Insert
    {
        // Add block to the head of its list. List heads are always valid (i.e. either at
        // address 0 or another valid block). If the list head is 0, we can always change its prev
        // to point anywhere, as the other block's next will point to 0, i.e. invalid entry.
        hkUint32& headAddr    = m_freeBlocks[primaryIdx][secondaryIdx];
        Block* head    = accessFreeBlock(headAddr);

        block->setNextBlockAddress(headAddr);
        block->setPrevBlockAddress(INVALID_BLOCK_ADDR);
        head->setPrevBlockAddress(blockAddr);
        headAddr = blockAddr;

        // Mark the bitmaps appropriately
        m_primaryBitmap                    |= (1 << primaryIdx);
        m_secondaryBitmaps[primaryIdx]    |= (1 << secondaryIdx);
    }
}
}   // namespace f4m_141f1e020

// @f4 0x141f1e370
// hkcdPlanarGeometryPredicates::mulSigns   hkcdplanargeometrypredicates.inl:196
namespace f4m_141f1e380 {
#define g_vectorfConstants g_vectorfConstants_f
// src: reasoned name (SDK member under its real name; protected: static int __cdecl hkcdPlanarGeometryPredicates::mulSigns(hkVector4dComparison const &,hkVector4dComparison const &,hkVector4dComparison co)
typedef int (*PF_)(hkVector4dComparison const &,hkVector4dComparison const &,hkVector4dComparison const &,hkVector4dComparison const &);
PF_ volatile keep_fn = &hkcdPlanarGeometryPredicates::mulSigns;
}   // namespace f4m_141f1e380

// @f4 0x141f1e450
// hkArray<hkcdPlanarGeometryPrimitives::Plane,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141f1e460 {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

namespace hkcdPlanarGeometryPrimitives
{
    __declspec(align(16)) struct Plane
    {
        unsigned char m_data[64];
    };
}

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    void pushBack(const Element& e);
};

// src: PC_PDB_2019 0x141f1e460
template <>
void hkArray<hkcdPlanarGeometryPrimitives::Plane, hkContainerHeapAllocator>::pushBack(const hkcdPlanarGeometryPrimitives::Plane& e)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
    {
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkcdPlanarGeometryPrimitives::Plane));
    }
    new (m_data + m_size) hkcdPlanarGeometryPrimitives::Plane(e);
    ++m_size;
}
}   // namespace f4m_141f1e460

// @f4 0x141f1e4c0
// hkcdPlanarGeometryPrimitives::Collection<28>::remove   hkcdplanargeometryprimitivescollection.inl:166
namespace f4m_141f1e4d0 {
// hkcdPlanarGeometryPrimitives::Collection<28>::remove(hkUint32 blockAddr, hkUint32 primaryIdx, hkUint32 secondaryIdx)
// src: PC_PDB_2019 0x141f1e4d0 (function name)
// src: Havok 2013.2.0 SDK, Geometry/Collide/DataStructures/Planar/Memory/hkcdPlanarGeometryPrimitivesCollection.h and .inl (Collection and its Block: declarations and bodies)
// src: Havok 2014.1.0 SDK, Geometry/Collide/DataStructures/Planar/Memory/hkcdPlanarGeometryPrimitivesCollection.h and .inl (every line used here reads the same)

namespace hkcdPlanarGeometryPrimitives
{
    template <int LogMaxN>
    class Collection : public hkReferencedObject
    {
        public:

            /// Constants. We store free blocks in lists as follows:
            ///        32 - LOG_MIN_BLOCK_SIZE master lists, each storing free blocks with sizes between [2^M, 2^(M + 1) - 1]
            ///        Each master list is divided into a set of sub-lists, the number of divisions being maximum 32.
            enum
            {
                LOG_MIN_BLOCK_SIZE    = 2,                                        ///< L = log_2(MIN_BLOCK_SIZE)
                LOG_MAX_BLOCK_SIZE    = LogMaxN,                                    ///< Cannot allocate more than this, as we would overwrite our block flags
                MIN_BLOCK_SIZE        = (1 << LOG_MIN_BLOCK_SIZE),                ///< Minimum block size is 4 ints.
                MAX_BLOCK_SIZE        = (1 << LOG_MAX_BLOCK_SIZE),                ///< Maximum block size in ints.
                LOG_MAX_DIVISIONS    = 5,                                        ///< log_2(MAX_DIVISIONS)
                MAX_DIVISIONS        = (1 << LOG_MAX_DIVISIONS),                    ///< We divide blocks into at most 32 subdivisions
                NUM_SECONDARY_BMPS    = LOG_MAX_BLOCK_SIZE - LOG_MIN_BLOCK_SIZE,    ///< The number of secondary bitmaps

                /// The first block is reserved for internal use, so we use address 0 to mark invalid addresses.
                INVALID_BLOCK_ADDR    = 0,

                /// Special block markers
                END_PAYLOAD_BIT        = LogMaxN            + 1,    ///< Marks the end of the used data in an allocated block.
                END_BLOCK_BIT        = END_PAYLOAD_BIT    + 1,    ///< Marks the end of the allocated block.
                FREE_BLOCK_BIT        = END_BLOCK_BIT        + 1,    ///< Marks a free block
                END_PAYLOAD_FLAG    = 1 << END_PAYLOAD_BIT,
                END_BLOCK_FLAG        = 1 << END_BLOCK_BIT,
                FREE_BLOCK_FLAG        = 1 << FREE_BLOCK_BIT,

                BLOCK_FLAGS_MASK    = (hkUint32)(-1 << END_PAYLOAD_BIT),
                PAYLOAD_MASK        = ~BLOCK_FLAGS_MASK,
            };

        protected:

            // A free memory block
            struct Block
            {
                /// Marks the block as allocated
                __forceinline void setAllocated();
                __forceinline int isAllocated() const;

                /// Marks the block as free
                __forceinline void setFree();
                __forceinline int isFree() const;

                /// Gets / Sets the size of the block
                __forceinline void setSize(int size);
                __forceinline hkUint32 getSize() const;

                // Gets / Sets the previous block address
                __forceinline hkUint32 getPrevBlockAddress() const;
                __forceinline void setPrevBlockAddress(hkUint32 prevAddr);

                // Gets / Sets the next block address
                __forceinline hkUint32 getNextBlockAddress() const;
                __forceinline void setNextBlockAddress(hkUint32 nextAddr);

                hkUint32 m_prevBlockAddr;        ///< Address of the previous free block in the list
                hkUint32 m_nextBlockAddr;        ///< Address of the next free block in the list
                hkUint32 m_size;                ///< Block size (in ints)
                hkUint32 m_endTerminator;        ///< Block end terminator
            };

        public:

            /// Allocates a block having the given size (in ints).
            hkUint32 blockAlloc(hkUint32& blockSize);

            /// Frees the given polygon
            __forceinline void blockFree(hkUint32 blockAddr);
            void blockFree(hkUint32 blockAddr, hkUint32 payloadLen);

            /// Creates the collection with the given initial size
            void create(int initialFreeSize);

            /// Deallocates all polygons
            void clear();

            /// Copies the given polygon collection over this
            void copy(const Collection& other);

            // Expands the available storage by at least the requested size.
            __forceinline void expandStorage(hkUint32 allocSize);

        protected:

            // Retrieves the free block at the given Id.
            __forceinline const Block* getFreeBlock(hkUint32 polyId) const;
            __forceinline Block* accessFreeBlock(hkUint32 polyId);

            /// Computes the primary and secondary map indices for allocating a block of size n.
            /// The size is augmented to a higher value such that the indices always point to blocks with size >= n.
            __forceinline void computeMapIndicesAlloc(hkUint32 allocSize, hkUint32& primaryIdxOut, hkUint32& secondaryIdxOut) const;

            /// Searches for a suitable free block
            __forceinline hkUint32 searchForSuitableBlock(hkUint32& primaryIdxOut, hkUint32& secondaryIdxOut) const;

            /// Computes the primary and secondary map indices for inserting a block of size n into the free lists.
            __forceinline void computeMapIndicesSearch(hkUint32 blockSize, hkUint32& primaryIdxOut, hkUint32& secondaryIdxOut) const;

            /// Inserts a free block into one of the lists
            __forceinline void insert(hkUint32 blockAddr);

            // Removes a free block from the given free list.
            void remove(hkUint32 blockAddr, hkUint32 primaryIdx, hkUint32 secondaryIdx);

            // Returns true if the previous physical block relative to the given address is free
            __forceinline int isPrevPhysicalBlockFree(hkUint32 blockAddr) const;

            // Returns the size of the previous block. This function will succeed only if the block is free and assert otherwise!
            __forceinline hkUint32 getPrevFreePhysicalBlockSize(hkUint32 blockAddr) const;

            // Computes the size of the given allocated block
            __forceinline hkUint32 computeBlockSize(hkUint32 blockAddr) const;

            /// Computes the payload size of the given allocated block
            __forceinline hkUint32 computePayloadSize(hkUint32 blockAddr) const;

            /// Returns the next allocated block address
            __forceinline hkUint32 getNextAllocatedAddress(hkUint32 blockAddr) const;

            /// Returns the previous allocated block address
            __forceinline hkUint32 getPrevAllocatedAddress(int blockAddr) const;

        protected:

            hkArray<int> m_storage;    ///< The memory buffer

            /// Primary free blocks bit-field. If the I-th bit is set, we have available
            /// free blocks with sizes in [2^(I + L), 2^(I + L + 1) - 1]
            hkUint32 m_primaryBitmap;

            /// Secondary free blocks bit-fields. If the I-th bit of the M-th bitmap is set, we have available
            /// free blocks with sizes[2^(M + L) + I * 2^(M + L - G), 2^(M + L) + (I + 1) * 2^(M + L - G) - 1],
            /// where G = min(M, LOG_MAX_DIVISIONS)
            hkUint32 m_secondaryBitmaps[NUM_SECONDARY_BMPS];

            /// Heads of the free block lists
            hkUint32 m_freeBlocks[NUM_SECONDARY_BMPS][MAX_DIVISIONS];
    };
}

template <int LogMaxN>
__forceinline hkUint32 hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::getNextBlockAddress() const
{
    return m_nextBlockAddr;
}

template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::setNextBlockAddress(hkUint32 nextAddr)
{
    m_nextBlockAddr = nextAddr;
}


template <int LogMaxN>
__forceinline hkUint32 hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::getPrevBlockAddress() const
{
    return m_prevBlockAddr & PAYLOAD_MASK;
}

template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::setPrevBlockAddress(hkUint32 prevAddr)
{
    m_prevBlockAddr = (prevAddr & PAYLOAD_MASK) | (m_prevBlockAddr & BLOCK_FLAGS_MASK);
}


template <int LogMaxN>
__forceinline typename hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block*
    hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::accessFreeBlock(hkUint32 polyId)
{
    return reinterpret_cast<Block*>(&m_storage[polyId]);
}


template <>
void hkcdPlanarGeometryPrimitives::Collection<28>::remove(hkUint32 blockAddr, hkUint32 primaryIdx, hkUint32 secondaryIdx)
{
    // Get block and the pointers to the prev and next free blocks
    Block* block            = accessFreeBlock(blockAddr);
    const hkUint32 nextBlockAddr    = block->getNextBlockAddress();
    const hkUint32 prevBlockAddr    = block->getPrevBlockAddress();

    // Remove block from the list
    Block* next = accessFreeBlock(nextBlockAddr);
    Block* prev = accessFreeBlock(prevBlockAddr);
    next->setPrevBlockAddress(prevBlockAddr);
    prev->setNextBlockAddress(nextBlockAddr);

    // If this block is the head of the free list, set new head.
    if ( m_freeBlocks[primaryIdx][secondaryIdx] == blockAddr )
    {
        m_freeBlocks[primaryIdx][secondaryIdx] = nextBlockAddr;

        // If the new head is null, clear the bitmap.
        if ( nextBlockAddr == INVALID_BLOCK_ADDR )
        {
            m_secondaryBitmaps[primaryIdx] &= ~(1 << secondaryIdx);

            // If the second bitmap is now empty, clear the fl bitmap.
            if ( !m_secondaryBitmaps[primaryIdx] )
            {
                m_primaryBitmap &= ~(1 << primaryIdx);
            }
        }
    }
}
}   // namespace f4m_141f1e4d0

// @f4 0x141f1e560
// hkArray<hkVector4d,hkContainerHeapAllocator>::reserve   hkarray.h:346
namespace f4m_141f1e570 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141f1e570 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem_141f1e570 {
    uint8_t unk00[32];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x141f1e570
template <>
hkResult hkArray<Elem_141f1e570, Alloc_141f1e570>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_141f1e570::get(), this, newCap, static_cast<int>(sizeof(Elem_141f1e570)));
    }
    return hkResult(0);
}
}   // namespace f4m_141f1e570

// @f4 0x141f1e5c0
// hkcdPlanarGeometryPredicates::sameOrientation   hkcdplanargeometrypredicates.inl:61
namespace f4m_141f1e5d0 {
// src: PC_PDB_2019 0x141f1e5d0
extern "C" {
    extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_3[16 * 4];
    extern __declspec(align(16)) const long long hkVector4dComparison_maskToComparison_2[4 * 2];
}
#define g_vectorfConstants g_vectorfConstants_f
#define g_vectordConstants g_vectordConstants_f

int (__cdecl *force_sameOrientation)(hkcdPlanarGeometryPredicates::PlaneParam, hkcdPlanarGeometryPredicates::PlaneParam) = &hkcdPlanarGeometryPredicates::sameOrientation;
}   // namespace f4m_141f1e5d0

// @f4 0x141f1ea70
// hkcdMathErrorBoundsCalculator::Vector::set   hkcdmatherrorboundscalculator.inl:146
namespace f4m_141f1ea80 {
#define g_vectorfConstants g_vectorfConstants_f
// src: reasoned name (SDK member under its real name; public: void __cdecl hkcdMathErrorBoundsCalculator::Vector::set(hkVector4d const &))
typedef void (hkcdMathErrorBoundsCalculator::Vector::*PF_)(hkVector4d const &);
PF_ volatile keep_fn = &hkcdMathErrorBoundsCalculator::Vector::set;
}   // namespace f4m_141f1ea80

// @f4 0x141f1ebb0
// hkSimdInt<256>::setAbs   hksimdint.inl:109
namespace f4m_141f1ebc0 {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison
void (hkSimdInt<256>::*force_emit)(const hkSimdInt<256>&) = &hkSimdInt<256>::setAbs;
}   // namespace f4m_141f1ebc0

// @f4 0x141f1ec40
// hkSimdInt<128>::setAbs   hksimdint128.inl:38
namespace f4m_141f1ec50 {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison
void (hkSimdInt<128>::*force_emit)(const hkSimdInt<128>&) = &hkSimdInt<128>::setAbs;
}   // namespace f4m_141f1ec50

// @f4 0x141f1ecc0
// hkInt64Vector4::setAbs   hkint64vector4.inl:30
namespace f4m_141f1ecd0 {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison
void (hkInt64Vector4::*force_emit)(hkInt64Vector4Parameter) = &hkInt64Vector4::setAbs;
}   // namespace f4m_141f1ecd0

// @f4 0x141f1ef20
// hkcdMathErrorBoundsCalculator::Scalar::setAdd   hkcdmatherrorboundscalculator.inl:70
namespace f4m_141f1ef30 {
struct hkcdMathErrorBoundsCalculator {
    struct Scalar {
        __m128d m_val;
        __m128d m_err;
        void setAdd(Scalar const& vA, Scalar const& vB);
    };
};

// src: PC_PDB_2019 0x141f1ef30
void hkcdMathErrorBoundsCalculator::Scalar::setAdd(hkcdMathErrorBoundsCalculator::Scalar const& vA, hkcdMathErrorBoundsCalculator::Scalar const& vB)
{
    __m128d sum = _mm_add_pd(vA.m_val, vB.m_val);
    this->m_val = sum;

    __declspec(align(32)) double buf[2];
    _mm_store_sd(buf, sum);
    uint64_t mag;
    memcpy(&mag, buf, sizeof(mag));
    mag &= 0x7ff0000000000000ULL;
    mag -= 0x340000000000000ULL;
    if ((int64_t)mag < 0) mag = 0;
    memcpy(buf, &mag, sizeof(mag));
    __m128d err = _mm_shuffle_pd(_mm_load_sd(buf), _mm_load_sd(buf), 0);
    this->m_err = err;
    this->m_err = _mm_add_pd(vA.m_err, this->m_err);
    this->m_err = _mm_add_pd(vB.m_err, this->m_err);
}
}   // namespace f4m_141f1ef30

// @f4 0x141f1efa0
// hkcdMathErrorBoundsCalculator::Vector::setAdd   hkcdmatherrorboundscalculator.inl:164
namespace f4m_141f1efb0 {
// src: PC_PDB_2019 0x141f1efb0

// hkcdMathErrorBoundsCalculator::Vector::setAdd
void hkcdMathErrorBoundsCalculator_Vector_setAdd(hkcdMathErrorBoundsCalculator::Vector& result,
                   const hkcdMathErrorBoundsCalculator::Vector& vA,
                   const hkcdMathErrorBoundsCalculator::Vector& vB)
{
	result.m_val.setAdd(vA.m_val, vB.m_val);
	hkcdMathErrorBoundsCalculator::ulp(result.m_val, result.m_err);
	result.m_err.add(vA.m_err);
	result.m_err.add(vB.m_err);
}
}   // namespace f4m_141f1efb0

// @f4 0x141f1f130
// hkRefPtr<hkcdPlanarGeometry::VertexStorage>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_141f1f140 {
struct hkVector4d;
struct hkContainerHeapAllocator;

template <typename T, typename A>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void DestroyObject();

    union {
        uint32_t m_memSizeAndRefCount;
        struct {
            uint16_t m_refCount;
            uint16_t m_sizeAndFlags;
        };
    };

    void removeReference()
    {
        uint32_t oldValue;
        uint32_t newValue;
        do {
            oldValue = m_memSizeAndRefCount;
            newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffffu);
        } while ((uint32_t)_InterlockedCompareExchange((long*)&m_memSizeAndRefCount, (long)newValue, (long)oldValue) != oldValue);
        if ((newValue & 0xffffu) == 0) {
            DestroyObject();
        }
    }
};

namespace hkcdPlanarGeometry {

struct VertexStorage : hkReferencedObject, hkArray<hkVector4d, hkContainerHeapAllocator> {
};

}  // namespace hkcdPlanarGeometry

template <typename T>
struct hkRefPtr {
    T* m_pntr;

    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x141f1f140
template <>
void hkRefPtr<hkcdPlanarGeometry::VertexStorage>::setAndDontIncrementRefCount(hkcdPlanarGeometry::VertexStorage* e)
{
    if (m_pntr != nullptr && m_pntr != e) {
        hkcdPlanarGeometry::VertexStorage* old = m_pntr;
        if (old->m_sizeAndFlags != 0) {
            old->removeReference();
        }
    }
    m_pntr = e;
}
}   // namespace f4m_141f1f140

// @f4 0x141f1f1e0
// hkcdMathErrorBoundsCalculator::Vector::setCross   hkcdmatherrorboundscalculator.inl:227
namespace f4m_141f1f1f0 {
// src: PC_PDB_2019 0x141f1f1f0

void (hkcdMathErrorBoundsCalculator::Vector::* g_setCross)(
    const hkcdMathErrorBoundsCalculator::Vector&,
    const hkcdMathErrorBoundsCalculator::Vector&) = &hkcdMathErrorBoundsCalculator::Vector::setCross;
}   // namespace f4m_141f1f1f0

// @f4 0x141f1f620
// hkInt128Vector4::setCross   hkint128vector4.inl:224
namespace f4m_141f1f630 {
// src: PC_PDB_2019 0x141f1f630

void (hkInt128Vector4::* g_cross)(
    hkInt64Vector4Parameter,
    hkInt64Vector4Parameter) = &hkInt128Vector4::setCross;
}   // namespace f4m_141f1f630

// @f4 0x141f1f720
// hkcdMathErrorBoundsCalculator::Scalar::setDiv   hkcdmatherrorboundscalculator.inl:104
namespace f4m_141f1f730 {
#define g_vectorfConstants g_vectorfConstants_f
// src: reasoned name (SDK member under its real name; public: void __cdecl hkcdMathErrorBoundsCalculator::Scalar::setDiv(hkcdMathErrorBoundsCalculator::Scalar const &,hkcdMathErrorBoundsCalculator::Scalar)
typedef void (hkcdMathErrorBoundsCalculator::Scalar::*PF_)(hkcdMathErrorBoundsCalculator::Scalar const &,hkcdMathErrorBoundsCalculator::Scalar const &);
PF_ volatile keep_fn = &hkcdMathErrorBoundsCalculator::Scalar::setDiv;
}   // namespace f4m_141f1f730

// @f4 0x141f1f860
// hkSimdInt<256>::setFlipSign   hksimdint.inl:152
namespace f4m_141f1f870 {
extern __m128 DAT_142ea1b10;

struct hkSimdInt128 {
    __m128i value;
};

struct hkSimdInt256 {
    hkSimdInt128 m_hi;
    hkSimdInt128 m_lo;
};

struct hkVector4fComparison {
    __m128 m_mask;
};

extern "C" void hkSimdInt_increment_2(hkSimdInt256* obj);

template <int N>
class hkSimdInt;

template <>
class hkSimdInt<256> : public hkSimdInt256 {
public:
    void setFlipSign(hkSimdInt<256> const& a, hkVector4fComparison const& sign);
};

// src: PC_PDB_2019 0x141f1f870
void hkSimdInt<256>::setFlipSign(hkSimdInt<256> const& a, hkVector4fComparison const& sign)
{
    hkSimdInt256 vNeg;
    __m128i mask = _mm_castps_si128(DAT_142ea1b10);
    vNeg.m_hi.value = _mm_andnot_si128(a.m_hi.value, mask);
    vNeg.m_lo.value = _mm_andnot_si128(a.m_lo.value, mask);
    hkSimdInt_increment_2(&vNeg);
    __m128i s0 = _mm_castps_si128(sign.m_mask);
    __m128i t0 = s0;
    t0 = _mm_and_si128(t0, vNeg.m_hi.value);
    s0 = _mm_andnot_si128(s0, a.m_hi.value);
    t0 = _mm_or_si128(t0, s0);
    this->m_hi.value = t0;
    __m128i s1 = _mm_castps_si128(sign.m_mask);
    __m128i t1 = s1;
    s1 = _mm_andnot_si128(s1, a.m_lo.value);
    t1 = _mm_and_si128(t1, vNeg.m_lo.value);
    t1 = _mm_or_si128(t1, s1);
    this->m_lo.value = t1;
}
}   // namespace f4m_141f1f870

// @f4 0x141f1f8f0
// hkSimdInt<128>::setFlipSign   hksimdint128.inl:28
namespace f4m_141f1f900 {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison
void (hkSimdInt<128>::*force_emit)(const hkSimdInt<128>&, hkVector4fComparisonParameter) = &hkSimdInt<128>::setFlipSign;
}   // namespace f4m_141f1f900

// @f4 0x141f1f970
// hkcdMathErrorBoundsCalculator::Vector::setFlipSign   hkcdmatherrorboundscalculator.inl:253
namespace f4m_141f1f980 {
// void hkcdMathErrorBoundsCalculator::Vector::setFlipSign(hkcdMathErrorBoundsCalculator::Vector const& v, hkVector4dComparison const& m)
// src: PC_PDB_2019 0x141f1f980
struct hkVector4d_141f1f980
{
    __m128d xy;
    __m128d zw;
};

struct hkVector4dComparison_141f1f980
{
    __m128d xy;
    __m128d zw;
};

struct Vector_141f1f980
{
    hkVector4d_141f1f980 m_val;
    hkVector4d_141f1f980 m_err;
    void hkcdMathErrorBoundsCalculator_Vector_setFlipSign(const Vector_141f1f980& v, const hkVector4dComparison_141f1f980& m);
};

void Vector_141f1f980::hkcdMathErrorBoundsCalculator_Vector_setFlipSign(const Vector_141f1f980& v, const hkVector4dComparison_141f1f980& m)
{
    const __m128i s0 = _mm_slli_epi64(_mm_srli_epi64(_mm_castpd_si128(m.xy), 63), 63);
    const __m128i s1 = _mm_slli_epi64(_mm_srli_epi64(_mm_castpd_si128(m.zw), 63), 63);
    m_val.xy = _mm_xor_pd(_mm_castsi128_pd(s0), v.m_val.xy);
    m_val.zw = _mm_xor_pd(_mm_castsi128_pd(s1), v.m_val.zw);
    m_err = v.m_err;
}
}   // namespace f4m_141f1f980

// @f4 0x141f1f9c0
// hkInt64Vector4::setFlipSign   hkint64vector4.inl:38
namespace f4m_141f1f9d0 {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison
void (hkInt64Vector4::*force_emit)(hkInt64Vector4Parameter, hkVector4fComparisonParameter) = &hkInt64Vector4::setFlipSign;
}   // namespace f4m_141f1f9d0

// @f4 0x141f1fa10
// hkcdPlanarGeometryPrimitives::Collection<28>::Block::setFree   hkcdplanargeometryprimitivescollection.inl:30
namespace f4m_141f1fa20 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkcdPlanarGeometryPrimitives
{
    namespace Collection_28
    {
        struct Block
        {
            uint32_t unknown000;
            uint32_t unknown004;
            uint32_t unknown008;
        };
    }
}

void Collection_Block_setFree(hkcdPlanarGeometryPrimitives::Collection_28::Block* object)
{
    uint32_t index = object->unknown008;
    object->unknown000 |= 0x80000000;
    index--;
    ((&object->unknown000)[index]) |= 0x80000000;
}
}   // namespace f4m_141f1fa20

// @f4 0x141f1fa30
// hkSimdInt<256>::setFromInt32   hkssesimdint.inl:15
namespace f4m_141f1fa40 {
// src: PC_PDB_2019 0x141f1fa40
template<int N> class hkSimdInt;

template<> class hkSimdInt<256>
{
public:
    __m128i m_hi;
    __m128i m_lo;

    void setFromInt32(int i);
};

// Widens the signed 32-bit value to eight 32-bit lanes: the value in lane 0, its
// sign in the other seven.
void hkSimdInt<256>::setFromInt32(int i)
{
    __m128i value = _mm_castps_si128(_mm_load_ss((const float *)&i));
    __m128i sign = _mm_srai_epi32(_mm_shuffle_epi32(value, 0), 31);
    __m128i low = _mm_or_si128(_mm_slli_si128(sign, 4), value);

    m_lo = low;
    m_hi = _mm_shuffle_epi32(low, 0xff);
}
}   // namespace f4m_141f1fa40

// @f4 0x141f1fa60
// hkSimdInt<128>::setFromInt32   hkssesimdint128.inl:14
namespace f4m_141f1fa70 {
// src: PC_PDB_2019 0x141f1fa70

template <int N> class hkSimdInt;

template <> class hkSimdInt<128>
{
public:
    __m128i m_quad;

    void setFromInt32(int i);
};

void hkSimdInt<128>::setFromInt32(int i)
{
    __m128i v = _mm_castps_si128(_mm_load_ss((const float *)&i));
    __m128i b = _mm_shuffle_epi32(v, 0);
    __m128i sign = _mm_srai_epi32(b, 31);
    m_quad = _mm_or_si128(_mm_slli_si128(sign, 4), v);
}
}   // namespace f4m_141f1fa70

// @f4 0x141f1fa90
// hkSimdInt<128>::setFromUint64   hkssesimdint128.inl:40
namespace f4m_141f1faa0 {
struct Object_141f1faa0 {
    uint64_t first;
    uint64_t second;
};

void hkSimdInt_setFromUint64(Object_141f1faa0* out, uint64_t value)
{
    uint64_t stored = value;
    __m128i v = _mm_loadl_epi64((__m128i*)&stored);
    v = _mm_unpacklo_epi64(v, _mm_setzero_si128());
    _mm_store_si128((__m128i*)out, v);
}
}   // namespace f4m_141f1faa0

// @f4 0x141f1fab0
// hkTransformd::setIdentity   hktransformd.inl:125
namespace f4m_141f1fac0 {
struct hkQuadDouble64
{
    __m128d xy;
    __m128d zw;
};

class hkVector4d
{
public:
    hkQuadDouble64 m_quad;
};

class hkRotationd
{
public:
    hkVector4d m_col0;
    hkVector4d m_col1;
    hkVector4d m_col2;
};

class hkTransformd
{
public:
    void setIdentity();

    hkRotationd m_rotation;
    hkVector4d m_translation;
};

extern const hkVector4d DAT_143828b90;
extern const hkVector4d DAT_143828bb0;
extern const hkVector4d DAT_143828bd0;

// src: PC_PDB_2019 0x141f1fac0
void hkTransformd::setIdentity()
{
    m_rotation.m_col0 = DAT_143828b90;
    m_rotation.m_col1 = DAT_143828bb0;
    m_rotation.m_col2 = DAT_143828bd0;
    m_translation.m_quad.xy = _mm_setzero_pd();
    m_translation.m_quad.zw = _mm_setzero_pd();
}
}   // namespace f4m_141f1fac0

// @f4 0x141f1fb00
// hkcdPlanarGeometryPolygonCollection::Polygon::setMaterialId   hkcdplanargeometrypolygoncollection.inl:18
namespace f4m_141f1fb10 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace hkcdPlanarGeometryPolygonCollection
{
struct Polygon
{
    uint32_t m_materialId;
    uint32_t m_posCellId;
    uint32_t m_negCellId;
    uint32_t m_supportId;
};
}

void hkcdPlanarGeometryPolygonCollection_Polygon_setMaterialId(hkcdPlanarGeometryPolygonCollection::Polygon* const object, int mtlId)
{
    object->m_materialId &= 0xe0000000;
    object->m_materialId |= mtlId & 0x1fffffff;
}
}   // namespace f4m_141f1fb10

// @f4 0x141f204d0
// hkcdPlanarGeometryPrimitives::Plane::setOpposite   hkcdplanargeometryprimitives.inl:76
namespace f4m_141f204e0 {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison
void (hkcdPlanarGeometryPrimitives::Plane::*force_emit)(const hkcdPlanarGeometryPrimitives::Plane&) = &hkcdPlanarGeometryPrimitives::Plane::setOpposite;
}   // namespace f4m_141f204e0

// @f4 0x141f20810
// hkSimdInt<256>::setShiftLeft   hksimdint.inl:241
namespace f4m_141f20820 {
void hkSimdInt_setShiftLeft(__m128i* output, const __m128i* input, uint32_t count);
void hkSimdInt_setShiftRight(__m128i* output, const __m128i* input, uint32_t count);

struct WideValue_141f20820 {
    __m128 low;
    __m128 high;
};

struct WideIntValue_141f20820 {
    __m128i low;
    __m128i high;
};

struct Work_141f20820 {
    __m128i first;
    __m128i second;
    __m128i part0;
    __m128i part1;
};

void hkSimdInt_setShiftLeft_2(WideIntValue_141f20820* result, const WideValue_141f20820* value, int shift)
{
    Work_141f20820 work;
    int count;
    __m128 v0 = _mm_load_ps((const float*)&value->low);
    __m128 v1 = _mm_load_ps((const float*)&value->high);

    _mm_store_ps((float*)&work.part0, v0);
    _mm_store_si128(&work.part1, _mm_castps_si128(v1));

    if (shift > 128) {
        count = shift - 128;
        if (shift > count) {
            work.part0 = work.part1;
            work.part1 = _mm_setzero_si128();
        }
    } else {
        count = shift;
    }

    hkSimdInt_setShiftLeft(&work.second, &work.part0, count);
    hkSimdInt_setShiftRight(&work.first, &work.part1, 128 - count);
    result->low = _mm_or_si128(work.first, work.second);
    hkSimdInt_setShiftLeft(&result->high, &work.part1, count);
}
}   // namespace f4m_141f20820

// @f4 0x141f208c0
// hkSimdInt<128>::setShiftLeft   hksimdint128.inl:64
namespace f4m_141f208d0 {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison
void (hkSimdInt<128>::*force_emit)(const hkSimdInt<128>&, int) = &hkSimdInt<128>::setShiftLeft;
}   // namespace f4m_141f208d0

// @f4 0x141f20bb0
// hkSimdInt<256>::setShiftRight   hksimdint.inl:279
namespace f4m_141f20bc0 {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison
void (hkSimdInt<256>::*force_emit)(const hkSimdInt<256>&, int) = &hkSimdInt<256>::setShiftRight;
}   // namespace f4m_141f20bc0

// @f4 0x141f20c80
// hkSimdInt<128>::setShiftRight   hksimdint128.inl:101
namespace f4m_141f20c90 {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison
void (hkSimdInt<128>::*force_emit)(const hkSimdInt<128>&, int) = &hkSimdInt<128>::setShiftRight;
}   // namespace f4m_141f20c90

// @f4 0x141f20f20
// hkArray<hkHandle<unsigned int,536870911,hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant>,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_141f20f30 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141f20f30 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem_141f20f30 {
    uint8_t unk00[4];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141f20f30
template <>
void hkArray<Elem_141f20f30, Alloc_141f20f30>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141f20f30::get(), this, newCap, static_cast<int>(sizeof(Elem_141f20f30)));
    }
    m_size = n;
}
}   // namespace f4m_141f20f30

// @f4 0x141f20f80
// hkArray<hkIntVector,hkContainerHeapAllocator>::setSize   hkarray.h:349
namespace f4m_141f20f90 {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
};

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult
{
    hkResult(hkResultEnum value) : m_enum(value) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

class hkIntVector
{
public:
    __m128i m_quad;
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    void setSize(int size, const Element& fill);
};

// src: PC_PDB_2019 0x141f20f90
template <>
void hkArray<hkIntVector, hkContainerHeapAllocator>::setSize(int size, const hkIntVector& fill)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        int doubled = capacity + capacity;
        int newCapacity = (size < doubled) ? doubled : size;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newCapacity, sizeof(hkIntVector));
    }
    int count = size - m_size;
    hkIntVector* dest = m_data + m_size;
    for (int i = 0; i < count; ++i)
    {
        new (dest + i) hkIntVector(fill);
    }
    m_size = size;
}
}   // namespace f4m_141f20f90

// @f4 0x141f21010
// hkArray<hkVector4d,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_141f21020 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141f21020 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem_141f21020 {
    uint8_t unk00[32];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141f21020
template <>
void hkArray<Elem_141f21020, Alloc_141f21020>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141f21020::get(), this, newCap, static_cast<int>(sizeof(Elem_141f21020)));
    }
    m_size = n;
}
}   // namespace f4m_141f21020

// @f4 0x141f21070
// hkArray<enum hkcdPlanarGeometryPredicates::Orientation,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_141f21080 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141f21080 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem_141f21080 {
    uint8_t unk00[4];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141f21080
template <>
void hkArray<Elem_141f21080, Alloc_141f21080>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141f21080::get(), this, newCap, static_cast<int>(sizeof(Elem_141f21080)));
    }
    m_size = n;
}
}   // namespace f4m_141f21080

// @f4 0x141f210d0
// hkSimdInt<256>::setSub   hksimdint.inl:182
namespace f4m_141f210e0 {
extern const __m128i DAT_142ea1b10;

struct hkSimdInt128 {
    __m128i value;
};

struct hkSimdInt256 {
    hkSimdInt128 m_hi;
    hkSimdInt128 m_lo;
};

extern "C" void hkSimdInt_increment_2(hkSimdInt256* obj);
extern "C" void hkSimdInt_setAdd(hkSimdInt256* obj, const hkSimdInt256& a, const hkSimdInt256& b);

// src: PC_PDB_2019 0x141f210e0
void hkSimdInt_setSub_2(hkSimdInt256* obj, const hkSimdInt256& a, const hkSimdInt256& b)
{
    hkSimdInt256 negB;
    __m128i hi = _mm_load_si128(&reinterpret_cast<const __m128i*>(&b)[0]);
    __m128i lo = _mm_load_si128(&reinterpret_cast<const __m128i*>(&b)[1]);
    __m128i mask = DAT_142ea1b10;
    hi = _mm_andnot_si128(hi, mask);
    lo = _mm_andnot_si128(lo, mask);
    _mm_store_si128(&reinterpret_cast<__m128i*>(&negB)[0], hi);
    _mm_store_si128(&reinterpret_cast<__m128i*>(&negB)[1], lo);
    hkSimdInt_increment_2(&negB);
    hkSimdInt_setAdd(obj, a, negB);
}
}   // namespace f4m_141f210e0

// @f4 0x141f21130
// hkSimdInt<128>::setSub   hksimdint128.inl:122
namespace f4m_141f21140 {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison
void (hkSimdInt<128>::*force_emit)(const hkSimdInt<128>&, const hkSimdInt<128>&) = &hkSimdInt<128>::setSub;
}   // namespace f4m_141f21140

// @f4 0x141f211f0
// hkcdMathErrorBoundsCalculator::Vector::setSub   hkcdmatherrorboundscalculator.inl:217
namespace f4m_141f21200 {
// src: PC_PDB_2019 0x141f21200

static auto s_fn = &hkcdMathErrorBoundsCalculator::Vector::setSub;
extern "C" void* g_ref = &s_fn;
}   // namespace f4m_141f21200

// @f4 0x141f21420
// hkSimdInt<256>::setUnsignedMul   hkssesimdint.inl:53
namespace f4m_141f21430 {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison
void (hkSimdInt<256>::*force_emit)(const hkSimdInt<256>&, int) = &hkSimdInt<256>::setUnsignedMul;
}   // namespace f4m_141f21430

// @f4 0x141f215a0
// hkSimdInt<256>::setUnsignedMul   hksimdint.inl:299
namespace f4m_141f215b0 {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison
void (hkSimdInt<256>::*force_emit)(const hkSimdInt<128>&, const hkSimdInt<128>&) = &hkSimdInt<256>::setUnsignedMul;
}   // namespace f4m_141f215b0

// @f4 0x141f21910
// hkSimdInt<256>::setUnsignedMul   hksimdint.inl:455
namespace f4m_141f21920 {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison
void (hkSimdInt<256>::*force_emit)(const hkSimdInt<128>&, hkInt64) = &hkSimdInt<256>::setUnsignedMul;
}   // namespace f4m_141f21920

// @f4 0x141f21bc0
// hkInt64Vector4Impl::Shr<0>::shr   hksseint64vector4.inl:252
namespace f4m_141f21bd0 {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison
void (__cdecl *force_emit)(hkInt64Vector4Parameter, hkInt64Vector4&, int) = &hkInt64Vector4Impl::Shr<(hkMathValueType)0>::shr;
}   // namespace f4m_141f21bd0

// @f4 0x141f21c20
// hkSimdInt128Impl::Shr<53,1>::shr   hkssesimdint128.inl:276
namespace f4m_141f21c30 {
struct BitField_141f21c30 {
    uint8_t data[16];
};

void hkSimdInt128Impl_Shr_shr(const BitField_141f21c30* source, BitField_141f21c30* dest)
{
    __m128i value = _mm_load_si128((const __m128i*)source->data);
    value = _mm_srli_si128(value, 6);
    __m128i high = _mm_slli_epi64(value, 0x3b);
    __m128i low = _mm_srli_epi64(value, 5);
    __m128 highShuffled = _mm_shuffle_ps(_mm_castsi128_ps(high), _mm_setzero_ps(), 0x4e);
    __m128i result = _mm_or_si128(_mm_castps_si128(highShuffled), low);
    _mm_store_si128((__m128i*)dest->data, result);
}
}   // namespace f4m_141f21c30

// @f4 0x141f21c50
// hkSimdInt128Impl::Shr<53,0>::shr   hkssesimdint128.inl:294
namespace f4m_141f21c60 {
template <int N>
class hkSimdInt
{
public:
    __m128i m_quad;
};

namespace hkSimdInt128Impl
{
    template <int N, int S>
    struct Shr
    {
        static void shr(const hkSimdInt<128>& iIn, hkSimdInt<128>& iOut);
    };
}

// src: PC_PDB_2019 0x141f21c60
template <>
void hkSimdInt128Impl::Shr<53, 0>::shr(const hkSimdInt<128>& iIn, hkSimdInt<128>& iOut)
{
    const __m128i in = iIn.m_quad;
    const __m128i sign = _mm_srai_epi32(_mm_shuffle_epi32(in, 0xff), 31);
    const __m128i lo = _mm_srli_si128(in, 6);
    const __m128i s9 = _mm_slli_si128(sign, 9);
    const __m128i sHi = _mm_castps_si128(_mm_shuffle_ps(_mm_setzero_ps(), _mm_castsi128_ps(_mm_srli_epi64(s9, 61)), 0x44));
    const __m128i sLo = _mm_slli_epi64(s9, 3);
    const __m128i signFill = _mm_or_si128(sHi, sLo);
    const __m128i loHi = _mm_castps_si128(_mm_shuffle_ps(_mm_castsi128_ps(_mm_slli_epi64(lo, 59)), _mm_setzero_ps(), 0x4e));
    const __m128i loShifted = _mm_or_si128(loHi, _mm_srli_epi64(lo, 5));
    iOut.m_quad = _mm_or_si128(signFill, loShifted);
}
}   // namespace f4m_141f21c60

// @f4 0x141f21cb0
// hkInt64Vector4::storeXy   hksseint64vector4.inl:740
namespace f4m_141f21cc0 {
struct hkInt64Vector4
{
    __m128i m_quad;
    char pad[16];
};

struct hkSimdInt128
{
    __m128i m_quad;
};

// src: PC_PDB_2019 0x141f21cc0
void hkInt64Vector4_storeXy(const hkInt64Vector4* self, hkSimdInt128& x)
{
    __m128d v = _mm_load_pd((const double*)&self->m_quad);
    v = _mm_shuffle_pd(v, v, 1);
    _mm_store_si128(&x.m_quad, _mm_castpd_si128(v));
}
}   // namespace f4m_141f21cc0

// @f4 0x141f21cc0
// hkInt64Vector4::storeZw   hksseint64vector4.inl:749
namespace f4m_141f21cd0 {
template <int N>
class hkSimdInt
{
public:
    __m128i m_quad;
};

class hkInt64Vector4
{
public:
    // src: PC_PDB_2019 0x141f21cd0
    void storeZw(hkSimdInt<128>& x) const;

private:
    __m128i m_quadLow;  // 0x00
    __m128d m_quadHigh; // 0x10
};

void hkInt64Vector4::storeZw(hkSimdInt<128>& x) const
{
    x.m_quad = _mm_castpd_si128(_mm_shuffle_pd(m_quadHigh, m_quadHigh, 1));
}
}   // namespace f4m_141f21cd0

// @f4 0x141f21cd0
// hkVector4UtilImpl<double>::transformPoints   hkvector4util.inl:659
namespace f4m_141f21ce0 {
// src: PC_PDB_2019 0x141f21ce0
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_3[16 * 4]; }
#define g_vectorfConstants g_vectorfConstants_f
#define g_vectordConstants g_vectordConstants_f
#define hkSse_sinCoeff0 hkMath_hkSse_sinCoeff0
#define hkSse_sinCoeff1 hkMath_hkSse_sinCoeff1
#define hkSse_sinCoeff2 hkMath_hkSse_sinCoeff2
#define hkSse_cosCoeff0 hkMath_hkSse_cosCoeff0
#define hkSse_cosCoeff1 hkMath_hkSse_cosCoeff1
#define hkSse_cosCoeff2 hkMath_hkSse_cosCoeff2
#define hkSse_signMask hkMath_hkSse_signMask
#define hkSse_pi hkMath_hkSse_pi
#define hkSse_twoPi hkMath_hkSse_twoPi
#define hkSse_piOver2 hkMath_hkSse_piOver2
#define hkSse_fourOverPi hkMath_hkSse_fourOverPi
#define hkSse_DP1 hkMath_hkSse_DP1
#define hkSse_DP2 hkMath_hkSse_DP2
#define hkSse_DP3 hkMath_hkSse_DP3
#define hkSse_floatOne hkMath_hkSse_floatOne
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_intOne hkMath_hkSse_intOne
#define hkSse_D_sinCoeff0 hkMath_hkSse_D_sinCoeff0
#define hkSse_D_sinCoeff1 hkMath_hkSse_D_sinCoeff1
#define hkSse_D_sinCoeff2 hkMath_hkSse_D_sinCoeff2
#define hkSse_D_sinCoeff3 hkMath_hkSse_D_sinCoeff3
#define hkSse_D_sinCoeff4 hkMath_hkSse_D_sinCoeff4
#define hkSse_D_sinCoeff5 hkMath_hkSse_D_sinCoeff5
#define hkSse_D_cosCoeff0 hkMath_hkSse_D_cosCoeff0
#define hkSse_D_cosCoeff1 hkMath_hkSse_D_cosCoeff1
#define hkSse_D_cosCoeff2 hkMath_hkSse_D_cosCoeff2
#define hkSse_D_cosCoeff3 hkMath_hkSse_D_cosCoeff3
#define hkSse_D_cosCoeff4 hkMath_hkSse_D_cosCoeff4
#define hkSse_D_cosCoeff5 hkMath_hkSse_D_cosCoeff5
#define hkSse_D_atanP0 DAT_142db9f90
#define hkSse_D_atanP1 DAT_142db9fa0
#define hkSse_D_atanP2 DAT_142db9fb0
#define hkSse_D_atanP3 DAT_142db9fc0
#define hkSse_D_atanP4 DAT_142db9fd0
#define hkSse_D_atanQ1 DAT_142db9fe0
#define hkSse_D_atanQ2 DAT_142db9ff0
#define hkSse_D_atanQ3 DAT_142dba000
#define hkSse_D_atanQ4 DAT_142dba010
#define hkSse_D_atanQ5 DAT_142dba020
#define hkSse_D_twoPi hkMath_hkSse_D_twoPi
#define hkSse_D_pi hkMath_hkSse_D_pi
#define hkSse_D_piOver2 hkMath_hkSse_D_piOver2
#define hkSse_D_piOver4 hkMath_hkSse_D_piOver4
#define hkSse_D_fourOverPi hkMath_hkSse_D_fourOverPi
#define hkSse_D_DP1 hkMath_hkSse_D_DP1
#define hkSse_D_DP2 hkMath_hkSse_D_DP2
#define hkSse_D_DP3 hkMath_hkSse_D_DP3
#define hkSse_doubleHalf hkMath_hkSse_doubleHalf
#define hkSse_doubleOne hkMath_hkSse_doubleOne
#define hkSse_D_signMask hkMath_hkSse_D_signMask

namespace HavokError { struct hkFileLine { const char* f; int l; }; }
namespace hkaQuantizedAnimationBuilder { struct Range { hkUint8 d[16]; }; }
namespace hkRadixSort { struct SortData32 { hkUint32 a, b; }; }
namespace hkTaskScheduler { struct TaskInfo { hkUint8 d[24]; }; }
struct hkMassElement { hkUint8 d[80]; };
namespace hknpShapeScalingUtil { struct ShapePair { hkUint8 d[16]; }; }
struct hknpMotion { hkUint8 d[160]; };

void (__cdecl *g_ref)(const hkTransformd&, const hkVector4d*, int, hkVector4d*) = &hkVector4UtilImpl<double>::transformPoints;
}   // namespace f4m_141f21ce0

// @f4 0x141f21e20
// hkcdMathErrorBoundsCalculator::ulp   hkcdmatherrorboundscalculator.inl:46
namespace f4m_141f21e30 {
// src: PC_PDB_2019 0x141f21e30
struct SimdDouble
{
    double value;
    double pad;
};

union BitsVec
{
    uint64_t u;
    __m128d v;
};

void hkcdMathErrorBoundsCalculator_ulp(const SimdDouble* xIn, SimdDouble* ulpOut)
{
    __declspec(align(32)) __m128d slot;
    __m128d x = _mm_load_pd((const double*)xIn);
    double low = _mm_cvtsd_f64(x);
    uint64_t bits;
    memcpy(&bits, &low, 8);
    BitsVec* p = (BitsVec*)&slot;
    p->u = bits;
    uint64_t exponent = bits & 0x7ff0000000000000ULL;
    uint64_t result = exponent - 0x0340000000000000ULL;
    if ((int64_t)result < 0)
        result = 0;
    p->u = result;
    x = _mm_load_sd((const double*)&slot);
    x = _mm_shuffle_pd(x, x, 0);
    _mm_store_pd((double*)ulpOut, x);
}
}   // namespace f4m_141f21e30

// @f4 0x141f21e80
// hkcdMathErrorBoundsCalculator::ulp   hkcdmatherrorboundscalculator.inl:13
namespace f4m_141f21e90 {
#define g_vectorfConstants g_vectorfConstants_f
// src: reasoned name (SDK member under its real name; public: static void __cdecl hkcdMathErrorBoundsCalculator::ulp(hkVector4d const &,hkVector4d &))
typedef void (*PF_)(hkVector4d const &,hkVector4d &);
PF_ volatile keep_fn = &hkcdMathErrorBoundsCalculator::ulp;
}   // namespace f4m_141f21e90
