#pragma once
#include "havok/common/imageutilities/image/hkimage.h"
#include "havok/source/common/base/container/array/hkarray.h"

struct hkContainerHeapAllocator;

class hkDefaultImage : public hkImage {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkDefaultImage(const hkImage::Descriptor &);
    virtual void getDescriptor(hkImage::Descriptor &) const;
    virtual void * accessData();
protected:
    hkArray<unsigned char, hkContainerHeapAllocator> m_data;  // 0x10
    hkImage::Descriptor m_descriptor;  // 0x20
};
