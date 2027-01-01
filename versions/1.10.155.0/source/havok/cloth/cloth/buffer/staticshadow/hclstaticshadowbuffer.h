#pragma once
#include "havok/source/cloth/cloth/buffer/hclbuffer.h"

class hclStaticShadowBufferDefinition;

class hclStaticShadowBuffer : public hclBuffer {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hclStaticShadowBuffer(const hclStaticShadowBufferDefinition *);
    virtual ~hclStaticShadowBuffer();
};
