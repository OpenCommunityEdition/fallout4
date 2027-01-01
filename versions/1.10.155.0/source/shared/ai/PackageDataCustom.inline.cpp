// The inline functions and templates of headers that the original's compiler wrote out for PackageDataCustom.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) IProcedureTreeVisitor;
class __declspec(dllexport) TESCustomPackageData;
class __declspec(dllexport) BGSProcedureBase;
class __declspec(dllexport) BGSProcedureFollowTo;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aiprocess.h"
#include "shared/ai/bgsnamedpackagedata.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgsprocedurefollow.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/ai/iaitarget.h"
#include "shared/ai/ipackagedata.h"
#include "shared/ai/iproceduretreeitem.h"
#include "shared/ai/packagedatacustom.h"
#include "shared/ai/packagelocation.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/misc/lipsynchanimdb.h"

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
template void BGSPackageDataBasicTemplate<IPackageData, float, kPackageDataFloatTypeName, &fPackageDataFloatDefault>::SetData(float);
template void BGSPackageDataPointerTemplate<IPackageDataAIWorldLocationHandle, PackageLocation, kPackageDataLocationTypeName>::SetData(PackageLocation *);
