// The inline functions and templates of headers that the original's compiler wrote out for hkxAttributeGroup.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/scenedata/attributes/hkxattribute.h"
#include "havok/source/common/scenedata/attributes/hkxsparselyanimatedenum.h"

template void hkArrayUtil::construct<hkxAttribute>(hkxAttribute *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<hkxAttribute>(hkxAttribute *, int, hkxAttribute const *, hkTrait::TraitBool<0>);
template hkxAttribute const & hkArrayBase<hkxAttribute>::operator[](int) const;
template hkxEnum * hkRefPtr<hkxEnum>::operator->() const;
template void hkArrayBase<hkxAttribute>::_insertAt(hkMemoryAllocator &, int, hkxAttribute const *, int);
template hkResult hkArrayBase<hkxAttribute>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkxAttribute>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkxAttribute>::_spliceInto(hkMemoryAllocator &, int, int, hkxAttribute const *, int);
template hkxAttribute const * hkArrayBase<hkxAttribute>::begin() const;
template int hkArrayBase<hkxAttribute>::getSize() const;
template void hkArray<hkxAttribute, hkContainerHeapAllocator>::insertAt(int, hkxAttribute const *, int);
template void hkArray<hkxAttribute, hkContainerHeapAllocator>::setSize(int);
