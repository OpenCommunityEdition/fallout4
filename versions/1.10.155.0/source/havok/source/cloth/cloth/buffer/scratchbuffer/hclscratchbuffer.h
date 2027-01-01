#pragma once
#include "havok/source/cloth/cloth/buffer/hclbuffer.h"

class hclScratchBufferDefinition;

class hclScratchBuffer : public hclBuffer {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hclScratchBuffer);
    hclScratchBuffer(const hclScratchBufferDefinition *);
    virtual ~hclScratchBuffer();
    virtual unsigned int _getRuntimeBufferSize();
    virtual void * _prepareRuntimeBuffers(void *);
protected:
    const hclScratchBufferDefinition * m_definition;  // 0x110
};
