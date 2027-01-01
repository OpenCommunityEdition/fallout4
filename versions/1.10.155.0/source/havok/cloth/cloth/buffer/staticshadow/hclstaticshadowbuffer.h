#pragma once
#include "havok/source/cloth/cloth/buffer/hclbuffer.h"

class hclStaticShadowBufferDefinition;

class hclStaticShadowBuffer : public hclBuffer {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hclStaticShadowBuffer);
    hclStaticShadowBuffer(const hclStaticShadowBufferDefinition *);
    virtual ~hclStaticShadowBuffer();
};
