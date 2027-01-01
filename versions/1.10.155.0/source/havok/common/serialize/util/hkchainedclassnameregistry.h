#pragma once
#include "havok/common/base/reflection/registry/hkdynamicclassnameregistry.h"

class hkClass;
class hkClassNameRegistry;

class hkChainedClassNameRegistry : public hkDynamicClassNameRegistry {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkChainedClassNameRegistry(const hkClassNameRegistry *);
    virtual ~hkChainedClassNameRegistry();
    virtual const hkClass * getClassByName(const char *) const;
    void setNextRegistry(const hkClassNameRegistry *);
protected:
    const hkClassNameRegistry * m_nextRegistry;  // 0x30
};
