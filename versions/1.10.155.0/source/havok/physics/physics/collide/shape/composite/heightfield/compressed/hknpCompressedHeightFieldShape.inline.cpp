// The inline functions and templates of headers that the original's compiler wrote out for hknpCompressedHeightFieldShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hknpMinMaxQuadTree;
class __declspec(dllexport) hknpCompressedHeightFieldShape;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/physics/collide/shape/composite/heightfield/compressed/hknpcompressedheightfieldshape.h"
#include "havok/physics/physics/collide/shape/composite/heightfield/hknpheightfieldshape.h"
#include "havok/physics/physics/collide/shape/composite/heightfield/hknpminmaxquadtree.h"
#include "havok/physics/physics/collide/shape/composite/hknpcompositeshape.h"
#include "havok/physics/physics/collide/shape/composite/hknpsparsecompactmap.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics/physics/collide/shape/composite/heightfield/compressed/hknpcompressedheightfieldshape.h"
#include "havok/source/physics/physics/collide/shape/composite/heightfield/hknpminmaxquadtree.h"
#include "havok/source/physics/physics/collide/shape/composite/hknpsparsecompactmap.h"

int (*phkMath_clamp_int_int_int)(int, int, int) = &hkMath::clamp<int, int, int>;
template unsigned short * hkMemoryAllocator::_bufAlloc<unsigned short>(int &);
template void hkMemoryAllocator::_bufFree<unsigned short>(void *, int);
template void hkArrayUtil::construct<unsigned short>(unsigned short *, int, hkTrait::TraitBool<1>);
template hkArray<unsigned short, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hknpMinMaxQuadTree::MinMaxLevel, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<unsigned short>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hknpMinMaxQuadTree::MinMaxLevel>::hkArrayBase(hkFinishLoadedObjectFlag);
template hknpSparseCompactMap<unsigned short>::hknpSparseCompactMap(hkFinishLoadedObjectFlag);
template hkArray<unsigned short, hkContainerHeapAllocator> & hkArray<unsigned short, hkContainerHeapAllocator>::operator=(hkArray<unsigned short, hkContainerHeapAllocator> const &);
template unsigned short & hkArrayBase<unsigned short>::operator[](int);
template float const & hkArrayBase<float>::operator[](int) const;
template void hkArrayBase<unsigned short>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<unsigned short>::copy(unsigned short *, unsigned short const *, int);
template hkArrayBase<unsigned short> & hkArrayBase<unsigned short>::copyFromArray(hkMemoryAllocator &, hkArrayBase<unsigned short> const &, hkTrait::TraitBool<1>);
template int hkArrayBase<unsigned short>::getSize() const;
template hkBool hkArrayBase<unsigned short>::isEmpty() const;
template void hkArray<unsigned short, hkContainerHeapAllocator>::setSize(int);
