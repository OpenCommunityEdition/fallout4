// The inline functions and templates of headers that the original's compiler wrote out for PackageDataCustom.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESCustomPackageData;

#include "bscore/bstarray.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/ai/bgsnamedpackagedata.h"
#include "shared/ai/packagedatacustom.h"

template BSTArray<BGSPackageDataNameMap::NameMapData, BSTArrayHeapAllocator>::BSTArray();
template BSTSmartPointer<BGSPackageDataNameMap, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTArray<BGSPackageDataNameMap::NameMapData, BSTArrayHeapAllocator>::~BSTArray();
template BSTSmartPointer<BGSPackageDataNameMap, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<BGSPackageDataNameMap, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BGSPackageDataNameMap, BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<BGSPackageDataNameMap, BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BGSPackageDataNameMap, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BGSPackageDataNameMap, BSTSmartPointerIntrusiveRefCount>::operator=(BGSPackageDataNameMap *);
template BGSPackageDataNameMap * BSTSmartPointerIntrusiveRefCount<BGSPackageDataNameMap>::Acquire(BGSPackageDataNameMap *);
template void BSTSmartPointerIntrusiveRefCount<BGSPackageDataNameMap>::Release(BGSPackageDataNameMap *);
