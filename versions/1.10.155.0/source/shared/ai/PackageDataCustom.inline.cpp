// The inline functions and templates of headers that the original's compiler wrote out for PackageDataCustom.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESCustomPackageData;

#include "bscore/bstarray.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/ai/bgsnamedpackagedata.h"
#include "shared/ai/packagedatacustom.h"

template BSTArray<BGSPackageDataNameMap::NameMapData, BSTArrayHeapAllocator>::BSTArray<BGSPackageDataNameMap::NameMapData, BSTArrayHeapAllocator>();
template BSTSmartPointer<BGSPackageDataNameMap, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer<BGSPackageDataNameMap, BSTSmartPointerIntrusiveRefCount>();
template BSTArray<BGSPackageDataNameMap::NameMapData, BSTArrayHeapAllocator>::~BSTArray<BGSPackageDataNameMap::NameMapData, BSTArrayHeapAllocator>();
template BSTSmartPointer<BGSPackageDataNameMap, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<BGSPackageDataNameMap, BSTSmartPointerIntrusiveRefCount>();
template BSTSmartPointer<BGSPackageDataNameMap, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BGSPackageDataNameMap, BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<BGSPackageDataNameMap, BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BGSPackageDataNameMap, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BGSPackageDataNameMap, BSTSmartPointerIntrusiveRefCount>::operator=(BGSPackageDataNameMap *);
template bool BSTSmartPointer<BGSPackageDataNameMap, BSTSmartPointerIntrusiveRefCount>::operator!() const;
template BGSPackageDataNameMap * BSTSmartPointer<BGSPackageDataNameMap, BSTSmartPointerIntrusiveRefCount>::operator->() const;
template BGSPackageDataNameMap & BSTSmartPointer<BGSPackageDataNameMap, BSTSmartPointerIntrusiveRefCount>::operator*() const;
template BGSPackageDataNameMap * BSTSmartPointerIntrusiveRefCount<BGSPackageDataNameMap>::Acquire(BGSPackageDataNameMap *);
template void BSTSmartPointerIntrusiveRefCount<BGSPackageDataNameMap>::Release(BGSPackageDataNameMap *);
