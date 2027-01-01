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
