// The inline functions and templates of headers that the original's compiler wrote out for TEShavokUtilities.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSMaterialType;
class __declspec(dllexport) hknpMotion;
class __declspec(dllexport) hkSphere;

#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/common/base/types/geometry/sphere/hksphere.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/bitfield/hkbitfield.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodymanager.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotion.h"
#include "shared/tesforms/gameplay/bgsmaterialtype.h"

template unsigned int & hkArrayBase<unsigned int>::operator[](int);
template unsigned int const & hkArrayBase<unsigned int>::operator[](int) const;
template int hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>>::get(int) const;
template int hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>::getOffset() const;
template int hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>>::getSize() const;
template int hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>::getSize() const;
template unsigned int hkMap<unsigned short, hknpBodyManager::PropertyBuffer *, hkMapOperations<unsigned short>, hkContainerHeapAllocator>::insert(unsigned short, hknpBodyManager::PropertyBuffer *);
template void hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>>::set(int);
