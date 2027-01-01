#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f22a70
// hkcdPlanarGeometryPlanesCollection::hkcdPlanarGeometryPlanesCollection   hkcdplanargeometryplanescollection.cpp:83
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f22a80 {
// src: PC_PDB_2019 0x141f22a80
// src: Havok 2014.1 SDK Geometry/Collide/DataStructures/Planar/Memory/hkcdPlanarGeometryPlanesCollection.h:20-165 (class layout),
// Primitives/hkcdPlanarGeometryPrimitives.inl:207-250 (Plane::computeApproxEquation, HK_FORCE_INLINE; from the shared prelude).
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

class hkCriticalSection
{
public:
    __forceinline void* __cdecl operator new(hk_size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes)); }
    hkCriticalSection(int spinCount);
    char m_section[40];
};

class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
public:
    typedef hkcdPlanarGeometryPrimitives::Plane Plane;
    hkcdPlanarGeometryPlanesCollection(hkFinishLoadedObjectFlag flag);
    virtual ~hkcdPlanarGeometryPlanesCollection();

    hkVector4f m_offsetAndScale;
    hkArray<Plane,hkContainerHeapAllocator> m_planes;
    void* m_cache;
    hkCriticalSection* m_criticalAccess;
};

hkcdPlanarGeometryPlanesCollection::hkcdPlanarGeometryPlanesCollection(hkFinishLoadedObjectFlag flag)
:   hkReferencedObject(flag)
,   m_planes(flag)
{
    m_cache = 0;
    m_criticalAccess = 0;
    if (flag.m_finishing)
    {
        m_criticalAccess = new hkCriticalSection(0);
        for (int i = m_planes.getSize() - 1; i >= 0; i--)
        {
            m_planes[i].computeApproxEquation();
        }
    }
}
}   // namespace f4m_141f22a80
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f248d0
// hkcdPlanarGeometryPlanesCollection::createBoundaryPlanes   hkcdplanargeometryplanescollection.cpp:110
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f248e0 {
// src: PC_PDB_2019 0x141f248e0
// src: Havok 2014.1 SDK (hk2014_1_0_r1), Source/Geometry/Collide/DataStructures/Planar/Memory/hkcdPlanarGeometryPlanesCollection.h
// (class declaration; the SDK ships no body for createBoundaryPlanes). The body is the six world boundary planes, each set
// through Plane::setExactEquation (Primitives/hkcdPlanarGeometryPrimitives.inl, in the shared hkPlanarPrelude.h).
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
public:
    typedef hkcdPlanarGeometryPrimitives::Plane Plane;

    enum Bounds
    {
        BOUND_POS_X = 0,
        BOUND_NEG_X = 1,
        BOUND_POS_Y = 2,
        BOUND_NEG_Y = 3,
        BOUND_POS_Z = 4,
        BOUND_NEG_Z = 5,
        NUM_BOUNDS = 6,
    };

    virtual ~hkcdPlanarGeometryPlanesCollection();

protected:
    void createBoundaryPlanes();

protected:
    hkVector4f m_offsetAndScale;
    hkArray<Plane> m_planes;
    void* m_cache;
    hkCriticalSection* m_criticalAccess;
};

void hkcdPlanarGeometryPlanesCollection::createBoundaryPlanes()
{
    const int iMax = (1 << 23) - 1;
    hkInt64Vector4 iNrm;
    hkSimdInt<128> iOffset;

    m_planes.setSize(NUM_BOUNDS);

    iNrm.set(1, 0, 0, 0);   iOffset.setFromInt32(-iMax);  m_planes[BOUND_POS_X].setExactEquation(iNrm, iOffset, true);
    iNrm.set(-1, 0, 0, 0);  iOffset.setFromInt32(0);      m_planes[BOUND_NEG_X].setExactEquation(iNrm, iOffset, true);
    iNrm.set(0, 1, 0, 0);   iOffset.setFromInt32(-iMax);  m_planes[BOUND_POS_Y].setExactEquation(iNrm, iOffset, true);
    iNrm.set(0, -1, 0, 0);  iOffset.setFromInt32(0);      m_planes[BOUND_NEG_Y].setExactEquation(iNrm, iOffset, true);
    iNrm.set(0, 0, 1, 0);   iOffset.setFromInt32(-iMax);  m_planes[BOUND_POS_Z].setExactEquation(iNrm, iOffset, true);
    iNrm.set(0, 0, -1, 0);  iOffset.setFromInt32(0);      m_planes[BOUND_NEG_Z].setExactEquation(iNrm, iOffset, true);
}
}   // namespace f4m_141f248e0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
