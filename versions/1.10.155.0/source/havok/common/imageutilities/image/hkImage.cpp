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

int hkImage::getSizeOf(hkImage::DataType mode) {
    switch (mode) {
    case TYPE_UINT8:
        return 1;
    case TYPE_UINT16:
        return 2;
    case TYPE_UINT32:
        return 4;
    case TYPE_FLOAT32:
        return 4;
    default:
        return -1;
    }
}

void *hkDefaultImage::accessData() {
    return &m_data[0];
}

void hkDefaultImage::getDescriptor(hkImage::Descriptor &arDescriptor) const {
    arDescriptor = m_descriptor;
}

hkImage *hkImage::createImage(const hkImage::Descriptor &arDescriptor) {
    return new hkDefaultImage(arDescriptor);
}

bool hkImage::Descriptor::isInterleaved() const {
    int n = m_channelInfos.getSize();
    for (int i = n - 1; i >= 0; --i) {
        unsigned int end = m_channelInfos[i].m_offset + m_channelInfos[i].m_pitch * m_imageHeight;
        for (int j = n - 1; j >= 0; --j) {
            if (static_cast<int>(m_channelInfos[j].m_offset) >= static_cast<int>(end))
                return false;
        }
    }
    return true;
}
