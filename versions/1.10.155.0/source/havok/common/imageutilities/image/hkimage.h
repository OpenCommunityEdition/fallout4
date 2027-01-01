#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkImage;
struct hkContainerHeapAllocator;

class hkImage : public hkReferencedObject {
public:
    enum DataType {
        TYPE_UINT8,
        TYPE_UINT16,
        TYPE_UINT32,
        TYPE_FLOAT32,
        TYPE_UNKNOWN = 255,
    };
    enum UsageType {
        USAGE_COLOR_R,
        USAGE_COLOR_G,
        USAGE_COLOR_B,
        USAGE_COLOR_A,
        USAGE_LUMINANCE,
        USAGE_UNKNOWN = 255,
    };
    struct ChannelInfo {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ChannelInfo);
        void set(int, int, int, DataType, UsageType);
        unsigned int m_offset;
        unsigned int m_pitch;
        unsigned short m_elementStride;
        hkEnum<DataType, unsigned char> m_dataType;
        hkEnum<UsageType, unsigned char> m_usage;
    };
    struct Descriptor {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Descriptor);
        Descriptor(const Descriptor &);
        Descriptor();
        bool isInterleaved() const;
        int getNumBitsPerPixel() const;
        unsigned int m_imageWidth;
        unsigned int m_imageHeight;
        hkArray<ChannelInfo, hkContainerHeapAllocator> m_channelInfos;
    };
    virtual void getDescriptor(Descriptor &) const = 0;
    virtual void *accessData() = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hkImage);
    virtual ~hkImage();
    const void *getData() const;
    static hkImage *createImage(const Descriptor &);
    static int getSizeOf(DataType);
};
