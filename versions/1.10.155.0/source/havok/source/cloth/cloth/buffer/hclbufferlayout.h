#pragma once
#include "havok/source/cloth/cloth/operator/convert/hclruntimeconversioninfo.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

struct hclBufferLayout {
    enum SlotFlags {
        SF_NO_ALIGNED_START,
        SF_16BYTE_ALIGNED_START,
        SF_64BYTE_ALIGNED_START = 3,
    };
    enum TriangleFormat {
        TF_THREE_INT32S,
        TF_THREE_INT16S,
        TF_OTHER,
    };
    struct BufferElement {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        BufferElement(hkFinishLoadedObjectFlag);
        BufferElement();
        static const hkInternalClassMember Members[0];
        hkEnum<hclRuntimeConversionInfo::VectorConversion, unsigned char> m_vectorConversion;  // 0x0
        unsigned char m_vectorSize;  // 0x1
        unsigned char m_slotId;  // 0x2
        unsigned char m_slotStart;  // 0x3
    };
    struct Slot {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        Slot(hkFinishLoadedObjectFlag);
        Slot();
        static const hkInternalClassMember Members[0];
        hkEnum<hclBufferLayout::SlotFlags, unsigned char> m_flags;  // 0x0
        unsigned char m_stride;  // 0x1
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hclBufferLayout(hkFinishLoadedObjectFlag);
    hclBufferLayout();
    void checkLayoutValidity();
    static const hkInternalClassMember Members[0];
    hclBufferLayout::BufferElement m_elementsLayout[4];  // 0x0
    hclBufferLayout::Slot m_slots[4];  // 0x10
    unsigned char m_numSlots;  // 0x18
    hkEnum<hclBufferLayout::TriangleFormat, unsigned char> m_triangleFormat;  // 0x19
};
