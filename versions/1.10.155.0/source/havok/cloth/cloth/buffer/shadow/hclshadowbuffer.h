#pragma once
#include "havok/source/cloth/cloth/buffer/hclbuffer.h"

class hclShadowBufferDefinition;

class hclShadowBuffer : public hclBuffer {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hclShadowBuffer(const hclShadowBufferDefinition *);
    virtual ~hclShadowBuffer();
    virtual unsigned int _getRuntimeBufferSize();
    virtual void * _prepareRuntimeBuffers(void *);
protected:
    const hclShadowBufferDefinition * m_definition;  // 0x110
};
