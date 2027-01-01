// The inline functions and templates of headers that the original's compiler wrote out for PackageDataCustom.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) IProcedureTreeVisitor;
class __declspec(dllexport) TESCustomPackageData;
class __declspec(dllexport) BGSProcedureBase;
class __declspec(dllexport) BGSProcedureFollowTo;

#include "bscore/bstarray.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aiprocess.h"
#include "shared/ai/bgsnamedpackagedata.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgsprocedurefollow.h"
#include "shared/ai/iproceduretreeitem.h"
#include "shared/ai/packagedatacustom.h"

template BSTArray<BGSPackageDataNameMap::NameMapData, BSTArrayHeapAllocator>::BSTArray();
template BSTSmartPointer<BGSPackageDataNameMap, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTArray<BGSPackageDataNameMap::NameMapData, BSTArrayHeapAllocator>::~BSTArray();
template BSTSmartPointer<BGSPackageDataNameMap, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<BGSPackageDataNameMap, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BGSPackageDataNameMap, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<BGSPackageDataNameMap, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BGSPackageDataNameMap, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BGSPackageDataNameMap, ::BSTSmartPointerIntrusiveRefCount>::operator=(BGSPackageDataNameMap *);
template bool BSTSmartPointer<BGSPackageDataNameMap, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template BGSPackageDataNameMap * BSTSmartPointer<BGSPackageDataNameMap, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template BGSPackageDataNameMap & BSTSmartPointer<BGSPackageDataNameMap, ::BSTSmartPointerIntrusiveRefCount>::operator*() const;
template BGSPackageDataNameMap * BSTSmartPointerIntrusiveRefCount<BGSPackageDataNameMap>::Acquire(BGSPackageDataNameMap *);
template void BSTSmartPointerIntrusiveRefCount<BGSPackageDataNameMap>::Release(BGSPackageDataNameMap *);
