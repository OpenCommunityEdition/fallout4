// The inline functions and templates of headers that the original's compiler wrote out for NavMeshInfo.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSNavmesh;
struct __declspec(dllexport) BSNavmeshTriangle;
class __declspec(dllexport) BSNavmeshInfo;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bsnavmeshedgeextrainfo.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "bspathfinding/bsnavmeshtriangle.h"
#include "bspathfinding/bspathingcell.h"
#include "bspathfinding/bspathingdoor.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/misc/lipsynchanimdb.h"

// A constructor that is a template, used for an object of the same type, cannot be named in an explicit instantiation.
template <class Object>
Object EmitCopy(const Object &aOther) {
    return aOther;
}

template BSTSmartPointer<BSPathingDoor const, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> EmitCopy<BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>>(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> &);
template bool BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>::operator==<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template unsigned int AddUnique<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>(BSTArray<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator> &, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount> const &);
template void BSTArray<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::ConstructItems<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount> const &>(unsigned int, unsigned int, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int Find<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, ArrayEqualFunctor<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>>, BSScrapArrayAllocator, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>>(BSTArray<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator> const &, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount> const &, unsigned int, ArrayEqualFunctor<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>> const &);
template unsigned int Find<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>>(BSTArray<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator> const &, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScrapArray<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>>::BSScrapArray();
template BSTArray<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::BSTArray();
template BSTSmartPointer<BSPathingDoor const, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSPathingDoor *);
template bool BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount>::operator==(BSPathingCell const *) const;
template BSNavmeshEdgeExtraInfo const & BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount> const & BSTArray<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSPathingDoor * BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template bool ArrayEqualFunctor<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>>::operator()(BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount> const &, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template unsigned int BSTArray<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::Add(BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int BSTArray<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::AddUninitialized();
template bool BSTArray<unsigned int, BSScrapArrayAllocator>::Insert(unsigned int, unsigned int const &);
template bool BSTArray<unsigned int, BSScrapArrayAllocator>::InsertUninitialized(unsigned int);
template void BSTSmartPointerIntrusiveRefCount<BSPathingDoor const>::Release(BSPathingDoor const *);
