// The inline functions and templates of headers that the original's compiler wrote out for hkObjectSerialize.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <new>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/serialize/packfile/hkpackfilewriter.h"
#include "havok/common/serialize/resource/hkresource.h"
#include "havok/common/serialize/serialize/hkrelocationinfo.h"
#include "havok/common/visualize/serialize/hkobjectserialize.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/serialize/packfile/hkpackfilewriter.h"

template void hkArrayUtil::construct<hkObjectSerialize::GlobalFixup>(hkObjectSerialize::GlobalFixup *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkObjectSerialize::LocalFixup>(hkObjectSerialize::LocalFixup *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkObjectSerialize::LocalFixup>(hkObjectSerialize::LocalFixup *, int, hkTrait::TraitBool<0>);
template hkArray<hkObjectSerialize::LocalFixup, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkObjectSerialize::LocalFixup>::hkArrayBase();
template hkArray<hkObjectSerialize::LocalFixup, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkObjectSerialize::LocalFixup>::~hkArrayBase();
template hkObjectSerialize::GlobalFixup & hkArrayBase<hkObjectSerialize::GlobalFixup>::operator[](int);
template hkRelocationInfo::Local const & hkArrayBase<hkRelocationInfo::Local>::operator[](int) const;
template hkObjectSerialize::LocalFixup & hkArrayBase<hkObjectSerialize::LocalFixup>::operator[](int);
template void hkArrayBase<hkObjectSerialize::LocalFixup>::_clearAndDeallocate(hkMemoryAllocator &);
template hkObjectSerialize::GlobalFixup & hkArrayBase<hkObjectSerialize::GlobalFixup>::_expandOne(hkMemoryAllocator &);
template hkResult hkArrayBase<hkObjectSerialize::GlobalFixup>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkObjectSerialize::LocalFixup>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkObjectSerialize::GlobalFixup>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkObjectSerialize::LocalFixup>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkObjectSerialize::LocalFixup>::clear();
template void hkArray<hkObjectSerialize::LocalFixup, hkContainerHeapAllocator>::clearAndDeallocate();
template hkObjectSerialize::GlobalFixup & hkArray<hkObjectSerialize::GlobalFixup, hkContainerHeapAllocator>::expandOne();
template int hkArrayBase<hkObjectSerialize::LocalFixup>::getCapacity() const;
template int hkArrayBase<hkObjectSerialize::GlobalFixup>::getSize() const;
template hkBool hkPointerMap<void const *, hkClass const *, hkContainerHeapAllocator>::hasKey(void const *) const;
template hkResult hkArray<hkObjectSerialize::GlobalFixup, hkContainerHeapAllocator>::reserve(int);
template void hkArray<hkObjectSerialize::GlobalFixup, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hkObjectSerialize::LocalFixup, hkContainerHeapAllocator>::setSize(int);

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) hkPackfileWriter::Options(); }
#pragma inline_depth()
