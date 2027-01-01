#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/imageutilities/image/hkimage.h"
#include "havok/common/imageutilities/image/hkimage.local.h"
#include "havok/source/common/base/container/array/hkarray.h"

hkImage::Descriptor::Descriptor() : m_imageWidth(0), m_imageHeight(0) {}

hkImage::Descriptor::Descriptor(const hkImage::Descriptor &arDescriptor) : m_imageWidth(arDescriptor.m_imageWidth),
                                m_imageHeight(arDescriptor.m_imageHeight) {
    m_channelInfos._append(hkContainerHeapAllocator::s_alloc, &arDescriptor.m_channelInfos[0], arDescriptor.m_channelInfos.getSize());
}

hkImage::~hkImage() {}

void *hkDefaultImage::accessData() {
    return &m_data[0];
}

void hkDefaultImage::getDescriptor(hkImage::Descriptor &arDescriptor) const {
    arDescriptor = m_descriptor;
}

hkImage *hkImage::createImage(const hkImage::Descriptor &arDescriptor) {
    return new hkDefaultImage(arDescriptor);
}
