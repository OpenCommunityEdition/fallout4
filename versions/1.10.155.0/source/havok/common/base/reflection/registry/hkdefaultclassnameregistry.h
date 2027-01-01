#pragma once
#include "havok/common/base/reflection/registry/hkdynamicclassnameregistry.h"
#include "havok/source/common/base/object/hksingleton.h"

class hkDefaultClassNameRegistry;

class hkDefaultClassNameRegistry : public hkDynamicClassNameRegistry, public hkSingleton<hkDefaultClassNameRegistry> {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkDefaultClassNameRegistry();
};
