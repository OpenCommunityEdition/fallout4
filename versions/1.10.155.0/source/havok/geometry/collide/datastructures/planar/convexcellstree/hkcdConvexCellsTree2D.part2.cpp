#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x142037360
// hkcdConvexCellsTree2D::hkcdConvexCellsTree2D   hkcdconvexcellstree2d.cpp:31
namespace f4m_142037370 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void removeReference()
    {
        if (m_memSizeAndFlags)
        {
            long* refAndSize = (long*)&m_referenceCount;
            long expected;
            long updated;
            do
            {
                expected = *refAndSize;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange(refAndSize, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }
    short m_referenceCount;
    unsigned short m_memSizeAndFlags;
};

template <class T>
class hkRefPtr
{
public:
    void setAndDontIncrementRefCount(T* p)
    {
        if (m_pntr && m_pntr != p)
            m_pntr->removeReference();
        m_pntr = p;
    }
    T* m_pntr;
};

template <class T, int N, class D>
struct hkHandle { T m_value; };

class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject {};
class hkcdPlanarEntityDebugger;

class hkcdPlanarEntity : public hkReferencedObject
{
public:
    hkcdPlanarEntityDebugger* m_debugger;       // 0x10
};

class hkcdPlanarGeometryPolygonCollection
{
public:
    struct Polygon {};
    struct PolygonIdDiscriminant {};
};

class hkcdPlanarGeometry : public hkcdPlanarEntity
{
public:
    hkcdPlanarGeometry(hkcdPlanarGeometryPlanesCollection* planes, int a, hkcdPlanarEntityDebugger* dbg);
    void setPlanesCollection(hkcdPlanarGeometryPlanesCollection* planes, const int* __restrict p);

    void* operator new(size_t nbytes)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(0x30);
    }

    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;      // 0x18
    char pad20[0x30 - 0x20];
};

template <class Cell, class CellId, class Collection>
class hkcdConvexCellsTree : public hkcdPlanarEntity
{
public:
    hkcdConvexCellsTree(hkcdPlanarGeometry* geom);

    hkRefPtr<Collection> m_cells;       // 0x18
    hkRefPtr<hkcdPlanarGeometry> m_mesh;    // 0x20
};

typedef hkHandle<unsigned int, 268435455, struct hkcdPlanarGeometryPrimitives_PlaneIdDiscriminant> PlaneHandle;

class hkcdConvexCellsTree2D : public hkcdConvexCellsTree<hkcdPlanarGeometryPolygonCollection::Polygon, hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkcdPlanarGeometry>
{
public:
    hkcdConvexCellsTree2D(hkcdPlanarGeometry* geom, PlaneHandle supportPlaneId);

    virtual ~hkcdConvexCellsTree2D() throw();

    PlaneHandle m_supportPlaneId;       // 0x28
};

// src: PC_PDB_2019 0x142037370
hkcdConvexCellsTree2D::hkcdConvexCellsTree2D(hkcdPlanarGeometry* geom, PlaneHandle supportPlaneId)
    : hkcdConvexCellsTree(geom), m_supportPlaneId(supportPlaneId)
{
    hkcdPlanarGeometry* g = new hkcdPlanarGeometry(0, 0, 0);
    hkcdPlanarGeometry* old = m_cells.m_pntr;
    if (old && old != g)
        old->removeReference();
    m_cells.m_pntr = g;
    g->setPlanesCollection(geom->m_planes.m_pntr, 0);
}
}   // namespace f4m_142037370

