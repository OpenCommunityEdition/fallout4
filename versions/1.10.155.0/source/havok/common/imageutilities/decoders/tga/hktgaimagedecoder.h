#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkImage;
class hkIstream;

class hkTgaImageDecoder {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkTgaImageDecoder);
    static hkImage *load(hkIstream &);
};
