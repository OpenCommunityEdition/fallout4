#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkImage;

class hkImageDecoderUtil {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkImageDecoderUtil);
    static hkImage *loadFromFile(const char *);
};
