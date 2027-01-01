// The inline functions and templates of headers that the original's compiler wrote out for hknpCompositeCompositeCollisionDetector.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hknpShapeKeyPath;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkfixedinplacearray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/collide/filter/hknpcollisionfilter.h"
#include "havok/source/physics/physics/collide/narrowphase/hknpmanifold.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyquality.h"
#include "havok/source/physics/physics/hknptypes.h"

template hknpManifold * hkAllocateStack<hknpManifold>(int, char const *);
template void hkDeallocateStack<hknpManifold>(hknpManifold *, int);
template hkFlags<hknpBodyQuality::FlagsEnum, unsigned short>::hkFlags(unsigned short);
template hkInplaceArray<unsigned int, 1024, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkInplaceArray<unsigned int, 1024, hkContainerHeapAllocator>::~hkInplaceArray();
template void hkEnum<hknpCollisionCacheType::Enum, unsigned char>::operator=(hknpCollisionCacheType::Enum);
template unsigned int hkPadSpu<unsigned int>::operator++(int);
template void hkPadSpu<unsigned int>::operator+=(unsigned int);
template unsigned int hkFlags<hknpBodyQuality::FlagsEnum, unsigned short>::anyIsSet(unsigned short) const;
template hknpShapeTagPathEntry * hkFixedInplaceArray<hknpShapeTagPathEntry, 8>::begin();
template int hkFixedInplaceArray<hknpShapeTagPathEntry, 8>::getSize() const;
template unsigned int hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant>::valueUnchecked() const;
