#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <emmintrin.h>
#include <cstdint>
#include <type_traits>
#include <xmmintrin.h>
#include "havok_base.h"
#include <Windows.h>
#include <algorithm>

// @f4 0x141efb5f0
// hkcdPlanarCsgOperand::GeomSource::GeomSource   hkcdplanarcsgoperand.cpp:223
namespace f4m_141efb600 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    void* m10;
};

struct Object2
{
    void* m0;
    int m8;
    int mc;
    int m10;
};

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

void* hkcdPlanarCsgOperand_GeomSource_ctor(Object2* apArg1, Object* apArg2, int apArg3)
{
    if (apArg2->m10 != 0)
    {
        HkAddReference(apArg2->m10);
    }
    apArg1->m0 = apArg2->m10;
    (&apArg1->mc)[0] = apArg3;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace f4m_141efb600

// @f4 0x141efb650
// hkcdPlanarCsgOperand::GeomSource::GeomSource   hkcdplanarcsgoperand.cpp:230
namespace f4m_141efb660 {
// src: PC_PDB_2019 0x141efb660
class hkFinishLoadedObjectFlag { public: int m_finishing; };
namespace hkcdPlanarCsgOperand {
class GeomSource {
public:
    GeomSource(class hkFinishLoadedObjectFlag);
};
}

hkcdPlanarCsgOperand::GeomSource::GeomSource(class hkFinishLoadedObjectFlag)
{
}
}   // namespace f4m_141efb660

// @f4 0x141efb660
// hkcdPlanarCsgOperand::GeomSource::~GeomSource   hkcdplanarcsgoperand.cpp:246
namespace f4m_141efb670 {
// The base of Havok's reference-counted objects.
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    void removeReference() const
    {
        if (m_memSizeAndFlags != 0) {
            uint32_t oldValue;
            uint32_t newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while ((uint32_t)_InterlockedCompareExchange((long*)&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        mutable uint32_t m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

class hkcdPlanarGeometry : public hkReferencedObject {};

template <class T>
class hkRefPtr {
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkcdPlanarCsgOperand {
public:
    // The geometry an operand was built from.  src: PC_PDB_2019 0x141efb670
    struct GeomSource {
        ~GeomSource();

        hkRefPtr<hkcdPlanarGeometry> m_geometry;
        int m_materialOffset;
        int m_numMaterialIds;
        unsigned int m_flipPolygons;
    };
};

// src: PC_PDB_2019 0x141efb670
hkcdPlanarCsgOperand::GeomSource::~GeomSource()
{
}
}   // namespace f4m_141efb670

// @f4 0x141efb6d0
// hkcdPlanarCsgOperand::hkcdPlanarCsgOperand   hkcdplanarcsgoperand.cpp:187
namespace f4m_141efb6e0 {
extern uint8_t DAT_142ea1778[];

uint64_t * hkcdPlanarCsgOperand_ctor(uint64_t *argument1)
{
  *(uint32_t *)(argument1 + 1) = 0xffff0001;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ea1778);
  argument1[2] = 0;
  argument1[3] = 0;
  argument1[4] = 0;
  argument1[5] = 0;
  *(uint32_t *)(argument1 + 6) = 0;
  *(uint32_t *)((int64_t)argument1 + 0x34) = 0x80000000;
  argument1[7] = 0;
  return argument1;
}
}   // namespace f4m_141efb6e0

// @f4 0x141efb710
// hkcdPlanarCsgOperand::hkcdPlanarCsgOperand   hkcdplanarcsgoperand.cpp:198
namespace f4m_141efb720 {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;                        // +0x00
};

template <class T>
class hkRefPtr
{
public:
    hkRefPtr() : m_pObj(nullptr) {}
    hkRefPtr& operator=(T* pObj)
    {
        m_pObj = pObj;
        return *this;
    }

    T* m_pObj;
};

class hkcdPlanarCsgOperand
{
public:
    hkcdPlanarCsgOperand(hkFinishLoadedObjectFlag flag);
    virtual ~hkcdPlanarCsgOperand();

    unsigned char m_unused_0008[0x30];      // +0x08
    hkRefPtr<void> m_regions;               // +0x38
};

// src: PC_PDB_2019 0x141efb720
hkcdPlanarCsgOperand::hkcdPlanarCsgOperand(hkFinishLoadedObjectFlag flag)
    : m_regions()
{
    if (flag.m_finishing)
        m_regions = nullptr;
}
}   // namespace f4m_141efb720

// @f4 0x141efbb00
// hkcdPlanarCsgOperand::getPlanesCollection   hkcdplanarcsgoperand.cpp:336
namespace f4m_141efbb10 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkcdPlanarGeometryPlanesCollection;

class hkcdPlanarGeometry
{
public:
    uint8_t unknown000[0x18];
    hkcdPlanarGeometryPlanesCollection* planesCollection;
};

class hkcdPlanarSolid
{
public:
    uint8_t unknown000[0x20];
    hkcdPlanarGeometryPlanesCollection* planesCollection;
};

class hkcdConvexCellsTree3D
{
public:
    uint8_t unknown000[0x20];
    hkcdPlanarGeometry* geometry;
};

class hkcdPlanarCsgOperand
{
public:
    const hkcdPlanarGeometryPlanesCollection* hkcdPlanarCsgOperand_getPlanesCollection() const;

    uint8_t unknown000[0x10];
    hkcdPlanarGeometry* geometry;
    uint8_t unknown018[0x8];
    hkcdPlanarSolid* solid;
    uint8_t unknown028[0x10];
    hkcdConvexCellsTree3D* regions;
};

const hkcdPlanarGeometryPlanesCollection* hkcdPlanarCsgOperand::hkcdPlanarCsgOperand_getPlanesCollection() const
{
    if (solid != NULL)
        return solid->planesCollection;
    if (geometry != NULL)
        return geometry->planesCollection;
    if (regions != NULL)
        return regions->geometry->planesCollection;
    return NULL;
}
}   // namespace f4m_141efbb10

// @f4 0x141efbb40
// hkcdPlanarCsgOperand::setPlanesCollection   hkcdplanarcsgoperand.cpp:271
namespace f4m_141efbb50 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    uint8_t pad28[0x10];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

void hkcdPlanarGeometry_setPlanesCollection(void*, void*, void*);
void hkcdPlanarSolid_setPlanesCollection(void*, void*, void*, int);

void hkcdPlanarCsgOperand_setPlanesCollection(Object* apArg1, void* apArg2, void* apArg3)
{
    if (apArg1->m10 != 0)
    {
        hkcdPlanarGeometry_setPlanesCollection(apArg1->m10, apArg2, apArg3);
    }
    if (apArg1->m18 != 0)
    {
        hkcdPlanarGeometry_setPlanesCollection(apArg1->m18, apArg2, apArg3);
    }
    if (apArg1->m20 != 0)
    {
        hkcdPlanarSolid_setPlanesCollection(apArg1->m20, apArg2, apArg3, 0);
    }
    if (apArg1->m38 != 0)
    {
        hkcdPlanarGeometry_setPlanesCollection(apArg1->m38->m20, apArg2, apArg3);
    }
}
}   // namespace f4m_141efbb50

// @f4 0x141efbbc0
// hkcdPlanarCsgOperand::shiftPlaneIds   hkcdplanarcsgoperand.cpp:304
namespace f4m_141efbbd0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    uint8_t pad28[0x10];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

void hkcdPlanarGeometry_shiftPlaneIds(void*, int);
void hkcdPlanarSolid_shiftPlaneIds(void*, int);

void hkcdPlanarCsgOperand_shiftPlaneIds(Object* apArg1, int apArg2)
{
    if (apArg1->m10 != 0)
    {
        hkcdPlanarGeometry_shiftPlaneIds(apArg1->m10, apArg2);
    }
    if (apArg1->m18 != 0)
    {
        hkcdPlanarGeometry_shiftPlaneIds(apArg1->m18, apArg2);
    }
    if (apArg1->m20 != 0)
    {
        hkcdPlanarSolid_shiftPlaneIds(apArg1->m20, apArg2);
    }
    if (apArg1->m38 != 0)
    {
        hkcdPlanarGeometry_shiftPlaneIds(apArg1->m38->m20, apArg2);
    }
}
}   // namespace f4m_141efbbd0

// @f4 0x141efde40
// hkcdPlanarCsgOperand::createGeometryFromGeometrySource   hkcdplanarcsgoperand.cpp:892
namespace f4m_141efde50 {
struct hkcdPlanarCsgOperand;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct hkcdPlanarCsgOperand
{
    uint8_t pad0[0x28];
    void* m28;
    void hkcdPlanarCsgOperand_createGeometryFromGeometrySource(int geomSourceId, void* geomRes, int maxPlaneIdValue, void* polyIds, Object4* remapTable);
};

struct Object2
{
    Object3* m0;
    int m8;
    uint8_t padc[0x4];
    int m10;
};

struct Object3
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, int);
};

struct StackObj40
{
    void* m0;
    int m8;
    unsigned int mc;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void* hkcdPlanarCsgOperand_getPlanesCollection(void*);
void* hkcdPlanarGeometry_getAllPolygons(void*, void*, void*);
void* hkcdPlanarGeometry_appendGeometryPolygons(void*, void*, void*, int, void*, void*, unsigned char, int);
void* hkcdPlanarGeometry_appendGeometryPolygons_2(void*, void*, void*, bool, void*, int);
void* hkcdPlanarGeometryPlanesCollection_computeMappingBetweenPlaneSets(void*, void*, void*);

void hkcdPlanarCsgOperand::hkcdPlanarCsgOperand_createGeometryFromGeometrySource(int geomSourceId, void* geomRes, int maxPlaneIdValue, void* polyIds, Object4* remapTable)
{
    StackObj40 tmp;
    tmp.m0 = 0;
    tmp.m8 = 0;
    void* value = this->m28;
    tmp.mc = 2147483648;
    Object2* sub = (Object2*)((uint8_t*)value + (__int64)geomSourceId * 24);
    hkcdPlanarGeometry_getAllPolygons(sub->m0, &tmp, geomRes);
    void* value4 = sub->m0;
    void* value5;
    value5 = sub->m0->m18;
    if ((void*)value5 != (void*)(hkcdPlanarCsgOperand_getPlanesCollection(this)))
    {
        void* result3 = hkcdPlanarCsgOperand_getPlanesCollection(this);
        hkcdPlanarGeometryPlanesCollection_computeMappingBetweenPlaneSets(value5, result3, remapTable);
        hkcdPlanarGeometry_appendGeometryPolygons(geomRes, sub->m0, remapTable->m0, maxPlaneIdValue, &tmp, polyIds, (sub->m10 != 0), sub->m8);
    }
    else
    {
        hkcdPlanarGeometry_appendGeometryPolygons_2(geomRes, value4, &tmp, (sub->m10 != 0), polyIds, (sub->m8));
    }
    tmp.m8 = 0;
    if ((int)tmp.mc >= 0)
    {
        Object5* obj = (Object5*)&hkContainerHeapAllocator_s_alloc;
        obj->vf4(tmp.m0, (tmp.mc & 0x3fffffff) * 4);
    }
}
}   // namespace f4m_141efde50

// @f4 0x141eff590
// hkcdPlanarCsgOperand::collectUsedPlaneIds   hkcdplanarcsgoperand.cpp:920
namespace f4m_141eff5a0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    uint8_t pad28[0x10];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

void hkcdPlanarGeometry_collectUsedPlaneIds(void*, void*);
void hkcdPlanarSolid_collectUsedPlaneIds(void*, void*);

void hkcdPlanarCsgOperand_collectUsedPlaneIds(Object* apArg1, void* apArg2)
{
    if (apArg1->m10 != 0)
    {
        hkcdPlanarGeometry_collectUsedPlaneIds(apArg1->m10, apArg2);
    }
    if (apArg1->m18 != 0)
    {
        hkcdPlanarGeometry_collectUsedPlaneIds(apArg1->m18, apArg2);
    }
    if (apArg1->m20 != 0)
    {
        hkcdPlanarSolid_collectUsedPlaneIds(apArg1->m20, apArg2);
    }
    if (apArg1->m38 != 0)
    {
        hkcdPlanarGeometry_collectUsedPlaneIds(apArg1->m38->m20, apArg2);
    }
}
}   // namespace f4m_141eff5a0

// @f4 0x141eff600
// hkcdPlanarCsgOperand::addGeometrySource   hkcdplanarcsgoperand.cpp:976
namespace f4m_141eff610 {
// Registering a geometry source with a planar CSG operand: empty or already registered sources are ignored; a new
// source is appended and its first index set right after the previous source's range. Returns the stored source.

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

class hkcdPlanarGeometry : public hkReferencedObject
{
};

class hkcdPlanarSolid : public hkReferencedObject
{
};

class hkcdConvexCellsTree3D : public hkReferencedObject
{
};

class hkcdPlanarCsgOperand : public hkReferencedObject
{
public:
    struct GeomSource
    {
        ~GeomSource();
        GeomSource& operator=(const GeomSource& other);

        hkRefPtr<hkcdPlanarGeometry> m_geometry;
        int m_unk08;   // first index of the source's range (field names not known)
        int m_unk0C;   // size of the range
        int m_unk10;   // compared to detect a source that is already registered
    };

    GeomSource* addGeometrySource(const GeomSource& geomSource);

    hkRefPtr<hkcdPlanarGeometry> m_geometry;
    hkRefPtr<hkcdPlanarGeometry> m_danglingGeometry;
    hkRefPtr<hkcdPlanarSolid> m_solid;
    hkArray<GeomSource, ContainerHeap> m_geomSources;
    hkRefPtr<hkcdConvexCellsTree3D> m_regions;
};

// src: PC_PDB_2019 0x141eff610
hkcdPlanarCsgOperand::GeomSource* hkcdPlanarCsgOperand::addGeometrySource(const GeomSource& geomSource)
{
    if (!geomSource.m_geometry || geomSource.m_unk0C <= 0)
        return 0;

    for (int k = m_geomSources.getSize() - 1; k >= 0; k--)
    {
        const GeomSource& gs = m_geomSources[k];
        if (gs.m_geometry == geomSource.m_geometry && gs.m_unk10 == geomSource.m_unk10)
            return 0;
    }

    m_geomSources.pushBack(geomSource);
    const int numSources = m_geomSources.getSize();
    GeomSource& newSource = m_geomSources[numSources - 1];
    if (numSources > 1)
    {
        newSource.m_unk08 = m_geomSources[numSources - 2].m_unk0C + m_geomSources[numSources - 2].m_unk08;
    }
    else
    {
        newSource.m_unk08 = 0;
    }
    return &newSource;
}
}   // namespace f4m_141eff610

// @f4 0x141f001e0
// hkBitFieldImpl::inplaceBitwiseOp<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> >,hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> >,unsigned int (__cdecl*)(unsigned    hkbitfield.inl:209
namespace f4m_141f001f0 {
// src: PC_PDB_2019 0x141f001f0
struct Storage {
    unsigned int* volatile data;
    int size;
};

typedef unsigned int (__cdecl *BitOp)(unsigned int, unsigned int);

void hkBitFieldImpl_inplaceBitwiseOp(Storage* ret, const Storage* a, BitOp op)
{
    __int64 n = a->size;
    unsigned int* base = ret->data;
    unsigned int* src = a->data;
    if (n == 0)
        return;
    unsigned int* end = base + n;
    unsigned char* delta = (unsigned char*)((unsigned char*)src - (unsigned char*)base);
    do {
        unsigned int av = *(unsigned int*)(delta + (unsigned long long)end - 4);
        unsigned int rv = end[-1];
        --end;
        *end = op(rv, av);
    } while (--n);
}
}   // namespace f4m_141f001f0

// @f4 0x141f003a0
// hkArrayUtil::constructWithArray<hkcdPlanarCsgOperand::GeomSource>   hkarrayutil.inl:52
namespace f4m_141f003b0 {
namespace hkTrait {
template <int N>
struct TraitBool {};
}

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

class hkcdPlanarGeometry : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* object;

    hkRefPtr(const hkRefPtr& other)
    {
        hkRefPtr& src = const_cast<hkRefPtr&>(other);
        if (src.object)
            src.object->addReference();
        object = src.object;
    }
};

struct hkcdPlanarCsgOperand {
    struct GeomSource {
        hkRefPtr<hkcdPlanarGeometry> m_geometry;
        int m_materialOffset;
        int m_numMaterialIds;
        unsigned int m_flipPolygons;
    };
};

class hkArrayUtil {
public:
    static void constructWithArray(hkcdPlanarCsgOperand::GeomSource* t, int n, const hkcdPlanarCsgOperand::GeomSource* tcopy, hkTrait::TraitBool<0>);
};

// src: PC_PDB_2019 0x141f003b0
void hkArrayUtil::constructWithArray(hkcdPlanarCsgOperand::GeomSource* t, int n, const hkcdPlanarCsgOperand::GeomSource* tcopy, hkTrait::TraitBool<0>)
{
    for (int i = 0; i < n; i++)
        new (&t[i]) hkcdPlanarCsgOperand::GeomSource(tcopy[i]);
}
}   // namespace f4m_141f003b0

// @f4 0x141f00570
// hkArrayUtil::destruct<hkcdPlanarCsgOperand::GeomSource>   hkarrayutil.inl:66
namespace f4m_141f00580 {
void hkcdPlanarCsgOperand_GeomSource_dtor(void* entry);

struct Entry_141f00580 {
    char unk00[0x18];
};

struct Table_141f00580 {
    Entry_141f00580 entries[1];
};

void hkArrayUtil_destruct(Table_141f00580* table, int count)
{
    for (int index = count - 1; index >= 0; --index)
    {
        hkcdPlanarCsgOperand_GeomSource_dtor(&table->entries[index]);
    }
}
}   // namespace f4m_141f00580

// @f4 0x141f005c0
// hkArrayUtil::destruct<hkArray<hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>,hkContainerHeapAllocator> >   hkarrayutil.inl:66
namespace f4m_141f005d0 {
// src: PC_PDB_2019 0x141f005d0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct CellLike_141f005d0
{
	hkArray<int, hkContainerHeapAllocator> m_items;
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x141f005d0
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

template void hkArrayUtil::destruct<CellLike_141f005d0>(CellLike_141f005d0* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace f4m_141f005d0

// @f4 0x141f00640
// hkArrayUtil::destruct<hkRefPtr<hkcdPlanarSolid> >   hkarrayutil.inl:66
namespace f4m_141f00650 {
// hkArrayUtil_destruct_2: destroys a run of reference-counted object pointers from the last to the first, releasing each
// reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for hkRefPtr elements).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);

            if ((newVal & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t m_memSizeAndRefCount;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkRefPtr.h and .inl
template <class TYPE>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    TYPE* m_pntr;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void hkArrayUtil_destruct_2(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

template void hkArrayUtil::hkArrayUtil_destruct_2<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace f4m_141f00650

// @f4 0x141f00700
// hkAlgorithm::quickSortRecursive<hkcdOperandImpl::SrcPoly,bool (__cdecl*)(hkcdOperandImpl::SrcPoly const &,hkcdOperandImpl::SrcPoly const &)>   hksort.inl:92
namespace f4m_141f00710 {
// src: PC_PDB_2019 0x141f00710

class hkBool {
    char m_bool;
public:
    __forceinline hkBool() {}
    __forceinline hkBool(bool b) : m_bool(static_cast<char>(b)) {}
    __forceinline operator bool() const { return m_bool != 0; }
};

template <typename TYPE, uint32_t INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    TYPE m_value;
    __forceinline hkHandle() {}
    __forceinline hkHandle& operator=(hkHandle other) {
        m_value = other.m_value;
        return *this;
    }
};

struct __declspec(align(16)) hkVector4f {
    __m128 m_quad;
};

struct hkcdPlanarGeometryPolygonCollection { struct PolygonIdDiscriminant {}; };
namespace hkcdOperandImpl { struct SrcPoly { hkHandle<uint32_t, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> m_polyId; uint32_t m_uid; }; }
typedef bool (*CmpFn)(const hkcdOperandImpl::SrcPoly&, const hkcdOperandImpl::SrcPoly&);

namespace hkAlgorithm {

template <typename T>
class less {
public:
    __forceinline int operator()(const T& a, const T& b) const {
        return (a < b);
    }
};

template <typename T, typename L>
void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

template <>
void quickSortRecursive<hkcdOperandImpl::SrcPoly, CmpFn>(hkcdOperandImpl::SrcPoly* pArr, int d, int h, CmpFn cmpLess) {
    int i, j;
    __declspec(align(16)) hkcdOperandImpl::SrcPoly str;

begin:
    i = h;
    j = d;

    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) {
            j++;
        }
        while (cmpLess(str, pArr[i])) {
            i--;
        }
        if (i >= j) {
            if (i != j) {
                hkcdOperandImpl::SrcPoly zal;
                zal = pArr[i];
                pArr[i] = pArr[j];
                pArr[j] = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}

} // namespace hkAlgorithm
}   // namespace f4m_141f00710

// @f4 0x141f00df0
// hkcdPlanarSolid::ArrayMgr::ArrayMgr   hkcdplanarsolid.inl:289
namespace f4m_141f00e00 {
struct ArrayMgr_141f00e00 {
    const void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint8_t unk20[0xd70];
    uint64_t unkd90;
    uint32_t unkd98;
    uint8_t unkd9c[8];
};

void hkcdPlanarGeometryPrimitives_Collection_clear(ArrayMgr_141f00e00* object);

extern const char DAT_142ea1728;

ArrayMgr_141f00e00* hkcdPlanarSolid_ArrayMgr_ctor(ArrayMgr_141f00e00* object)
{
    object->unk08 = 0xffff0001u;
    object->unk10 = 0;
    object->unk18 = 0;
    object->unk1c = 0x80000000u;
    const void** vtableSlot = &object->vtable;
    *vtableSlot = &DAT_142ea1728;
    object->unkd90 = 0;
    object->unkd98 = 0;
    *(uint64_t*)&object->unkd9c[0] = 0xffffffff80000000ull;
    hkcdPlanarGeometryPrimitives_Collection_clear(object);
    return object;
}
}   // namespace f4m_141f00e00

// @f4 0x141f00ec0
// hkcdConvexCellsCollection::hkcdConvexCellsCollection   hkcdconvexcellscollection.h:104
namespace f4m_141f00ed0 {
extern uint8_t DAT_142ea1750[];
extern void hkcdPlanarGeometryPrimitives_Collection_clear(void);

uint64_t * hkcdConvexCellsCollection_ctor(uint64_t *argument1)
{
  *(uint32_t *)(argument1 + 1) = 0xffff0001;
  *(uint32_t *)((int64_t)argument1 + 0x1c) = 0x80000000;
  argument1[2] = 0;
  *(uint32_t *)(argument1 + 3) = 0;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ea1750);
  hkcdPlanarGeometryPrimitives_Collection_clear();
  return argument1;
}
}   // namespace f4m_141f00ed0

// @f4 0x141f00f00
// hkArray<hkFreeListArrayElement<hkcdPlanarSolid::ArraySlot>,hkContainerHeapAllocator>::~hkArray<hkFreeListArrayElement<hkcdPlanarSolid::ArraySlot>,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141f00f10 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f00f10)

struct hkMemoryAllocator_141f00f10 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141f00f10 {
    uint64_t f;
};

template <typename T>
struct hkArray_141f00f10 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f00f10*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f00f10<Elem_141f00f10>;
}   // namespace f4m_141f00f10

// @f4 0x141f00f60
// hkArray<hkHandle<unsigned int,0,hkcdConvexCellsCollection::CellIdDiscriminant>,hkContainerHeapAllocator>::~hkArray<hkHandle<unsigned int,0,hkcdConvexCellsCollection::CellIdDiscriminant>,hkContainerHea   hkarray.inl:533
namespace f4m_141f00f70 {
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
}   // namespace f4m_141f00f70

// @f4 0x141f00fc0
// hkArray<hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>,hkContainerHeapAllocator>::~hkArray<hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDi   hkarray.inl:533
namespace f4m_141f00fd0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f00fd0)

struct hkMemoryAllocator_141f00fd0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141f00fd0 {
    uint32_t f;
};

template <typename T>
struct hkArray_141f00fd0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f00fd0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f00fd0<Elem_141f00fd0>;
}   // namespace f4m_141f00fd0

// @f4 0x141f01020
// hkArray<hkHandle<unsigned int,0,hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>,hkContainerHeapAllocator>::~hkArray<hkHandle<unsigned int,0,hkcdVertexGeometry::VPolygonCollectionBa   hkarray.inl:533
namespace f4m_141f01030 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f01030)

struct hkMemoryAllocator_141f01030 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141f01030 {
    uint32_t f;
};

template <typename T>
struct hkArray_141f01030 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f01030*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f01030<Elem_141f01030>;
}   // namespace f4m_141f01030

// @f4 0x141f01080
// hkArray<hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>,hkContainerHeapAllocator>::~hkArray<hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDisc   hkarray.inl:533
namespace f4m_141f01090 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f01090)

struct hkMemoryAllocator_141f01090 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141f01090 {
    uint32_t f;
};

template <typename T>
struct hkArray_141f01090 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f01090*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f01090<Elem_141f01090>;
}   // namespace f4m_141f01090

// @f4 0x141f010e0
// hkArray<hkcdPlanarCsgOperand::GeomSource,hkContainerHeapAllocator>::~hkArray<hkcdPlanarCsgOperand::GeomSource,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141f010f0 {
// src: PC_PDB_2019 0x141f010f0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkSignal
{
public:
	void* m_pThis;

	void destroy();
};

namespace hkcdPlanarCsgOperand
{
	struct GeomSource
	{
	public:
		~GeomSource();

		char m_pad[24];
	};
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141f010f0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<hkcdPlanarCsgOperand::GeomSource, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_141f010f0

// @f4 0x141f01160
// hkArray<hkcdOperandImpl::SrcPoly,hkContainerHeapAllocator>::~hkArray<hkcdOperandImpl::SrcPoly,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141f01170 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f01170)

struct hkMemoryAllocator_141f01170 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141f01170 {
    uint64_t f;
};

template <typename T>
struct hkArray_141f01170 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f01170*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f01170<Elem_141f01170>;
}   // namespace f4m_141f01170

// @f4 0x141f011c0
// hkArray<hkArray<hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>,hkContainerHeapAllocator>,hkContainerHeapAllocator>::~hkArray<hkArray<hkHandle<unsigned int,0,hkcdPl   hkarray.inl:533
namespace f4m_141f011d0 {
// src: PC_PDB_2019 0x141572400 (twin 0x141f011d0)

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct hkMemoryAllocator_141f011d0 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct InnerArr_141f011d0 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
    

    ~InnerArr_141f011d0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f011d0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArray_141f011d0 {
    InnerArr_141f011d0* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141f011d0();
};

hkArray_141f011d0::~hkArray_141f011d0() {
    InnerArr_141f011d0* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~InnerArr_141f011d0();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator_141f011d0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
            m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(InnerArr_141f011d0)));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141f011d0

// @f4 0x141f01280
// hkArray<hkRefPtr<hkcdPlanarSolid>,hkContainerHeapAllocator>::~hkArray<hkRefPtr<hkcdPlanarSolid>,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141f01290 {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject() const;

    void removeReference() const
    {
        if ((m_memSizeAndRefCount >> 16) & 0xffff)
        {
            long expected;
            long desired;
            do
            {
                expected = m_memSizeAndRefCount;
                desired = (expected & ~0xffff) | ((expected - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, desired, expected) != expected);
            if ((desired & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    mutable long m_memSizeAndRefCount;
};

template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// A reference to any referenced object (it also keeps its class, not used here).
class hkRefVariant : public hkRefPtr<hkReferencedObject>
{
};

namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkcdPlanarSolid : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x141f01290
template <>
hkArray<hkRefPtr<hkcdPlanarSolid>, hkContainerHeapAllocator>::~hkArray()
{
    clearAndDeallocate();
}
}   // namespace f4m_141f01290

// @f4 0x141f01560
// hkRefPtr<hkcdPlanarSolid::ArrayMgr>::~hkRefPtr<hkcdPlanarSolid::ArrayMgr>   hkrefptr.inl:61
namespace f4m_141f01570 {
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

struct hkRefPtr_141f01570 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141f01570();
};

hkRefPtr_141f01570::~hkRefPtr_141f01570() {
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
}   // namespace f4m_141f01570

// @f4 0x141f015c0
// hkRefPtr<hkcdConvexCellsCollection>::~hkRefPtr<hkcdConvexCellsCollection>   hkrefptr.inl:61
namespace f4m_141f015d0 {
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

struct hkRefPtr_141f015d0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141f015d0();
};

hkRefPtr_141f015d0::~hkRefPtr_141f015d0() {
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
}   // namespace f4m_141f015d0

// @f4 0x141f01620
// hkRefPtr<hkcdConvexCellsTree3D>::~hkRefPtr<hkcdConvexCellsTree3D>   hkrefptr.inl:61
namespace f4m_141f01630 {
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

struct hkRefPtr_141f01630 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141f01630();
};

hkRefPtr_141f01630::~hkRefPtr_141f01630() {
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
}   // namespace f4m_141f01630

// @f4 0x141f01680
// hkRefPtr<hkcdPlanarGeometry>::~hkRefPtr<hkcdPlanarGeometry>   hkrefptr.inl:61
namespace f4m_141f01690 {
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

struct hkRefPtr_141f01690 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141f01690();
};

hkRefPtr_141f01690::~hkRefPtr_141f01690() {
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
}   // namespace f4m_141f01690

// @f4 0x141f016e0
// hkRefPtr<hkcdPlanarGeometryPolygonCollection>::~hkRefPtr<hkcdPlanarGeometryPolygonCollection>   hkrefptr.inl:61
namespace f4m_141f016f0 {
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

struct hkRefPtr_141f016f0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141f016f0();
};

hkRefPtr_141f016f0::~hkRefPtr_141f016f0() {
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
}   // namespace f4m_141f016f0

// @f4 0x141f01740
// hkRefPtr<hkcdPlanarSolid>::~hkRefPtr<hkcdPlanarSolid>   hkrefptr.inl:61
namespace f4m_141f01750 {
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

struct hkRefPtr_141f01750 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141f01750();
};

hkRefPtr_141f01750::~hkRefPtr_141f01750() {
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
}   // namespace f4m_141f01750

// @f4 0x141f01980
// hkcdConvexCellsCollection::~hkcdConvexCellsCollection
namespace f4m_141f01990 {
// addr: 0x1415d86a0
// src: reasoned from RTTI (hkBaseObject-derived array holder destructor)

class Allocator1415d86a0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator1415d86a0 hkContainerHeapAllocator_s_alloc;
extern const void* const DAT_142c4a7c0[];

struct IntBuffer1415d86a0 {
    const void* const* vtable;
    uint64_t unk08;
    void* data;
    uint32_t unk18;
    int32_t count;
};

void hkcdConvexCellsCollection_dtor(IntBuffer1415d86a0* buffer)
{
    int32_t count = buffer->count;
    buffer->unk18 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator1415d86a0* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    buffer->vtable = DAT_142c4a7c0;
}
}   // namespace f4m_141f01990

// @f4 0x141f019e0
// hkcdPlanarSolid::ArrayMgr::operator new   hkcdplanarsolid.h:171
namespace f4m_141f019f0 {
class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void* blockAlloc(int32_t a_numBytes);
};

struct hkMemoryRouter
{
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
	hkMemoryAllocator* heap;  // 58
};

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkcdConvexCellsCollection
{
public:
	static void* operator new(size_t nbytes);
};

// src: PC_PDB_2019 0x141f019f0
void* hkcdConvexCellsCollection::operator new(size_t nbytes)
{
	hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
	return router->heap->blockAlloc(static_cast<int32_t>(nbytes));
}
}   // namespace f4m_141f019f0

// @f4 0x141f01a10
// hkcdConvexCellsCollection::operator new   hkcdconvexcellscollection.h:22
namespace f4m_141f01a20 {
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

void hkcdConvexCellsCollection_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141f01a20

// @f4 0x141f01a40
// hkcdConvexCellsTree3D::operator new   hkcdconvexcellstree3d.h:21
namespace f4m_141f01a50 {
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

void hkcdConvexCellsTree3D_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141f01a50

// @f4 0x141f01a70
// hkcdPlanarCsgOperand::operator new   hkcdplanarcsgoperand.h:21
namespace f4m_141f01a80 {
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

void hkcdPlanarCsgOperand_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141f01a80

// @f4 0x141f01aa0
// hkcdPlanarGeometry::operator new   hkcdplanargeometry.h:22
namespace f4m_141f01ab0 {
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

void hkcdPlanarGeometry_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141f01ab0

// @f4 0x141f01ad0
// hkcdPlanarGeometryPlanesCollection::operator new   hkcdplanargeometryplanescollection.h:25
namespace f4m_141f01ae0 {
// src: PC_PDB_2019 0x141f01ae0

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
};

extern unsigned long hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }

    // The router's allocator table follows its allocator stack; the engine header for it is not
    // part of the shared include set, so the heap slot it exposes is read at its stored offset.
    hkMemoryAllocator& heap() { return **(hkMemoryAllocator**)((char*)this + 0x58); }
};

class hkcdPlanarGeometryPlanesCollection
{
public:
    static void* operator new(unsigned __int64 nbytes);
};

void* hkcdPlanarGeometryPlanesCollection::operator new(unsigned __int64 nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc((int)nbytes);
}
}   // namespace f4m_141f01ae0

// @f4 0x141f01b00
// hkcdPlanarGeometryPolygonCollection::operator new   hkcdplanargeometrypolygoncollection.h:21
namespace f4m_141f01b10 {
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

void hkcdPlanarGeometryPolygonCollection_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141f01b10

// @f4 0x141f01b30
// hkcdPlanarSolid::operator new   hkcdplanarsolid.h:25
namespace f4m_141f01b40 {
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

void hkcdPlanarSolid_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141f01b40

// @f4 0x141f01b60
// hkArrayBase<hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> >::operator delete   hkarray.h:74
namespace f4m_141f01b70 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkArrayBase_op_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141f01b70

// @f4 0x141f01bb0
// hkcdPlanarSolid::ArrayMgr::operator delete   hkcdplanarsolid.h:171
namespace f4m_141f01bc0 {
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

void hkcdPlanarSolid_ArrayMgr_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141f01bc0

// @f4 0x141f01c00
// hkcdConvexCellsCollection::operator delete   hkcdconvexcellscollection.h:22
namespace f4m_141f01c10 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// The thread's memory router slot.
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    static hkMemoryRouter& GetThreadInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }

    void* unk00[11];
    hkMemoryAllocator* m_heap;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint16_t m_unk08;
    uint16_t m_memSizeAndFlags;
};

class hkcdConvexCellsCollection : public hkReferencedObject
{
public:
    static void operator delete(void* p, size_t nbytes);
};

// src: PC_PDB_2019 0x141f01c10
void hkcdConvexCellsCollection::operator delete(void* p, size_t nbytes)
{
    hkReferencedObject* object = static_cast<hkReferencedObject*>(p);
    int size = object->m_memSizeAndFlags != 0xffff ? object->m_memSizeAndFlags : static_cast<int>(nbytes);
    hkMemoryRouter::GetThreadInstance().heap().blockFree(p, size);
}
}   // namespace f4m_141f01c10

// @f4 0x141f01c50
// hkcdPlanarCsgOperand::operator delete   hkcdplanarcsgoperand.h:21
namespace f4m_141f01c60 {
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

void hkcdPlanarCsgOperand_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141f01c60

// @f4 0x141f01cc0
// hkRefPtr<hkcdPlanarSolid::ArrayMgr>::operator=   hkrefptr.inl:73
namespace f4m_141f01cd0 {
// src: PC_PDB_2019 0x14165cd30 (twin 0x141f01cd0)

struct hkRefObj_141f01cd0 {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj_141f01cd0*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr_141f01cd0 {
    const hkRefObj_141f01cd0* m_pntr;

    void hkRefPtr_op_assign(const hkRefPtr_141f01cd0& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call_141f01cd0(hkRefPtr_141f01cd0* a, const hkRefPtr_141f01cd0& b) {
    a->hkRefPtr_op_assign(b);
}
}   // namespace f4m_141f01cd0

// @f4 0x141f01d60
// hkRefPtr<hkcdConvexCellsCollection>::operator=   hkrefptr.inl:73
namespace f4m_141f01d70 {
// src: PC_PDB_2019 0x14165cd30 (twin 0x141f01d70)

struct hkRefObj_141f01d70 {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj_141f01d70*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr_141f01d70 {
    const hkRefObj_141f01d70* m_pntr;

    void hkRefPtr_op_assign_2(const hkRefPtr_141f01d70& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call_141f01d70(hkRefPtr_141f01d70* a, const hkRefPtr_141f01d70& b) {
    a->hkRefPtr_op_assign_2(b);
}
}   // namespace f4m_141f01d70

// @f4 0x141f01e00
// hkRefPtr<hkcdConvexCellsTree3D>::operator=   hkrefptr.inl:109
namespace f4m_141f01e10 {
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

class Obj_141f01e10 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141f01e10
template <>
void hkRefPtr<Obj_141f01e10>::operator=(Obj_141f01e10* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141f01e10

// @f4 0x141f01e90
// hkRefPtr<hkcdPlanarGeometry>::operator=   hkrefptr.inl:73
namespace f4m_141f01ea0 {
// src: PC_PDB_2019 0x14165cd30 (twin 0x141f01ea0)

struct hkRefObj_141f01ea0 {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj_141f01ea0*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr_141f01ea0 {
    const hkRefObj_141f01ea0* m_pntr;

    void hkRefPtr_op_assign_3(const hkRefPtr_141f01ea0& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call_141f01ea0(hkRefPtr_141f01ea0* a, const hkRefPtr_141f01ea0& b) {
    a->hkRefPtr_op_assign_3(b);
}
}   // namespace f4m_141f01ea0

// @f4 0x141f01f30
// hkRefPtr<hkcdPlanarGeometry>::operator=   hkrefptr.inl:109
namespace f4m_141f01f40 {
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

class Obj_141f01f40 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141f01f40
template <>
void hkRefPtr<Obj_141f01f40>::operator=(Obj_141f01f40* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141f01f40

// @f4 0x141f01fc0
// hkRefPtr<hkcdPlanarGeometryPolygonCollection>::operator=   hkrefptr.inl:73
namespace f4m_141f01fd0 {
// src: PC_PDB_2019 0x14165cd30 (twin 0x141f01fd0)

struct hkRefObj_141f01fd0 {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj_141f01fd0*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr_141f01fd0 {
    const hkRefObj_141f01fd0* m_pntr;

    void hkRefPtr_op_assign_4(const hkRefPtr_141f01fd0& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call_141f01fd0(hkRefPtr_141f01fd0* a, const hkRefPtr_141f01fd0& b) {
    a->hkRefPtr_op_assign_4(b);
}
}   // namespace f4m_141f01fd0

// @f4 0x141f02060
// hkRefPtr<hkcdPlanarGeometryPolygonCollection>::operator=   hkrefptr.inl:109
namespace f4m_141f02070 {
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

class Obj_141f02070 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141f02070
template <>
void hkRefPtr<Obj_141f02070>::operator=(Obj_141f02070* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141f02070

// @f4 0x141f020f0
// hkRefPtr<hkcdPlanarSolid>::operator=   hkrefptr.inl:109
namespace f4m_141f02100 {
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

class Obj_141f02100 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141f02100
template <>
void hkRefPtr<Obj_141f02100>::operator=(Obj_141f02100* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141f02100

// @f4 0x141f02380
// hkArray<hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>,hkContainerHeapAllocator>::`scalar deleting destructor'
namespace f4m_141f02390 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target_141f02390(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(4)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace f4m_141f02390

// @f4 0x141f02400
// hkRefPtr<hkcdPlanarSolid>::`scalar deleting destructor'
namespace f4m_141f02410 {
// src: PC_PDB_2019 0x141f02410

struct hkRefObj_141f02410 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void destroy();
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        long combined;
    };

    void removeReference() {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal - 1) & 0xFFFF);
                if (_InterlockedCompareExchange(&combined, newVal, oldVal) == oldVal) {
                    if (static_cast<uint16_t>(newVal) == 0) {
                        destroy();
                    }
                    break;
                }
            }
        }
    }
};

struct hkRefPtr_141f02410 {
    hkRefObj_141f02410* m_pntr;
};

hkRefPtr_141f02410* target_141f02410(hkRefPtr_141f02410* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
    return self;
}
}   // namespace f4m_141f02410

// @f4 0x141f02470
// hkcdPlanarSolid::ArrayMgr::`scalar deleting destructor'
namespace f4m_141f02480 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkcdPlanarSolid_ArrayMgr_dtor(void* self);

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

hkObj* target_141f02480(hkObj* self, uint32_t flags) {
    hkcdPlanarSolid_ArrayMgr_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xda8 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141f02480

// @f4 0x141f024d0
// hkcdConvexCellsCollection::`scalar deleting destructor'
namespace f4m_141f024e0 {
// src: placeholder name hkcdConvexCellsCollection_scalar_deleting_destructor (scalar deleting destructor of an hkReferencedObject-derived class; shape from local disassembly)
extern "C" __declspec(dllimport) void *__stdcall TlsGetValue(unsigned long index);
extern unsigned int hkMemoryRouter_s_memoryRouter;
struct hkMemoryAllocatorStub {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void bufFree(void *p, int numBytes);
};
struct hkContainerHeapAllocatorStub : hkMemoryAllocatorStub { };
extern hkContainerHeapAllocatorStub hkContainerHeapAllocator_s_alloc;
struct hkHeapStub { virtual void v0(); virtual void v1(); virtual void blockFree(void *p, int numBytes); };
struct hkRouterStub { char pad[0x58]; hkHeapStub *heap; };
class hkBaseObject { public: virtual ~hkBaseObject() {} };
struct hkDerivedStub_141f024e0 {
    void *vtable; short pad8; unsigned short memSizeAndFlags;
    char *m_data; int m_size; int m_capacityAndFlags;
};
void *hkcdConvexCellsCollection_scalar_deleting_destructor(hkDerivedStub_141f024e0 *self, unsigned int flags)
{
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0)
        static_cast<hkMemoryAllocatorStub &>(hkContainerHeapAllocator_s_alloc).bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * (int)sizeof(int));
    ::new (static_cast<void *>(self)) hkBaseObject();
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
    if (flags & 1) {
        int size = self->memSizeAndFlags == 0xffff ? 0xd90 : self->memSizeAndFlags;
        ((hkRouterStub *)TlsGetValue(hkMemoryRouter_s_memoryRouter))->heap->blockFree(self, size);
    }
    return self;
}
}   // namespace f4m_141f024e0

// @f4 0x141f02570
// hkcdPlanarCsgOperand::`scalar deleting destructor'
namespace f4m_141f02580 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkcdPlanarCsgOperand_dtor(void* self);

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

hkObj* target_141f02580(hkObj* self, uint32_t flags) {
    hkcdPlanarCsgOperand_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x40 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141f02580

// @f4 0x141f025d0
// hkArrayBase<hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> >::_append   hkarray.inl:406
namespace f4m_141f025e0 {
// src: PDB 1.10.155
struct hkcdPlanarGeometryPolygonCollection { struct PolygonIdDiscriminant {}; };
template <class T, int Z, class D> struct hkHandle { T m_value; };

struct hkResult {
    int m_enum;
    hkResult(int e) : m_enum(e) {}
};

class hkMemoryAllocator;

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};

template <class T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    __forceinline void _reserve(hkMemoryAllocator& alloc, int n) {
        int cap = getCapacity();
        if (cap < n) {
            int cap2 = 2 * cap;
            int req = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, req, sizeof(T));
        }
    }
    void _append_141f025e0(hkMemoryAllocator& alloc, const T* t, int numtoinsert);
};

template <>
void hkArrayBase<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>::_append_141f025e0(hkMemoryAllocator& alloc, const hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>* t, int numtoinsert) {
    int newSize = m_size + numtoinsert;
    if (newSize > getCapacity()) {
        _reserve(alloc, newSize);
    }
    hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>* dst = m_data + m_size;
    for (int i = 0; i < numtoinsert; ++i) {
        dst[i] = t[i];
    }
    m_size = newSize;
}
}   // namespace f4m_141f025e0

// @f4 0x141f02760
// hkFreeListArray<hkcdPlanarSolid::ArraySlot,hkHandle<unsigned int,4294967295,hkcdPlanarSolid::ArrayIdDiscriminant>,128,hkDefaultFreeListArrayOperations<hkcdPlanarSolid::ArraySlot> >::_clear   hkfreelistarray.inl:48
namespace f4m_141f02770 {
// src: reasoned from the slab allocation fast path
struct hkStackAllocatorAccess : hkLifoAllocator
{
    static inline void* allocateAligned(hkLifoAllocator& stack, int numBytes)
    {
        void* hkLifoAllocator::* const cursor = &hkStackAllocatorAccess::m_cur;
        const int hkLifoAllocator::* const slabSize = &hkStackAllocatorAccess::m_slabSize;
        void* hkLifoAllocator::* const end = &hkStackAllocatorAccess::m_end;
        void* (hkLifoAllocator::* const allocateSlab)(int) =
            &hkStackAllocatorAccess::allocateFromNewSlab;

        const int alignedBytes = (numBytes + 127) & ~127;
        void* buffer = stack.*cursor;
        void* next = static_cast<char*>(buffer) + alignedBytes;
        if (alignedBytes <= stack.*slabSize && next <= stack.*end)
        {
            stack.*cursor = next;
        }
        else
        {
            buffer = (stack.*allocateSlab)(alignedBytes);
        }
        return buffer;
    }
};

// src: PC_PDB_2019 (local storage layout and destructor signature)
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline void initialize(int capacity)
    {
        m_initialCapacity = capacity;
        T* buffer = capacity ? static_cast<T*>(hkStackAllocatorAccess::allocateAligned(
                                   hkMemoryRouter::getInstance().stack(),
                                   capacity * static_cast<int>(sizeof(T))))
                             : 0;
        this->m_data = buffer;
        m_localMemory = buffer;
        this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

private:
    T* m_localMemory;
    int m_initialCapacity;
};

template <typename Array>
struct hkBitFieldStorage
{
    ~hkBitFieldStorage();

    Array m_words;
    int m_numBits;
};

// src: PC_PDB_2019 (nested slot and handle types)
class hkcdPlanarSolid
{
public:
    struct ArrayIdDiscriminant;

    struct ArraySlot
    {
        unsigned int m_nodeId;
        unsigned int m_flags;
    };
};

// src: reasoned from the free-list link and array element stride
template <typename T>
struct hkFreeListArrayElement
{
    union
    {
        T m_value;
        int m_next;
    };
};

template <typename T>
struct hkDefaultFreeListArrayOperations;

// src: PC_PDB_2019 0x141f02770
template <typename T, typename Id, int Growth, typename Operations>
struct hkFreeListArray
{
private:
    void _clear(hkTrait::TraitBool<false>);

    hkArray<hkFreeListArrayElement<T>, hkContainerHeapAllocator> m_elements;
    int m_firstFree;
};

template <>
void hkFreeListArray<hkcdPlanarSolid::ArraySlot,
                     hkHandle<unsigned int, 0xffffffffu, hkcdPlanarSolid::ArrayIdDiscriminant>,
                     128, hkDefaultFreeListArrayOperations<hkcdPlanarSolid::ArraySlot> >::_clear(
    hkTrait::TraitBool<false>)
{
    const int numBits = m_elements.getSize();
    typedef hkBitFieldStorage<hkLocalArray<unsigned int> > BitField;
    std::aligned_storage<sizeof(BitField), __alignof(BitField)>::type storage;
    BitField& isElementFree = *::new (&storage) BitField;
    const int numWords = (numBits + 31) >> 5;
    isElementFree.m_words.initialize(numWords);
    isElementFree.m_numBits = numBits;
    unsigned int* words = isElementFree.m_words.begin();
    if (isElementFree.m_words.getCapacity() < numWords)
    {
        isElementFree.m_words.reserve(numWords);
        words = isElementFree.m_words.begin();
    }
    isElementFree.m_words.setSizeUnchecked(numWords);
    if (numWords - 1 >= 0)
    {
        hkString::memSet4(words, 0, numWords);
        words = isElementFree.m_words.begin();
    }

    while (m_firstFree != -1)
    {
        const hkLong index = m_firstFree;
        const int bit = static_cast<int>(index) & 31;
        words[index >> 5] |= 1u << bit;
        m_firstFree = m_elements[m_firstFree].m_next;
        if (m_firstFree != -1)
            words = isElementFree.m_words.begin();
    }

    m_elements.setSizeUnchecked(0);
    isElementFree.~BitField();
}
}   // namespace f4m_141f02770

// @f4 0x141f028b0
// hkArrayBase<hkFreeListArrayElement<hkcdPlanarSolid::ArraySlot> >::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141f028c0 {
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
}   // namespace f4m_141f028c0

// @f4 0x141f02910
// hkArrayBase<hkHandle<unsigned int,0,hkcdConvexCellsCollection::CellIdDiscriminant> >::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141f02920 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141f02920)

struct hkMemoryAllocator_141f02920 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141f02920 {
    uint32_t f;
};

template <typename T>
struct hkArrayBase_141f02920 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141f02920& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141f02920<Elem_141f02920>;
}   // namespace f4m_141f02920

// @f4 0x141f02970
// hkArrayBase<hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> >::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141f02980 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141f02980)

struct hkMemoryAllocator_141f02980 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141f02980 {
    uint32_t f;
};

template <typename T>
struct hkArrayBase_141f02980 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141f02980& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141f02980<Elem_141f02980>;
}   // namespace f4m_141f02980

// @f4 0x141f029d0
// hkArrayBase<hkHandle<unsigned int,0,hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant> >::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141f029e0 {
// Havok's memory allocator interface.
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <typename T>
    void _bufFree(void* p, int numElem)
    {
        bufFree(p, numElem * int(sizeof(T)));
    }
};

// A typed integer handle with a reserved invalid value.
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    TYPE m_value;
};

class hkcdVertexGeometry {
public:
    class VPolygonCollectionBase {
    public:
        struct VPolygonIdDiscriminant;
    };
};

template <typename T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = (int)0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Empties the array and frees its buffer unless the buffer is not the array's to free.  src: PC_PDB_2019 0x141f029e0
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template void hkArrayBase<hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace f4m_141f029e0

// @f4 0x141f02a30
// hkArrayBase<hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> >::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141f02a40 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141f02a40)

struct hkMemoryAllocator_141f02a40 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141f02a40 {
    uint32_t f;
};

template <typename T>
struct hkArrayBase_141f02a40 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141f02a40& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141f02a40<Elem_141f02a40>;
}   // namespace f4m_141f02a40

// @f4 0x141f02a90
// hkArrayBase<hkcdPlanarCsgOperand::GeomSource>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141f02aa0 {
// src: PC_PDB_2019 0x141f02aa0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkSignal
{
public:
	void destroy();
};

namespace hkcdPlanarCsgOperand
{
	class GeomSource
	{
	public:
		~GeomSource();

		char m_pad[24];
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141f02aa0
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<hkcdPlanarCsgOperand::GeomSource>;
}   // namespace f4m_141f02aa0

// @f4 0x141f02b20
// hkArrayBase<hkcdOperandImpl::SrcPoly>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141f02b30 {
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

void hkArrayBase_clearAndDeallocate_2(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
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
}   // namespace f4m_141f02b30

// @f4 0x141f02b80
// hkArrayBase<hkArray<hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>,hkContainerHeapAllocator> >::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141f02b90 {
// src: PC_PDB_2019 0x141571400 (twin 0x141f02b90)

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct hkMemoryAllocator_141f02b90 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141f02b90 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~Elem_141f02b90() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f02b90*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArrayBase_141f02b90 {
    Elem_141f02b90* m_data;
    int m_size;
    int m_capacityAndFlags;

    void hkArrayBase_clearAndDeallocate_3(hkMemoryAllocator_141f02b90& alloc) {
        Elem_141f02b90* p = m_data;
        for (int i = m_size - 1; i >= 0; --i) {
            p[i].~Elem_141f02b90();
        }
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(Elem_141f02b90)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

void call_141f02b90(hkArrayBase_141f02b90* a, hkMemoryAllocator_141f02b90& alloc) {
    a->hkArrayBase_clearAndDeallocate_3(alloc);
}
}   // namespace f4m_141f02b90

// @f4 0x141f02c50
// hkArrayBase<hkRefPtr<hkcdPlanarSolid> >::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141f02c60 {
struct hkReferencedObject_141f02c60 {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr_141f02c60 {
    const hkReferencedObject_141f02c60* m_pntr;
    ~hkRefPtr_141f02c60() {
        const hkReferencedObject_141f02c60* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkMemoryAllocator_141f02c60 {
    virtual void f00() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void f18() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkArrayBase_141f02c60 {
    hkRefPtr_141f02c60* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141f02c60& alloc);
};

// src: PC_PDB_2019 0x141f02c60
void hkArrayBase_141f02c60::_clearAndDeallocate(hkMemoryAllocator_141f02c60& alloc) {
    hkRefPtr_141f02c60* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr_141f02c60();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkRefPtr_141f02c60));
    }
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}
}   // namespace f4m_141f02c60

// @f4 0x141f02d20
// hkArrayBase<hkRefPtr<hkcdPlanarSolid::ArrayMgr> >::_expandOne   hkarray.inl:361
namespace f4m_141f02d30 {
struct Entry
{
    uint64_t value;
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

void hkArrayUtil_reserveMore(void* allocator, void* array, int entrySize);

Entry* hkArrayBase_expandOne(Array* array, void* allocator)
{
    if (array->count == (array->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(allocator, array, sizeof(Entry));
    Entry* entry = array->entries + array->count;
    if (entry != nullptr)
        entry->value = 0;
    return array->entries + array->count++;
}
}   // namespace f4m_141f02d30

// @f4 0x141f02d80
// hkArrayBase<hkRefPtr<hkcdConvexCellsCollection> >::_expandOne   hkarray.inl:361
namespace f4m_141f02d90 {
struct Entry
{
    uint64_t value;
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

void hkArrayUtil_reserveMore(void* allocator, void* array, int entrySize);

Entry* hkArrayBase_expandOne_2(Array* array, void* allocator)
{
    if (array->count == (array->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(allocator, array, sizeof(Entry));
    Entry* entry = array->entries + array->count;
    if (entry != nullptr)
        entry->value = 0;
    return array->entries + array->count++;
}
}   // namespace f4m_141f02d90

// @f4 0x141f02de0
// hkArrayBase<hkRefPtr<hkcdPlanarGeometryPolygonCollection> >::_expandOne   hkarray.inl:361
namespace f4m_141f02df0 {
struct Entry
{
    uint64_t value;
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

void hkArrayUtil_reserveMore(void* allocator, void* array, int entrySize);

Entry* hkArrayBase_expandOne_3(Array* array, void* allocator)
{
    if (array->count == (array->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(allocator, array, sizeof(Entry));
    Entry* entry = array->entries + array->count;
    if (entry != nullptr)
        entry->value = 0;
    return array->entries + array->count++;
}
}   // namespace f4m_141f02df0

// @f4 0x141f02e40
// hkArrayBase<hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> >::_pushBack   hkarray.inl:274
namespace f4m_141f02e50 {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = static_cast<T*>(bufAlloc(numBytes));
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}

struct hkResult
{
    enum hkResultEnum
    {
        HK_SUCCESS,
        HK_FAILURE
    };

    hkResult(hkResultEnum e) : m_enum(e) {}

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}

template <class TYPE, TYPE INVALID_VALUE, class DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

class hkcdPlanarGeometryPolygonCollection
{
public:
    struct PolygonIdDiscriminant
    {
    };
};

// src: PC_PDB_2019 0x141f02e50
template <>
void hkArrayBase<hkHandle<unsigned int, 0x0u, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>::_pushBack(hkMemoryAllocator& alloc, hkHandle<unsigned int, 0x0u, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> const& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(hkHandle<unsigned int, 0x0u, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>)));
    hkArrayUtil::constructWithCopy<hkHandle<unsigned int, 0x0u, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>(m_data + m_size, 1, t);
    m_size++;
}
}   // namespace f4m_141f02e50

// @f4 0x141f02e90
// hkArrayBase<hkcdPlanarCsgOperand::GeomSource>::_pushBack   hkarray.inl:274
namespace f4m_141f02ea0 {
// src: PC_PDB_2019 0x141f02ea0 (hkArrayBase<hkcdPlanarCsgOperand::GeomSource>::_pushBack); body follows the Havok hkArrayBase template.

// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
};

// src: Havok (hkArrayUtil)
struct hkArrayUtil
{
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

// src: Havok (hkReferencedObject, reduced: 16-bit reference count in the low half of the word at +8, memory size
// and flags in the high half; a size of 0 marks an object that is never freed)
class hkReferencedObject
{
public:
	virtual ~hkReferencedObject();

	void addReference() const
	{
		if (m_memSizeAndFlags != 0)
		{
			long oldValue;
			long newValue;
			do
			{
				oldValue = m_countAndSize;
				newValue = ((oldValue + 1) ^ oldValue) & 0xffff ^ oldValue;
			} while (_InterlockedCompareExchange(&m_countAndSize, newValue, oldValue) != oldValue);
		}
	}

	union
	{
		mutable volatile long m_countAndSize;   // 08
		struct
		{
			short m_referenceCount;             // 08
			unsigned short m_memSizeAndFlags;   // 0a
		};
	};
};

// src: Havok (hkRefPtr<T>)
template <class T>
class hkRefPtr
{
public:
	hkRefPtr(const hkRefPtr& rp)
	{
		if (rp.m_pntr)
			rp.m_pntr->addReference();
		m_pntr = rp.m_pntr;
	}

	T* m_pntr;
};

// src: Havok (hkcdPlanarGeometry)
class hkcdPlanarGeometry : public hkReferencedObject
{
};

// src: PC_PDB_2019 (hkcdPlanarCsgOperand::GeomSource)
class hkcdPlanarCsgOperand
{
public:
	struct GeomSource
	{
		hkRefPtr<hkcdPlanarGeometry> m_geometry;   // 00
		int m_materialOffset;                      // 08
		int m_numMaterialIds;                      // 0c
		unsigned int m_flipPolygons;               // 10
	};
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase
{
public:
	enum { CAPACITY_MASK = 0x3fffffff };

	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

	void _pushBack(hkMemoryAllocator& alloc, const T& t);

	T* m_data;                 // 00
	int m_size;                // 08
	int m_capacityAndFlags;    // 0c
};

template <class T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
	if (m_size == getCapacity())
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	new (m_data + m_size) T(t);
	m_size++;
}

template void hkArrayBase<hkcdPlanarCsgOperand::GeomSource>::_pushBack(hkMemoryAllocator& alloc, const hkcdPlanarCsgOperand::GeomSource& t);
}   // namespace f4m_141f02ea0

// @f4 0x141f02f30
// hkArrayBase<hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> >::_reserve   hkarray.inl:76
namespace f4m_141f02f40 {
struct HashSlot_141f02f40
{
    uint32_t value;
};

struct HashTable_141f02f40
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot_141f02f40* slot, void* key, HashTable_141f02f40* table, int capacity, int mode);

HashSlot_141f02f40* hkArrayBase_reserve(HashTable_141f02f40* table, HashSlot_141f02f40* slot, void* key, int capacity)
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
}   // namespace f4m_141f02f40

// @f4 0x141f02f80
// hkArrayBase<hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> >::_reserve   hkarray.inl:76
namespace f4m_141f02f90 {
struct HashSlot_141f02f40;
struct HashTable_141f02f40;

struct HashSlot_141f02f90
{
    uint32_t value;
};

struct HashTable_141f02f90
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_141f02f40*,void*,HashTable_141f02f40*,int,int);

HashSlot_141f02f90* hkArrayBase_reserve_2(HashTable_141f02f90* table, HashSlot_141f02f90* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141f02f40*)slot, key, (HashTable_141f02f40*)table, capacity, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141f02f90

// @f4 0x141f02fd0
// hkArrayBase<hkcdPlanarCsgOperand::GeomSource>::_reserve   hkarray.inl:76
namespace f4m_141f02fe0 {
struct HashSlot_141f02f40;
struct HashTable_141f02f40;

struct HashSlot
{
    uint32_t value;
};

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_141f02f40*,void*,HashTable_141f02f40*,int,int);

HashSlot* hkArrayBase_reserve_3(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141f02f40*)slot, key, (HashTable_141f02f40*)table, capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141f02fe0

// @f4 0x141f03020
// hkArrayBase<hkcdOperandImpl::SrcPoly>::_reserve   hkarray.inl:76
namespace f4m_141f03030 {
struct HashSlot_141f02f40;
struct HashTable_141f02f40;

struct HashSlot_141f03030
{
    uint32_t value;
};

struct HashTable_141f03030
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_141f02f40*,void*,HashTable_141f02f40*,int,int);

HashSlot_141f03030* hkArrayBase_reserve_4(HashTable_141f03030* table, HashSlot_141f03030* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141f02f40*)slot, key, (HashTable_141f02f40*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141f03030

// @f4 0x141f03070
// hkArrayBase<hkArray<hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>,hkContainerHeapAllocator> >::_reserve   hkarray.inl:76
namespace f4m_141f03080 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141f03080 {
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

// src: PC_PDB_2019 0x141f03080
template <>
hkResult hkArrayBase<Elem_141f03080>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141f03080)));
    }
    return hkResult(0);
}
}   // namespace f4m_141f03080

// @f4 0x141f030c0
// hkArrayBase<hkRefPtr<hkcdPlanarSolid> >::_reserve   hkarray.inl:76
namespace f4m_141f030d0 {
struct HashSlot_141f02f40;
struct HashTable_141f02f40;

struct HashSlot_141f030d0
{
    uint32_t value;
};

struct HashTable_141f030d0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_141f02f40*,void*,HashTable_141f02f40*,int,int);

HashSlot_141f030d0* hkArrayBase_reserve_5(HashTable_141f030d0* table, HashSlot_141f030d0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141f02f40*)slot, key, (HashTable_141f02f40*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141f030d0

// @f4 0x141f03110
// hkArrayBase<hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> >::_setSize   hkarray.inl:310
namespace f4m_141f03120 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141f03120 {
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

// src: PC_PDB_2019 0x141f03120
template <>
void hkArrayBase<Elem_141f03120>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141f03120)));
    }
    m_size = n;
}
}   // namespace f4m_141f03120

// @f4 0x141f03170
// hkArrayBase<hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> >::_setSize   hkarray.inl:310
namespace f4m_141f03180 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141f03180 {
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

// src: PC_PDB_2019 0x141f03180
template <>
void hkArrayBase<Elem_141f03180>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141f03180)));
    }
    m_size = n;
}
}   // namespace f4m_141f03180

// @f4 0x141f031d0
// hkArrayBase<hkcdOperandImpl::SrcPoly>::_setSize   hkarray.inl:310
namespace f4m_141f031e0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141f031e0 {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141f031e0
template <>
void hkArrayBase<Elem_141f031e0>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141f031e0)));
    }
    m_size = n;
}
}   // namespace f4m_141f031e0

// @f4 0x141f03230
// hkArrayBase<hkArray<hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>,hkContainerHeapAllocator> >::_setSize   hkarray.inl:310
namespace f4m_141f03240 {
// src: PC_PDB_2019 0x1417607b0 (twin 0x141f03240)

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct hkMemoryAllocator_141f03240 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct CellData_141f03240 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    CellData_141f03240() : m_data(nullptr), m_size(0), m_capacityAndFlags(0x80000000) {}
    ~CellData_141f03240() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f03240*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkResult_141f03240 {
    int m_enum;
};

extern "C" void hkArrayUtil_reserve(hkResult_141f03240* out, hkMemoryAllocator_141f03240& alloc, void* arr, int reqCap, int elemSize);

struct hkArrayBase_141f03240 {
    CellData_141f03240* m_data;
    int m_size;
    int m_capacityAndFlags;

    void hkArrayBase_setSize(hkMemoryAllocator_141f03240& alloc, int n) {
        int cap = m_capacityAndFlags & 0x3FFFFFFF;
        if (cap < n) {
            int cap2 = cap * 2;
            hkResult_141f03240 res;
            hkArrayUtil_reserve(&res, alloc, this, (n < cap2) ? cap2 : n, sizeof(CellData_141f03240));
        }
        int numDestruct = m_size - n;
        CellData_141f03240* p = m_data + n;
        for (int i = numDestruct - 1; i >= 0; --i) {
            p[i].~CellData_141f03240();
        }
        int numConstruct = n - m_size;
        CellData_141f03240* q = m_data + m_size;
        for (int i = 0; i < numConstruct; ++i) {
            ::new (static_cast<void*>(q + i)) CellData_141f03240();
        }
        m_size = n;
    }
};

void call_141f03240(hkArrayBase_141f03240* a, hkMemoryAllocator_141f03240& alloc, int n) {
    a->hkArrayBase_setSize(alloc, n);
}
}   // namespace f4m_141f03240

// @f4 0x141f03330
// hkArrayBase<hkRefPtr<hkcdPlanarSolid> >::_setSize   hkarray.inl:319
namespace f4m_141f03340 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(0) {}

    hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
        {
            rp.m_pntr->addReference();
        }
        m_pntr = rp.m_pntr;
    }

    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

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

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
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
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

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

    // Resizes to n elements, destroying removed ones and copy-constructing new ones from fill.
    // src: PC_PDB_2019 0x141f03340
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::constructWithCopy(m_data + m_size, n - m_size, fill);
        m_size = n;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

class hkcdPlanarSolid : public hkReferencedObject
{
};

template void hkArrayBase<hkRefPtr<hkcdPlanarSolid> >::_setSize(hkMemoryAllocator& alloc, int n, const hkRefPtr<hkcdPlanarSolid>& fill);
}   // namespace f4m_141f03340

// @f4 0x141f036c0
// hkcdPlanarGeometryPrimitives::Collection<28>::clear   hkcdplanargeometryprimitivescollection.inl:441
namespace f4m_141f036d0 {
// hkcdPlanarGeometryPrimitives::Collection<28>::clear()
// src: PC_PDB_2019 0x141f036d0 (function name)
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
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::setAllocated()
{
    m_prevBlockAddr &= ~FREE_BLOCK_FLAG;
    reinterpret_cast<int*>(this)[m_size - 1] &= ~FREE_BLOCK_FLAG;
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


template <>
void hkcdPlanarGeometryPrimitives::Collection<28>::clear()
{
    // We will create two allocated blocks, marking the beginning and end of the entire memory buffer.
    m_storage.setSize(0);
    m_storage.setSize((MIN_BLOCK_SIZE << 1), 0);
    Block* firstBlock    = accessFreeBlock(0);
    Block* lastBlock    = accessFreeBlock(MIN_BLOCK_SIZE);

    // Configure blocks
    firstBlock->setSize(MIN_BLOCK_SIZE);    lastBlock->setSize(MIN_BLOCK_SIZE);
    firstBlock->setAllocated();                lastBlock->setAllocated();
    firstBlock->setNextBlockAddress(0);        lastBlock->setNextBlockAddress(0);
    firstBlock->setPrevBlockAddress(0);        lastBlock->setPrevBlockAddress(0);

    // No free blocks
    m_primaryBitmap    = 0;
    for (int i = 0; i < NUM_SECONDARY_BMPS; i++)
    {
        m_secondaryBitmaps[i] = 0;
        for (int j = 0; j < MAX_DIVISIONS; j++)
        {
            m_freeBlocks[i][j] = INVALID_BLOCK_ADDR;
        }
    }
}
}   // namespace f4m_141f036d0

// @f4 0x141f03860
// hkArrayBase<hkcdPlanarCsgOperand::GeomSource>::clear   hkarray.inl:90
namespace f4m_141f03870 {
class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

namespace hkArrayUtil
{
    template<typename T>
    inline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    // src: PC_PDB_2019 0x141f03870
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkcdPlanarCsgOperand { struct GeomSource
{
    ~GeomSource();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};
} 

template void hkArrayBase<hkcdPlanarCsgOperand::GeomSource>::clear();
}   // namespace f4m_141f03870

// @f4 0x141f038c0
// hkArrayBase<hkArray<hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>,hkContainerHeapAllocator> >::clear   hkarray.inl:90
namespace f4m_141f038d0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);           // 0x20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;     // hkContainerHeapAllocator::s_alloc

struct hkContainerHeapAllocator {};
struct hkcdPlanarGeometryPolygonCollection { struct PolygonIdDiscriminant; };
template <typename T, T invalid, typename D> struct hkHandle { T m_value; };

template <class T, class A>
class hkArray
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    ~hkArray()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
class hkArrayBase
{
public:
    void clear();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

typedef hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator> PolyArray;

// src: PC_PDB_2019 0x141f038d0
template <>
void hkArrayBase<PolyArray>::clear()
{
    PolyArray* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~PolyArray();
    m_size = 0;
}
}   // namespace f4m_141f038d0

// @f4 0x141f03960
// hkArrayBase<hkRefPtr<hkcdPlanarSolid> >::clear   hkarray.inl:90
namespace f4m_141f03970 {
struct hkReferencedObject_141f03970 {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr_141f03970 {
    const hkReferencedObject_141f03970* m_pntr;
    ~hkRefPtr_141f03970() {
        const hkReferencedObject_141f03970* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkArrayBase_141f03970 {
    hkRefPtr_141f03970* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

// src: PC_PDB_2019 0x141f03970
void hkArrayBase_141f03970::clear() {
    hkRefPtr_141f03970* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr_141f03970();
    }
    m_size = 0;
}
}   // namespace f4m_141f03970

// @f4 0x141f03a10
// hkFreeListArray<hkcdPlanarSolid::ArraySlot,hkHandle<unsigned int,4294967295,hkcdPlanarSolid::ArrayIdDiscriminant>,128,hkDefaultFreeListArrayOperations<hkcdPlanarSolid::ArraySlot> >::clear   hkfreelistarray.inl:41
namespace f4m_141f03a20 {
// src: reasoned from the slab allocation fast path
struct hkStackAllocatorAccess : hkLifoAllocator
{
    static inline void* allocateAligned(hkLifoAllocator& stack, int numBytes)
    {
        void* hkLifoAllocator::* const cursor = &hkStackAllocatorAccess::m_cur;
        const int hkLifoAllocator::* const slabSize = &hkStackAllocatorAccess::m_slabSize;
        void* hkLifoAllocator::* const end = &hkStackAllocatorAccess::m_end;
        void* (hkLifoAllocator::* const allocateSlab)(int) =
            &hkStackAllocatorAccess::allocateFromNewSlab;

        const int alignedBytes = (numBytes + 127) & ~127;
        void* buffer = stack.*cursor;
        void* next = static_cast<char*>(buffer) + alignedBytes;
        if (alignedBytes <= stack.*slabSize && next <= stack.*end)
        {
            stack.*cursor = next;
        }
        else
        {
            buffer = (stack.*allocateSlab)(alignedBytes);
        }
        return buffer;
    }
};

// src: PC_PDB_2019 (local storage layout and destructor signature)
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline void initialize(int capacity)
    {
        m_initialCapacity = capacity;
        T* buffer = capacity ? static_cast<T*>(hkStackAllocatorAccess::allocateAligned(
                                   hkMemoryRouter::getInstance().stack(),
                                   capacity * static_cast<int>(sizeof(T))))
                             : 0;
        this->m_data = buffer;
        m_localMemory = buffer;
        this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

private:
    T* m_localMemory;
    int m_initialCapacity;
};

template <typename Array>
struct hkBitFieldStorage
{
    ~hkBitFieldStorage();

    Array m_words;
    int m_numBits;
};

// src: PC_PDB_2019 (nested slot and handle types)
class hkcdPlanarSolid
{
public:
    struct ArrayIdDiscriminant;

    struct ArraySlot
    {
        unsigned int m_nodeId;
        unsigned int m_flags;
    };
};

// src: reasoned from the free-list link and array element stride
template <typename T>
struct hkFreeListArrayElement
{
    union
    {
        T m_value;
        int m_next;
    };
};

template <typename T>
struct hkDefaultFreeListArrayOperations;

// src: PC_PDB_2019 0x141f03a20
template <typename T, typename Id, int Growth, typename Operations>
struct hkFreeListArray
{
public:
    void clear();

    hkArray<hkFreeListArrayElement<T>, hkContainerHeapAllocator> m_elements;
    int m_firstFree;
};

template <>
void hkFreeListArray<hkcdPlanarSolid::ArraySlot,
                     hkHandle<unsigned int, 0xffffffffu, hkcdPlanarSolid::ArrayIdDiscriminant>,
                     128, hkDefaultFreeListArrayOperations<hkcdPlanarSolid::ArraySlot> >::clear()
{
    const int numBits = m_elements.getSize();
    typedef hkBitFieldStorage<hkLocalArray<unsigned int> > BitField;
    std::aligned_storage<sizeof(BitField), __alignof(BitField)>::type storage;
    BitField& isElementFree = *::new (&storage) BitField;
    const int numWords = (numBits + 31) >> 5;
    isElementFree.m_words.initialize(numWords);
    isElementFree.m_numBits = numBits;
    unsigned int* words = isElementFree.m_words.begin();
    if (isElementFree.m_words.getCapacity() < numWords)
    {
        isElementFree.m_words.reserve(numWords);
        words = isElementFree.m_words.begin();
    }
    isElementFree.m_words.setSizeUnchecked(numWords);
    if (numWords - 1 >= 0)
    {
        hkString::memSet4(words, 0, numWords);
        words = isElementFree.m_words.begin();
    }

    while (m_firstFree != -1)
    {
        const hkLong index = m_firstFree;
        const int bit = static_cast<int>(index) & 31;
        words[index >> 5] |= 1u << bit;
        m_firstFree = m_elements[m_firstFree].m_next;
        if (m_firstFree != -1)
            words = isElementFree.m_words.begin();
    }

    m_elements.setSizeUnchecked(0);
    isElementFree.~BitField();
}
}   // namespace f4m_141f03a20

// @f4 0x141f03b60
// hkArray<hkFreeListArrayElement<hkcdPlanarSolid::ArraySlot>,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141f03b70 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f03b70)

struct hkMemoryAllocator_141f03b70 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141f03b70 {
    uint64_t f;
};

template <typename T>
struct hkArray_141f03b70 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f03b70*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f03b70<Elem_141f03b70>;
}   // namespace f4m_141f03b70

// @f4 0x141f03bc0
// hkArray<hkHandle<unsigned int,0,hkcdConvexCellsCollection::CellIdDiscriminant>,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141f03bd0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f03bd0)

struct hkMemoryAllocator_141f03bd0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141f03bd0 {
    uint32_t f;
};

template <typename T>
struct hkArray_141f03bd0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f03bd0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f03bd0<Elem_141f03bd0>;
}   // namespace f4m_141f03bd0

// @f4 0x141f03c20
// hkArray<hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141f03c30 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f03c30)

struct hkMemoryAllocator_141f03c30 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141f03c30 {
    uint32_t f;
};

template <typename T>
struct hkArray_141f03c30 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f03c30*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f03c30<Elem_141f03c30>;
}   // namespace f4m_141f03c30

// @f4 0x141f03c80
// hkArray<hkHandle<unsigned int,0,hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141f03c90 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f03c90)

struct hkMemoryAllocator_141f03c90 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141f03c90 {
    uint32_t f;
};

template <typename T>
struct hkArray_141f03c90 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f03c90*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f03c90<Elem_141f03c90>;
}   // namespace f4m_141f03c90

// @f4 0x141f03ce0
// hkArray<hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141f03cf0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f03cf0)

struct hkMemoryAllocator_141f03cf0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141f03cf0 {
    uint32_t f;
};

template <typename T>
struct hkArray_141f03cf0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f03cf0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f03cf0<Elem_141f03cf0>;
}   // namespace f4m_141f03cf0

// @f4 0x141f03d40
// hkArray<hkcdPlanarCsgOperand::GeomSource,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141f03d50 {
// src: PC_PDB_2019 0x141f03d50
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

namespace hkcdPlanarCsgOperand
{
	class GeomSource
	{
	public:
		~GeomSource();

		char m_pad[24];
	};
}

template <typename T, typename A>
class hkArrOuter
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrOuter();
};

// src: PC_PDB_2019 0x141f03d50
template <typename T, typename A>
hkArrOuter<T, A>::~hkArrOuter()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArrOuter<hkcdPlanarCsgOperand::GeomSource, hkContainerHeapAllocator>::~hkArrOuter();
}   // namespace f4m_141f03d50

// @f4 0x141f03dc0
// hkArray<hkcdOperandImpl::SrcPoly,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141f03dd0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f03dd0)

struct hkMemoryAllocator_141f03dd0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141f03dd0 {
    uint64_t f;
};

template <typename T>
struct hkArray_141f03dd0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f03dd0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f03dd0<Elem_141f03dd0>;
}   // namespace f4m_141f03dd0

// @f4 0x141f03e20
// hkArray<hkArray<hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>,hkContainerHeapAllocator>,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141f03e30 {
// src: PC_PDB_2019 0x141572400 (twin 0x141f03e30)

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct hkMemoryAllocator_141f03e30 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct InnerArr_141f03e30 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
    

    ~InnerArr_141f03e30() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f03e30*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArray_141f03e30 {
    InnerArr_141f03e30* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141f03e30();
};

hkArray_141f03e30::~hkArray_141f03e30() {
    InnerArr_141f03e30* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~InnerArr_141f03e30();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator_141f03e30*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
            m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(InnerArr_141f03e30)));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141f03e30

// @f4 0x141f03ee0
// hkArray<hkRefPtr<hkcdPlanarSolid>,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141f03ef0 {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject() const;

    void removeReference() const
    {
        if ((m_memSizeAndRefCount >> 16) & 0xffff)
        {
            long expected;
            long desired;
            do
            {
                expected = m_memSizeAndRefCount;
                desired = (expected & ~0xffff) | ((expected - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, desired, expected) != expected);
            if ((desired & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    mutable long m_memSizeAndRefCount;
};

template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// A reference to any referenced object (it also keeps its class, not used here).
class hkRefVariant : public hkRefPtr<hkReferencedObject>
{
};

namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkcdPlanarSolid : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x141f03ef0
template <>
void hkArray<hkRefPtr<hkcdPlanarSolid>, hkContainerHeapAllocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkRefPtr<hkcdPlanarSolid>));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141f03ef0

// @f4 0x141f03fb0
// hkcdPlanarGeometryPrimitives::Collection<28>::copy   hkcdplanargeometryprimitivescollection.inl:471
namespace f4m_141f03fc0 {
namespace hkcdPlanarGeometryPrimitives
{
template <int N> class Collection : public hkReferencedObject
{
public:
    hkArray<int> m_storage;
    unsigned int m_primaryBitmap;
    unsigned int m_secondaryBitmaps[26];
    unsigned int m_freeBlocks[26][32];
    void copy(const Collection& other);
};

// src: PC_PDB_2019 0x141f03fc0
template <> void Collection<28>::copy(const Collection& other)
{
    m_storage.setSize(0);
    m_storage.append(other.m_storage.begin(), other.m_storage.getSize());
    m_primaryBitmap = other.m_primaryBitmap;
    for (int i = 0; i < 26; ++i)
    {
        m_secondaryBitmaps[i] = other.m_secondaryBitmaps[i];
        for (int j = 0; j < 32; ++j)
            m_freeBlocks[i][j] = other.m_freeBlocks[i][j];
    }
}
}
}   // namespace f4m_141f03fc0

// @f4 0x141f04070
// hkArray<hkRefPtr<hkcdPlanarSolid::ArrayMgr>,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_141f04080 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h,
// Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x1417f2aa0 (the real name: class hkDataObject & hkArray<class hkDataObject,struct hkContainerHeapAllocator>::hkArray_expandOne(void)); 0x1414d7200 (hkArrayUtil::_reserveMore)

class hkDataObjectImpl;

// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObject.h and hkDataObject.inl (the null constructor)
class hkDataObject
{
public:
    hkDataObject() : m_impl(0) {}

    hkDataObjectImpl* m_impl;
};

class hkMemoryAllocator;

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void construct(T* t, int n, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T;
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    T& _expandOne(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::construct(m_data + m_size, 1, hkTrait::TypeIsClass());
    return m_data[m_size++];
}

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    T& hkArray_expandOne();
};

// hkArray<T, Allocator>::expandOne (src: PC_PDB_2019 0x1417f2aa0); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T, typename Allocator>
T& hkArray<T, Allocator>::hkArray_expandOne()
{
    return hkArrayBase<T>::_expandOne(AllocatorType().get(this));
}

template hkDataObject& hkArray<hkDataObject, hkContainerHeapAllocator>::hkArray_expandOne();
}   // namespace f4m_141f04080

// @f4 0x141f040d0
// hkArray<hkRefPtr<hkcdConvexCellsCollection>,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_141f040e0 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h,
// Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x1417f2aa0 (the real name: class hkDataObject & hkArray<class hkDataObject,struct hkContainerHeapAllocator>::hkArray_expandOne_2(void)); 0x1414d7200 (hkArrayUtil::_reserveMore)

class hkDataObjectImpl;

// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObject.h and hkDataObject.inl (the null constructor)
class hkDataObject
{
public:
    hkDataObject() : m_impl(0) {}

    hkDataObjectImpl* m_impl;
};

class hkMemoryAllocator;

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void construct(T* t, int n, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T;
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    T& _expandOne(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::construct(m_data + m_size, 1, hkTrait::TypeIsClass());
    return m_data[m_size++];
}

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    T& hkArray_expandOne_2();
};

// hkArray<T, Allocator>::expandOne (src: PC_PDB_2019 0x1417f2aa0); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T, typename Allocator>
T& hkArray<T, Allocator>::hkArray_expandOne_2()
{
    return hkArrayBase<T>::_expandOne(AllocatorType().get(this));
}

template hkDataObject& hkArray<hkDataObject, hkContainerHeapAllocator>::hkArray_expandOne_2();
}   // namespace f4m_141f040e0

// @f4 0x141f04130
// hkArray<hkRefPtr<hkcdPlanarGeometryPolygonCollection>,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_141f04140 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h,
// Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x1417f2aa0 (the real name: class hkDataObject & hkArray<class hkDataObject,struct hkContainerHeapAllocator>::hkArray_expandOne_3(void)); 0x1414d7200 (hkArrayUtil::_reserveMore)

class hkDataObjectImpl;

// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObject.h and hkDataObject.inl (the null constructor)
class hkDataObject
{
public:
    hkDataObject() : m_impl(0) {}

    hkDataObjectImpl* m_impl;
};

class hkMemoryAllocator;

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void construct(T* t, int n, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T;
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    T& _expandOne(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::construct(m_data + m_size, 1, hkTrait::TypeIsClass());
    return m_data[m_size++];
}

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    T& hkArray_expandOne_3();
};

// hkArray<T, Allocator>::expandOne (src: PC_PDB_2019 0x1417f2aa0); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T, typename Allocator>
T& hkArray<T, Allocator>::hkArray_expandOne_3()
{
    return hkArrayBase<T>::_expandOne(AllocatorType().get(this));
}

template hkDataObject& hkArray<hkDataObject, hkContainerHeapAllocator>::hkArray_expandOne_3();
}   // namespace f4m_141f04140

// @f4 0x141f044f0
// hkcdPlanarGeometryPrimitives::CollectionManager<hkcdPlanarSolid::ArrayMgr>::getUnusedCollection   hkcdplanargeometryprimitivescollectionmanager.inl:23
namespace f4m_141f04500 {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall
EnterCriticalSection(_RTL_CRITICAL_SECTION *);
extern "C" __declspec(dllimport) void __stdcall
LeaveCriticalSection(_RTL_CRITICAL_SECTION *);

class hkCriticalSection {
  __declspec(align(8)) char m_section[40];

public:
  void enter() {
    EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_section));
  }
  void leave() {
    LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_section));
  }
};
namespace hkcdPlanarGeometryPrimitives {
template <int BlockSize> class Collection : public hkReferencedObject {
public:
  hkArray<int> m_storage;
  unsigned m_primaryBitmap, m_secondaryBitmaps[26], m_freeBlocks[26][32];
  void clear();
};
template <class T> class CollectionManager : public hkReferencedObject {
public:
  int m_maxSize, m_lastReturnedCollectionId;
  hkArray<hkRefPtr<T>> m_collectionsArray;
  hkCriticalSection m_criticalSection;
  void getUnusedCollection(hkRefPtr<T> &);
};
} // namespace hkcdPlanarGeometryPrimitives
class hkcdPlanarSolid {
public:
  struct ArraySlot {
    unsigned m_offset, m_size;
  };
  struct SlotFreeList {
    hkArray<ArraySlot> m_elements;
    int m_firstFree;
    SlotFreeList() : m_firstFree(-1) {}
  };
  struct ArrayMgr : hkcdPlanarGeometryPrimitives::Collection<28> {
    SlotFreeList m_arrays;
    virtual ~ArrayMgr();
  };
};
namespace hkcdPlanarGeometryPrimitives {
// src: PC_PDB_2019 0x141f04500
template <>
void CollectionManager<hkcdPlanarSolid::ArrayMgr>::getUnusedCollection(
    hkRefPtr<hkcdPlanarSolid::ArrayMgr> &collection) {
  typedef hkcdPlanarSolid::ArrayMgr ArrayMgr;
  m_criticalSection.enter();
  if (m_lastReturnedCollectionId >= 0) {
    int count = 0;
    const int n = m_collectionsArray.getSize();
    while (m_collectionsArray[m_lastReturnedCollectionId]->getReferenceCount() >
               1 &&
           count < n) {
      ++count;
      ++m_lastReturnedCollectionId;
      if (m_lastReturnedCollectionId >= n - 1)
        m_lastReturnedCollectionId = 0;
    }
  }
  if (m_lastReturnedCollectionId < 0 ||
      m_collectionsArray[m_lastReturnedCollectionId]->getReferenceCount() > 1) {
    if (m_collectionsArray.getSize() > m_maxSize) {
      ArrayMgr *fresh = new ArrayMgr;
      if (fresh)
        fresh->clear();
      collection.setAndDontIncrementRefCount(fresh);
      m_criticalSection.leave();
      return;
    }
    m_collectionsArray.expandOne();
    m_lastReturnedCollectionId = m_collectionsArray.getSize() - 1;
    ArrayMgr *fresh = new ArrayMgr;
    if (fresh)
      fresh->clear();
    m_collectionsArray[m_lastReturnedCollectionId].setAndDontIncrementRefCount(
        fresh);
  }
  collection = m_collectionsArray[m_lastReturnedCollectionId];
  m_criticalSection.leave();
  collection->clear();
}
} // namespace hkcdPlanarGeometryPrimitives
}   // namespace f4m_141f04500

// @f4 0x141f04b00
// hkcdPlanarGeometryPrimitives::CollectionManager<hkcdPlanarGeometryPolygonCollection>::getUnusedCollection   hkcdplanargeometryprimitivescollectionmanager.inl:23
#pragma push_macro("NOMINMAX")
#pragma push_macro("WIN32_LEAN_AND_MEAN")
namespace f4m_141f04b10 {
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX

namespace hkcdPlanarGeometryPrimitives
{
template <int NumIdBits>
class Collection : public hkReferencedObject
{
public:
    void clear();

private:
    enum { NumFreeBlockClasses = NumIdBits - 2, NumFreeBlockBins = 32 };
    hkArray<hkUint32, hkContainerHeapAllocator> m_storage;
    hkUint32 m_freeBlockClassMask;
    hkUint32 m_freeBlockBinMasks[NumFreeBlockClasses];
    hkUint32 m_freeBlockLists[NumFreeBlockClasses][NumFreeBlockBins];
};

template <class T>
class CollectionManager : public hkReferencedObject
{
public:
    void getUnusedCollection(hkRefPtr<T>& collectionOut);

private:
    int m_maxCollections;
    int m_nextCollection;
    hkArray<hkRefPtr<T>, hkContainerHeapAllocator> m_collections;
    CRITICAL_SECTION m_lock;
};
} // namespace hkcdPlanarGeometryPrimitives

class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<28>
{
};

static_assert(sizeof(hkcdPlanarGeometryPolygonCollection) == 0xd90, "Polygon collection layout");

// Default constructor entry point for storage from the Havok heap.
hkcdPlanarGeometryPolygonCollection* hkcdPlanarGeometryPolygonCollection_ctor(hkcdPlanarGeometryPolygonCollection* storage);

namespace
{
inline hkcdPlanarGeometryPolygonCollection* createPolygonCollection()
{
    typedef hkcdPlanarGeometryPolygonCollection PolygonCollection;
    PolygonCollection* storage =
        static_cast<PolygonCollection*>(PolygonCollection::operator new(sizeof(PolygonCollection)));
    return storage ? hkcdPlanarGeometryPolygonCollection_ctor(storage) : 0;
}
} // namespace

namespace hkcdPlanarGeometryPrimitives
{
// src: PC_PDB_2019 0x141f04b10
template <>
void CollectionManager<hkcdPlanarGeometryPolygonCollection>::getUnusedCollection(
    hkRefPtr<hkcdPlanarGeometryPolygonCollection>& collectionOut)
{
    typedef hkcdPlanarGeometryPolygonCollection PolygonCollection;

    EnterCriticalSection(&m_lock);
    hkLong currentIndex = m_nextCollection;
    if (static_cast<int>(currentIndex) >= 0) {
        const int count = m_collections.getSize();
        for (int visited = 0;
             m_collections[static_cast<int>(currentIndex)]->getReferenceCount() > 1 && visited < count;) {
            const int next = static_cast<int>(currentIndex) + 1;
            ++visited;
            m_nextCollection = next >= count - 1 ? 0 : next;
            currentIndex = m_nextCollection;
        }
    }

    if (m_nextCollection < 0 || m_collections[m_nextCollection]->getReferenceCount() > 1) {
        if (m_collections.getSize() > m_maxCollections) {
            collectionOut.setAndDontIncrementRefCount(createPolygonCollection());
            LeaveCriticalSection(&m_lock);
            return;
        }

        m_collections.expandOne();
        m_nextCollection = m_collections.getSize() - 1;
        m_collections[m_nextCollection].setAndDontIncrementRefCount(createPolygonCollection());
    }

    collectionOut = m_collections[m_nextCollection];
    LeaveCriticalSection(&m_lock);
    collectionOut->clear();
}
} // namespace hkcdPlanarGeometryPrimitives
}   // namespace f4m_141f04b10
#pragma pop_macro("NOMINMAX")
#pragma pop_macro("WIN32_LEAN_AND_MEAN")

// @f4 0x141f04de0
// hkcdOperandImpl::SrcPoly::less   hkcdplanarcsgoperand.cpp:65
namespace f4m_141f04df0 {
struct Entry_141f04df0 { unsigned char unknown[4]; unsigned key; };

bool hkcdOperandImpl_SrcPoly_less(const Entry_141f04df0* left, const Entry_141f04df0* right)
{
    return left->key < right->key;
}
}   // namespace f4m_141f04df0

// @f4 0x141f04df0
// hkArray<hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141f04e00 {
// src: PC_PDB_2019 0x141f04e00
class hkMemoryAllocator;
struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

class hkcdPlanarGeometryPolygonCollection { public: struct PolygonIdDiscriminant; };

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
void hkArray<hkHandle<unsigned int, 0u, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator>::pushBack(const hkHandle<unsigned int, 0u, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>& item)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkHandle<unsigned int, 0u, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>));
    }
    std::copy_n(&item, 1, m_data + m_size);
    ++m_size;
}
}   // namespace f4m_141f04e00

// @f4 0x141f04e40
// hkArray<hkcdPlanarCsgOperand::GeomSource,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141f04e50 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    void addReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = *(long*)&m_referenceCount;
                updated = (((expected + 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange((long*)&m_referenceCount, updated, expected) != expected);
        }
    }

    uint16_t m_referenceCount;      // 0x08
    uint16_t m_memSizeAndFlags;     // 0x0a
};

class hkcdPlanarGeometry : public hkReferencedObject {};

template <class T>
struct hkRefPtr
{
    hkRefPtr() : m_pntr(0) {}
    hkRefPtr(const hkRefPtr& o)
    {
        if (o.m_pntr)
            o.m_pntr->addReference();
        m_pntr = o.m_pntr;
    }
    T* m_pntr;
};

struct hkcdPlanarCsgOperand
{
    struct GeomSource
    {
        hkRefPtr<hkcdPlanarGeometry> m_geometry;
        int m_materialOffset;
        int m_numMaterialIds;
        unsigned int m_flipPolygons;
    };
};

template <class T, class A>
class hkArray
{
public:
    void pushBack(const T& e);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141f04e50
template <>
void hkArray<hkcdPlanarCsgOperand::GeomSource, hkContainerHeapAllocator>::pushBack(const hkcdPlanarCsgOperand::GeomSource& e)
{
    if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(hkcdPlanarCsgOperand::GeomSource));
    ::new (&m_data[m_size]) hkcdPlanarCsgOperand::GeomSource(e);
    ++m_size;
}
}   // namespace f4m_141f04e50

// @f4 0x141f04ee0
// hkcdPlanarCsgOperand::removeGeometrySources   hkcdplanarcsgoperand.inl:118
namespace f4m_141f04ef0 {
class MemoryAllocator_141f04ef0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

struct Object_141f04ef0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct Container_141f04ef0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* data;             
    uint32_t size;          
    uint32_t capacity;      
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

void hkcdPlanarCsgOperand_GeomSource_dtor(Object_141f04ef0* entry);

static inline MemoryAllocator_141f04ef0* Allocator_141f04ef0()
{
    return reinterpret_cast<MemoryAllocator_141f04ef0*>(hkContainerHeapAllocator_s_alloc);
}

void hkcdPlanarCsgOperand_removeGeometrySources(Container_141f04ef0* container)
{
    Object_141f04ef0* entries = (Object_141f04ef0*)container->data;
    for (int index = (int)container->size - 1; index >= 0; --index) {
        Object_141f04ef0& entry = entries[index];
        hkcdPlanarCsgOperand_GeomSource_dtor(&entry);
    }
    uint32_t capacity = container->capacity;
    container->size = 0;
    if ((int)capacity >= 0)
        Allocator_141f04ef0()->unk20(container->data, ((capacity & 0x3fffffff) * 3) * 8);
    container->data = 0;
    container->capacity = 0x80000000;
}
}   // namespace f4m_141f04ef0

// @f4 0x141f05120
// hkRefPtr<hkcdPlanarSolid::ArrayMgr>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_141f05130 {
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

struct Obj_141f05130 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x141f05130
template <>
void hkRefPtr<Obj_141f05130>::setAndDontIncrementRefCount(Obj_141f05130* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141f05130

// @f4 0x141f05190
// hkRefPtr<hkcdConvexCellsCollection>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_141f051a0 {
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

struct Obj_141f051a0 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x141f051a0
template <>
void hkRefPtr<Obj_141f051a0>::setAndDontIncrementRefCount(Obj_141f051a0* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141f051a0

// @f4 0x141f05200
// hkRefPtr<hkcdConvexCellsTree3D>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_141f05210 {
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

struct Obj_141f05210 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x141f05210
template <>
void hkRefPtr<Obj_141f05210>::setAndDontIncrementRefCount(Obj_141f05210* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141f05210

// @f4 0x141f05270
// hkRefPtr<hkcdPlanarCsgOperand>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_141f05280 {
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

struct Obj_141f05280 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x141f05280
template <>
void hkRefPtr<Obj_141f05280>::setAndDontIncrementRefCount(Obj_141f05280* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141f05280

// @f4 0x141f052e0
// hkRefPtr<hkcdPlanarGeometry>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_141f052f0 {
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

struct Obj_141f052f0 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x141f052f0
template <>
void hkRefPtr<Obj_141f052f0>::setAndDontIncrementRefCount(Obj_141f052f0* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141f052f0

// @f4 0x141f05350
// hkRefPtr<hkcdPlanarGeometryPolygonCollection>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_141f05360 {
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

struct Obj_141f05360 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x141f05360
template <>
void hkRefPtr<Obj_141f05360>::setAndDontIncrementRefCount(Obj_141f05360* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141f05360

// @f4 0x141f053c0
// hkRefPtr<hkcdPlanarSolid>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_141f053d0 {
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

struct Obj_141f053d0 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x141f053d0
template <>
void hkRefPtr<Obj_141f053d0>::setAndDontIncrementRefCount(Obj_141f053d0* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141f053d0

// @f4 0x141f05430
// hkcdPlanarCsgOperand::setDanglingGeometry   hkcdplanarcsgoperand.inl:46
namespace f4m_141f05440 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline void operator=(T* e)
    {
        if (e)
        {
            e->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = e;
    }

    T* m_pntr;
};

class hkcdPlanarGeometry : public hkReferencedObject
{
};

class hkcdPlanarCsgOperand : public hkReferencedObject
{
public:
    void setDanglingGeometry(hkcdPlanarGeometry* geom);

    uint64_t unk010;
    hkRefPtr<hkcdPlanarGeometry> m_danglingGeometry;
};

// src: PC_PDB_2019 0x141f05440
void hkcdPlanarCsgOperand::setDanglingGeometry(hkcdPlanarGeometry* geom)
{
    m_danglingGeometry = geom;
}
}   // namespace f4m_141f05440

// @f4 0x141f054c0
// hkcdPlanarCsgOperand::setGeometry   hkcdplanarcsgoperand.inl:27
namespace f4m_141f054d0 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline void operator=(T* e)
    {
        if (e)
        {
            e->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = e;
    }

    T* m_pntr;
};

class hkcdPlanarGeometry : public hkReferencedObject
{
};

class hkcdPlanarCsgOperand : public hkReferencedObject
{
public:
    void setGeometry(hkcdPlanarGeometry* geom);


    hkRefPtr<hkcdPlanarGeometry> m_geometry;
};

// src: PC_PDB_2019 0x141f054d0
void hkcdPlanarCsgOperand::setGeometry(hkcdPlanarGeometry* geom)
{
    m_geometry = geom;
}
}   // namespace f4m_141f054d0

// @f4 0x141f05570
// hkcdPlanarCsgOperand::setRegions   hkcdplanarcsgoperand.inl:89
namespace f4m_141f05580 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline void operator=(T* e)
    {
        if (e)
        {
            e->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = e;
    }

    T* m_pntr;
};

class hkcdConvexCellsTree3D : public hkReferencedObject
{
};

class hkcdPlanarCsgOperand : public hkReferencedObject
{
public:
    void setRegions(hkcdConvexCellsTree3D* regions);

    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    hkRefPtr<hkcdConvexCellsTree3D> m_regions;
};

// src: PC_PDB_2019 0x141f05580
void hkcdPlanarCsgOperand::setRegions(hkcdConvexCellsTree3D* regions)
{
    m_regions = regions;
}
}   // namespace f4m_141f05580

// @f4 0x141f05600
// hkArray<hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_141f05610 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141f05610 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem_141f05610 {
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

// src: PC_PDB_2019 0x141f05610
template <>
void hkArray<Elem_141f05610, Alloc_141f05610>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141f05610::get(), this, newCap, static_cast<int>(sizeof(Elem_141f05610)));
    }
    m_size = n;
}
}   // namespace f4m_141f05610

// @f4 0x141f05660
// hkArray<hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_141f05670 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141f05670 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem_141f05670 {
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

// src: PC_PDB_2019 0x141f05670
template <>
void hkArray<Elem_141f05670, Alloc_141f05670>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141f05670::get(), this, newCap, static_cast<int>(sizeof(Elem_141f05670)));
    }
    m_size = n;
}
}   // namespace f4m_141f05670

// @f4 0x141f056c0
// hkArray<hkcdOperandImpl::SrcPoly,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_141f056d0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141f056d0 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem_141f056d0 {
    uint8_t unk00[8];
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

// src: PC_PDB_2019 0x141f056d0
template <>
void hkArray<Elem_141f056d0, Alloc_141f056d0>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141f056d0::get(), this, newCap, static_cast<int>(sizeof(Elem_141f056d0)));
    }
    m_size = n;
}
}   // namespace f4m_141f056d0

// @f4 0x141f05820
// hkArray<hkRefPtr<hkcdPlanarSolid>,hkContainerHeapAllocator>::setSize   hkarray.h:349
namespace f4m_141f05830 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkPlacementNewArg;
inline void* operator new(size_t, hkPlacementNewArg* p) throw() { return p; }
inline void operator delete(void*, hkPlacementNewArg*) throw() {}

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template<typename T>
    T* _bufAlloc(int& reqNumInOut)
    {
        const int SIZE_ELEM = sizeof(T);
        int n = reqNumInOut * SIZE_ELEM;
        void* p = bufAlloc(n);
        reqNumInOut = n / SIZE_ELEM;
        return static_cast<T*>(p);
    }
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator hkContainerHeapAllocator_s_alloc;
};

struct hkContainerTempAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return hkContainerTempAllocator_s_alloc; }

    // hkContainerTempAllocator::s_alloc
    static Allocator hkContainerTempAllocator_s_alloc;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elemSize);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elemSize);
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(0) {}

    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
        {
            rp.m_pntr->addReference();
        }
        m_pntr = rp.m_pntr;
    }

    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    __forceinline void operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
        {
            rp.m_pntr->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }

    T* m_pntr;
};

class hkcdPlanarSolid : public hkReferencedObject
{
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }

    // (Havok declares these HK_FORCE_INLINE.)
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            t[i].~T();
    }

    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            new (reinterpret_cast<hkPlacementNewArg*>(t + i)) T(tcopy);
    }

    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
            new (reinterpret_cast<hkPlacementNewArg*>(t + i)) T;
    }

    __forceinline hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            const int cap2 = 2 * capacity;
            const int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
        return HK_SUCCESS;
    }

    __forceinline void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        destruct(m_data + n, m_size - n);
        constructWithCopy(m_data + m_size, n - m_size, fill);
        m_size = n;
    }

    __forceinline void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        destruct(m_data + n, m_size - n);
        construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline hkArray() {}

    __forceinline hkArray(const hkArray& a) : hkArrayBase<T>()
    {
        int n = a.getSize();
        const int size = n;
        T* p = n ? Allocator::get(this).template _bufAlloc<T>(n) : 0;
        this->m_data = p;
        this->m_size = size;
        this->m_capacityAndFlags = n ? n : int(hkArrayBase<T>::DONT_DEALLOCATE_FLAG);
        hkArrayBase<T>::copy(p, a.m_data, size);
    }

    __forceinline ~hkArray() { releaseMemory(); }

    __forceinline void releaseMemory()
    {
        this->m_size = 0;
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get(this).bufFree(this->m_data, this->getCapacity() * int(sizeof(T)));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    // Resizes to n: releases the dropped references, fills new slots with copies of fill.
    // src: PC_PDB_2019 0x141f05830
    void setSize(int n, const T& fill)
    {
        this->_setSize(Allocator::get(this), n, fill);
    }
};

template void hkArray<hkRefPtr<hkcdPlanarSolid>, hkContainerHeapAllocator>::setSize(int n, const hkRefPtr<hkcdPlanarSolid>& fill);
}   // namespace f4m_141f05830

// @f4 0x141f05990
// hkcdPlanarCsgOperand::setSolid   hkcdplanarcsgoperand.inl:68
namespace f4m_141f059a0 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline void operator=(T* e)
    {
        if (e)
        {
            e->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = e;
    }

    T* m_pntr;
};

class hkcdPlanarSolid : public hkReferencedObject
{
};

class hkcdPlanarCsgOperand : public hkReferencedObject
{
public:
    void setSolid(hkcdPlanarSolid* solid);

    uint64_t unk010;
    uint64_t unk018;
    hkRefPtr<hkcdPlanarSolid> m_solid;
};

// src: PC_PDB_2019 0x141f059a0
void hkcdPlanarCsgOperand::setSolid(hkcdPlanarSolid* solid)
{
    m_solid = solid;
}
}   // namespace f4m_141f059a0
