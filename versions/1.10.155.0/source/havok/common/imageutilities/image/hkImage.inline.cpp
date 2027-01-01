// The inline functions and templates of headers that the original's compiler wrote out for hkImage.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkImage;

#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/imageutilities/image/hkimage.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::constructWithArray<hkImage::ChannelInfo>(hkImage::ChannelInfo *, int, hkImage::ChannelInfo const *, hkTrait::TraitBool<0>);
template hkArray<hkImage::ChannelInfo, hkContainerHeapAllocator>::hkArray<hkImage::ChannelInfo, hkContainerHeapAllocator>();
template hkArrayBase<hkImage::ChannelInfo>::hkArrayBase<hkImage::ChannelInfo>();
template hkArray<hkImage::ChannelInfo, hkContainerHeapAllocator> & hkArray<hkImage::ChannelInfo, hkContainerHeapAllocator>::operator=(hkArray<hkImage::ChannelInfo, hkContainerHeapAllocator> const &);
template hkImage::ChannelInfo const & hkArrayBase<hkImage::ChannelInfo>::operator[](int) const;
template void hkArrayBase<hkImage::ChannelInfo>::_append(hkMemoryAllocator &, hkImage::ChannelInfo const *, int);
template hkResult hkArrayBase<hkImage::ChannelInfo>::_reserve(hkMemoryAllocator &, int);
template void hkArray<hkImage::ChannelInfo, hkContainerHeapAllocator>::append(hkImage::ChannelInfo const *, int);
template hkImage::ChannelInfo const * hkArrayBase<hkImage::ChannelInfo>::begin() const;
template void hkArrayBase<hkImage::ChannelInfo>::copy(hkImage::ChannelInfo *, hkImage::ChannelInfo const *, int);
template hkArrayBase<hkImage::ChannelInfo> & hkArrayBase<hkImage::ChannelInfo>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkImage::ChannelInfo> const &, hkTrait::TraitBool<0>);
template int hkArrayBase<hkImage::ChannelInfo>::getSize() const;
