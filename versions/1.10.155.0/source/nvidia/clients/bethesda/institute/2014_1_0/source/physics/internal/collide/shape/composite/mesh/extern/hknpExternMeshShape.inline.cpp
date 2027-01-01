// The inline functions and templates of headers that the original's compiler wrote out for hknpExternMeshShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkVector4fComparison;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/system/hardware/hkhardwareinfo.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/object/hksingleton.h"

template void hkMemoryAllocator::_bufFree<unsigned int>(void *, int);
template void hkArrayUtil::constructWithArray<unsigned int>(unsigned int *, int, unsigned int const *, hkTrait::TraitBool<1>);
template void hkMemUtil::memCpyOneAligned<4, 4>(void *, void const *);
template void hkVector4fComparison::set<1>();
template void hkVector4fComparison::set<3>();
template void hkVector4fComparison::set<8>();
template void hkVector4fComparison::set<9>();
template void hkVector4fComparison::set<10>();
template void hkVector4fComparison::set<11>();
template void hkVector4fComparison::set<12>();
template void hkVector4fComparison::set<13>();
template void hkVector4fComparison::set<14>();
template hkArray<unsigned int, hkContainerHeapAllocator>::hkArray(unsigned int *, int, int);
template hkArrayBase<unsigned int>::hkArrayBase(unsigned int *, int, int);
template hkInplaceArray<unsigned int, 64, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkInplaceArray<unsigned int, 64, hkContainerHeapAllocator>::~hkInplaceArray<unsigned int, 64, hkContainerHeapAllocator>();
template hkArray<unsigned int, hkContainerHeapAllocator> & hkArray<unsigned int, hkContainerHeapAllocator>::operator=(hkArray<unsigned int, hkContainerHeapAllocator> const &);
template void hkArrayBase<unsigned int>::_append(hkMemoryAllocator &, unsigned int const *, int);
template void hkArray<unsigned int, hkContainerHeapAllocator>::append(unsigned int const *, int);
template unsigned int & hkArrayBase<unsigned int>::back();
template void hkArrayBase<unsigned int>::copy(unsigned int *, unsigned int const *, int);
template hkArrayBase<unsigned int> & hkArrayBase<unsigned int>::copyFromArray(hkMemoryAllocator &, hkArrayBase<unsigned int> const &, hkTrait::TraitBool<1>);
template hkHardwareInfo & hkSingleton<hkHardwareInfo>::getInstance();
template void hkArrayBase<unsigned int>::popBack(int);
template void hkArrayBase<unsigned int>::pushBackUnchecked(unsigned int const &);
template void hkArrayBase<unsigned int>::removeAt(int);
template void hkArray<unsigned int, hkContainerHeapAllocator>::swap(hkArray<unsigned int, hkContainerHeapAllocator> &);

#ifdef BETAVERSION
template void hkVector4fComparison::set<7>();
#endif
