#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

struct hclTriangleBuffer {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hclTriangleBuffer);
    hclTriangleBuffer() : m_bufferStart(0), m_numElements(0), m_stride(0), m_use16BitsIndices(false) {}
    const void * m_bufferStart;  // 0x0
    unsigned int m_numElements;  // 0x8
    unsigned char m_stride;  // 0xc
    hkBool m_use16BitsIndices;  // 0xd
};
