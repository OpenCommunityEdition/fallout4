#pragma once
#include "havok/source/cloth/cloth/buffer/hclbuffer.h"

class hclShadowBufferDefinition;

class hclShadowBuffer : public hclBuffer {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hclShadowBuffer);
    hclShadowBuffer(const hclShadowBufferDefinition *);
    virtual ~hclShadowBuffer();
    virtual unsigned int _getRuntimeBufferSize();
    virtual void * _prepareRuntimeBuffers(void *);
protected:
    const hclShadowBufferDefinition * m_definition;  // 0x110
};
