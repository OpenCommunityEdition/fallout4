// The inline functions and templates of headers that the original's compiler wrote out for hknpMaterialPaletteShapeTagCodec.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/dynamics/material/hknpmaterialpalette.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/physics/physics/collide/shape/composite/hknpcompositeshape.h"
#include "havok/source/physics/physics/collide/shape/tagcodec/materialpalette/hknpmaterialpaletteshapetagcodec.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterial.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterialid.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterialpalette.h"

int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
template hknpMaterialPalette const * hkPointerMap<hknpCompositeShape const *, hknpMaterialPalette const *, hkContainerHeapAllocator>::LoadCast<hknpMaterialPalette const *>(unsigned __int64);
template unsigned __int64 hkPointerMap<hknpCompositeShape const *, hknpMaterialPalette const *, hkContainerHeapAllocator>::StoreCast<hknpCompositeShape const *>(hknpCompositeShape const *);
template unsigned __int64 hkPointerMap<hknpCompositeShape const *, hknpMaterialPalette const *, hkContainerHeapAllocator>::StoreCast<hknpMaterialPalette const *>(hknpMaterialPalette const *);
template hkMapBase<hknpMaterialPalette const *, hknpMaterialPaletteShapeTagCodec::PaletteInfo, hkMapOperations<hknpMaterialPalette const *>>::hkMapBase(hkMapBase<hknpMaterialPalette const *, hknpMaterialPaletteShapeTagCodec::PaletteInfo, hkMapOperations<hknpMaterialPalette const *>>::InternalInitializer);
template hkMapBase<hknpMaterialPalette const *, hknpMaterialPaletteShapeTagCodec::PaletteInfo, hkMapOperations<hknpMaterialPalette const *>>::hkMapBase();
template void * hkMapBase<hknpMaterialPalette const *, hknpMaterialPaletteShapeTagCodec::PaletteInfo, hkMapOperations<hknpMaterialPalette const *>>::operator new(unsigned __int64);
template void * hkMapBase<hknpMaterialPalette const *, hknpMaterialPaletteShapeTagCodec::PaletteInfo, hkMapOperations<hknpMaterialPalette const *>>::operator new(unsigned __int64, void *);
template void hkMapBase<hknpMaterialPalette const *, hknpMaterialPaletteShapeTagCodec::PaletteInfo, hkMapOperations<hknpMaterialPalette const *>>::operator delete(void *, void *);
template void hkMapBase<hknpMaterialPalette const *, hknpMaterialPaletteShapeTagCodec::PaletteInfo, hkMapOperations<hknpMaterialPalette const *>>::operator delete(void *, unsigned __int64);
template hknpMaterialDescriptor const & hkArrayBase<hknpMaterialDescriptor>::operator[](int) const;
template void * hkMapBase<hknpMaterialPalette const *, hknpMaterialPaletteShapeTagCodec::PaletteInfo, hkMapOperations<hknpMaterialPalette const *>>::operator new[](unsigned __int64, void *);
template void hkMapBase<hknpMaterialPalette const *, hknpMaterialPaletteShapeTagCodec::PaletteInfo, hkMapOperations<hknpMaterialPalette const *>>::operator delete[](void *, void *);
template hknpMaterialPalette const * hkPointerMapCast<hknpMaterialPalette const *, unsigned __int64>::LoadCast(unsigned __int64);
template unsigned __int64 hkPointerMapCast<hknpCompositeShape const *, unsigned __int64>::StoreCast(hknpCompositeShape const *);
template unsigned __int64 hkPointerMapCast<hknpMaterialPalette const *, unsigned __int64>::StoreCast(hknpMaterialPalette const *);
template hknpMaterialId * hkArrayBase<hknpMaterialId>::_expandBy(hkMemoryAllocator &, int);
template hknpMaterialId * hkArray<hknpMaterialId, hkContainerHeapAllocator>::expandBy(int);
template Dummy * hkPointerMap<hknpCompositeShape const *, hknpMaterialPalette const *, hkContainerHeapAllocator>::findKey(hknpCompositeShape const *) const;
template int hkMapBase<hknpMaterialPalette const *, hknpMaterialPaletteShapeTagCodec::PaletteInfo, hkMapOperations<hknpMaterialPalette const *>>::getCapacity() const;
template Dummy * hkMapBase<hknpMaterialPalette const *, hknpMaterialPaletteShapeTagCodec::PaletteInfo, hkMapOperations<hknpMaterialPalette const *>>::getIterator() const;
template Dummy * hkPointerMap<hknpCompositeShape const *, hknpMaterialPalette const *, hkContainerHeapAllocator>::getIterator() const;
template hknpMaterialPalette const * hkMapBase<hknpMaterialPalette const *, hknpMaterialPaletteShapeTagCodec::PaletteInfo, hkMapOperations<hknpMaterialPalette const *>>::getKey(Dummy *) const;
template void * hkMapBase<hknpMaterialPalette const *, hknpMaterialPaletteShapeTagCodec::PaletteInfo, hkMapOperations<hknpMaterialPalette const *>>::getMemStart() const;
template Dummy * hkMapBase<hknpMaterialPalette const *, hknpMaterialPaletteShapeTagCodec::PaletteInfo, hkMapOperations<hknpMaterialPalette const *>>::getNext(Dummy *) const;
template Dummy * hkPointerMap<hknpCompositeShape const *, hknpMaterialPalette const *, hkContainerHeapAllocator>::getNext(Dummy *) const;
template int hkArrayBase<hknpMaterialDescriptor>::getSize() const;
template int hkArrayBase<hknpMaterialId>::getSize() const;
template int hkMapBase<hknpMaterialPalette const *, hknpMaterialPaletteShapeTagCodec::PaletteInfo, hkMapOperations<hknpMaterialPalette const *>>::getSize() const;
template hknpMaterialPaletteShapeTagCodec::PaletteInfo hkMapBase<hknpMaterialPalette const *, hknpMaterialPaletteShapeTagCodec::PaletteInfo, hkMapOperations<hknpMaterialPalette const *>>::getValue(Dummy *) const;
template hknpMaterialPalette const * hkPointerMap<hknpCompositeShape const *, hknpMaterialPalette const *, hkContainerHeapAllocator>::getValue(Dummy *) const;
template hkBool hkMapBase<hknpMaterialPalette const *, hknpMaterialPaletteShapeTagCodec::PaletteInfo, hkMapOperations<hknpMaterialPalette const *>>::hasKey(hknpMaterialPalette const *) const;
template unsigned int hkMap<hknpMaterialPalette const *, hknpMaterialPaletteShapeTagCodec::PaletteInfo, hkMapOperations<hknpMaterialPalette const *>, hkContainerHeapAllocator>::insert(hknpMaterialPalette const *, hknpMaterialPaletteShapeTagCodec::PaletteInfo);
template unsigned int hkPointerMap<hknpCompositeShape const *, hknpMaterialPalette const *, hkContainerHeapAllocator>::insert(hknpCompositeShape const *, hknpMaterialPalette const *);
template void hkMapOperations<hknpMaterialPalette const *>::invalidate(hknpMaterialPalette const *&);
template unsigned int hkMapBase<hknpMaterialPalette const *, hknpMaterialPaletteShapeTagCodec::PaletteInfo, hkMapOperations<hknpMaterialPalette const *>>::isPower2(unsigned int);
template hkBool hkMapBase<hknpMaterialPalette const *, hknpMaterialPaletteShapeTagCodec::PaletteInfo, hkMapOperations<hknpMaterialPalette const *>>::isValid(Dummy *) const;
template unsigned int hkMapOperations<hknpMaterialPalette const *>::isValid(hknpMaterialPalette const *);
template hkBool hkPointerMap<hknpCompositeShape const *, hknpMaterialPalette const *, hkContainerHeapAllocator>::isValid(Dummy *) const;
template void hkPointerMap<hknpCompositeShape const *, hknpMaterialPalette const *, hkContainerHeapAllocator>::remove(Dummy *);
template void hkMapBase<hknpMaterialPalette const *, hknpMaterialPaletteShapeTagCodec::PaletteInfo, hkMapOperations<hknpMaterialPalette const *>>::setValue(Dummy *, hknpMaterialPaletteShapeTagCodec::PaletteInfo);
template hkBool hkMapBase<hknpMaterialPalette const *, hknpMaterialPaletteShapeTagCodec::PaletteInfo, hkMapOperations<hknpMaterialPalette const *>>::wasReallocated() const;
