// The inline functions and templates of headers that the original's compiler wrote out for hknpMaterialPaletteShapeTagCodec.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterial.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterialid.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterialpalette.h"
#endif

#ifdef BETAVERSION
template hknpMaterialDescriptor const & hkArrayBase<hknpMaterialDescriptor>::operator[](int) const;
template hknpMaterialPalette const * hkPointerMapCast<hknpMaterialPalette const *, unsigned __int64>::LoadCast(unsigned __int64);
template unsigned __int64 hkPointerMapCast<hknpMaterialPalette const *, unsigned __int64>::StoreCast(hknpMaterialPalette const *);
template hknpMaterialId * hkArrayBase<hknpMaterialId>::_expandBy(hkMemoryAllocator &, int);
template hknpMaterialId * hkArray<hknpMaterialId, hkContainerHeapAllocator>::expandBy(int);
template int hkArrayBase<hknpMaterialDescriptor>::getSize() const;
template int hkArrayBase<hknpMaterialId>::getSize() const;
template void hkMapOperations<hknpMaterialPalette const *>::invalidate(hknpMaterialPalette const *&);
template unsigned int hkMapOperations<hknpMaterialPalette const *>::isValid(hknpMaterialPalette const *);
#endif
