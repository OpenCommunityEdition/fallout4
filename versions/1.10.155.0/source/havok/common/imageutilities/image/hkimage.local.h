#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/imageutilities/image/hkimage.h"

struct hkContainerHeapAllocator;

class hkDefaultImage : public hkImage {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkDefaultImage);
    hkDefaultImage(const hkImage::Descriptor &);
    virtual void getDescriptor(hkImage::Descriptor &) const;
    virtual void *accessData();
protected:
    hkArray<unsigned char, hkContainerHeapAllocator> m_data;
    hkImage::Descriptor m_descriptor;
};
