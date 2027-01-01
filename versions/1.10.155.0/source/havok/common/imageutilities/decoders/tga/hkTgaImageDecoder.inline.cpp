// The inline functions and templates of headers that the original's compiler wrote out for hkTgaImageDecoder.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/imageutilities/image/hkimage.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template void hkArrayUtil::construct<hkImage::ChannelInfo>(hkImage::ChannelInfo *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkImage::ChannelInfo>(hkImage::ChannelInfo *, int, hkTrait::TraitBool<0>);
template hkEnum<hkImage::DataType, unsigned char>::hkEnum<hkImage::DataType, unsigned char>();
template hkEnum<hkImage::UsageType, unsigned char>::hkEnum<hkImage::UsageType, unsigned char>();
template hkArray<hkImage::ChannelInfo, hkContainerHeapAllocator>::~hkArray<hkImage::ChannelInfo, hkContainerHeapAllocator>();
template hkArrayBase<hkImage::ChannelInfo>::~hkArrayBase<hkImage::ChannelInfo>();
template void hkEnum<hkImage::DataType, unsigned char>::operator=(hkImage::DataType);
template void hkEnum<hkImage::UsageType, unsigned char>::operator=(hkImage::UsageType);
template void hkArrayBase<hkImage::ChannelInfo>::_clearAndDeallocate(hkMemoryAllocator &);
template hkImage::ChannelInfo & hkArrayBase<hkImage::ChannelInfo>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<hkImage::ChannelInfo>::clear();
template void hkArray<hkImage::ChannelInfo, hkContainerHeapAllocator>::clearAndDeallocate();
template hkImage::ChannelInfo & hkArray<hkImage::ChannelInfo, hkContainerHeapAllocator>::expandOne();
template int hkArrayBase<hkImage::ChannelInfo>::getCapacity() const;
