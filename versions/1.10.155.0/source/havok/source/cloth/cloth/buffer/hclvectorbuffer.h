#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkBool;

struct hclVectorBuffer {
    enum Flags {
        HCL_VBUFFER_SIMD_SUPPORT = 1,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hclVectorBuffer);
    hclVectorBuffer() : m_bufferStart(0), m_numElements(0), m_stride(0), m_flags(0) {}
    hkBool isSimdSupported() const { return hkBool((m_flags & 1) != 0); }
    void * m_bufferStart;  // 0x0
    unsigned int m_numElements;  // 0x8
    unsigned char m_stride;  // 0xc
    unsigned int m_flags;  // 0x10
};
