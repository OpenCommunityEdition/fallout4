// The inline functions and templates of headers that the original's compiler wrote out for hkVector2fUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/math/vector/hkvector2f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template void hkArrayUtil::constructWithCopy<hkVector2f>(hkVector2f *, int, hkVector2f const &, hkTrait::TraitBool<1>);
template hkFixedArray<hkVector2f>::hkFixedArray<hkVector2f>();
template hkLocalBuffer<hkVector2f>::hkLocalBuffer(int, char const *);
template hkPadSpu<hkVector2f *>::hkPadSpu<hkVector2f *>();
template hkLocalBuffer<hkVector2f>::~hkLocalBuffer<hkVector2f>();
template void hkPadSpu<hkVector2f *>::operator=(hkVector2f *);
template hkVector2f const & hkArrayBase<hkVector2f>::operator[](int) const;
template hkVector2f & hkFixedArray<hkVector2f>::operator[](int);
template hkPadSpu<hkVector2f *>::operator hkVector2f *() const;
template hkResult hkArrayBase<hkVector2f>::_reserveExactly(hkMemoryAllocator &, int);
template hkVector2f * hkArrayBase<hkVector2f>::begin();
template hkVector2f * hkFixedArray<hkVector2f>::begin();
template int hkArrayBase<hkVector2f>::getSize() const;
template void hkArrayBase<hkVector2f>::popBack(int);
template void hkArrayBase<hkVector2f>::pushBackUnchecked(hkVector2f const &);
template hkResult hkArray<hkVector2f, hkContainerHeapAllocator>::reserveExactly(int);
template hkVector2f * hkPadSpu<hkVector2f *>::val() const;
