#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hksingleton.h"
#include "havok/common/base/reflection/registry/hkdynamicclassnameregistry.h"

class hkDefaultClassNameRegistry;

class hkDefaultClassNameRegistry : public hkDynamicClassNameRegistry, public hkSingleton<hkDefaultClassNameRegistry> {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkDefaultClassNameRegistry);
    hkDefaultClassNameRegistry();
};
