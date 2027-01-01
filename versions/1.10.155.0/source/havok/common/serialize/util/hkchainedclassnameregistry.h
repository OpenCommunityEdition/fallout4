#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/reflection/registry/hkdynamicclassnameregistry.h"

class hkClass;
class hkClassNameRegistry;

class hkChainedClassNameRegistry : public hkDynamicClassNameRegistry {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkChainedClassNameRegistry);
    hkChainedClassNameRegistry(const hkClassNameRegistry *);
    virtual ~hkChainedClassNameRegistry();
    virtual const hkClass *getClassByName(const char *) const;
    void setNextRegistry(const hkClassNameRegistry *);
protected:
    const hkClassNameRegistry *m_nextRegistry;
};
