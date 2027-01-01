#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hknpDeactivatedIsland;

class hknpActivationListener {
public:
    virtual ~hknpActivationListener() {}
    virtual void activateCallback(hknpDeactivatedIsland *, void *) = 0;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpActivationListener);
};
