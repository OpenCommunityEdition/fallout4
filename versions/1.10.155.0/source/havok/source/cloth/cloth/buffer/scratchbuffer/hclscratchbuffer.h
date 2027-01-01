#pragma once
#include "havok/source/cloth/cloth/buffer/hclbuffer.h"

class hclScratchBufferDefinition;

class hclScratchBuffer : public hclBuffer {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hclScratchBuffer(const hclScratchBufferDefinition *);
    virtual ~hclScratchBuffer();
    virtual unsigned int _getRuntimeBufferSize();
    virtual void * _prepareRuntimeBuffers(void *);
protected:
    const hclScratchBufferDefinition * m_definition;  // 0x110
};
