#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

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
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        void set(int, int, int, hkImage::DataType, hkImage::UsageType);
        unsigned int m_offset;  // 0x0
        unsigned int m_pitch;  // 0x4
        unsigned short m_elementStride;  // 0x8
        hkEnum<hkImage::DataType, unsigned char> m_dataType;  // 0xa
        hkEnum<hkImage::UsageType, unsigned char> m_usage;  // 0xb
    };
    struct Descriptor {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        Descriptor(const hkImage::Descriptor &);
        Descriptor();
        bool isInterleaved() const;
        int getNumBitsPerPixel() const;
        unsigned int m_imageWidth;  // 0x0
        unsigned int m_imageHeight;  // 0x4
        hkArray<hkImage::ChannelInfo, hkContainerHeapAllocator> m_channelInfos;  // 0x8
    };
    virtual void getDescriptor(hkImage::Descriptor &) const = 0;
    virtual void * accessData() = 0;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    virtual ~hkImage();
    const void * getData() const;
    static hkImage * createImage(const hkImage::Descriptor &);
    static int getSizeOf(hkImage::DataType);
};
