#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/reflection/registry/hkclassnameregistry.h"

class hkClass;
struct hkContainerHeapAllocator;
template <class T, class Allocator> class hkArray;

class hkStaticClassNameRegistry : public hkClassNameRegistry {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkStaticClassNameRegistry);
    hkStaticClassNameRegistry(const hkClass *const *, int, const char *);
    hkStaticClassNameRegistry(hkClass *const *, int, const char *);
    virtual const char *getName() const;
    virtual const hkClass *getClassByName(const char *) const;
    virtual void getClasses(hkArray<const hkClass *, hkContainerHeapAllocator> &) const;
private:
    void checkIfReady() const;
    const char *m_name;
    const hkClass *const *m_classes;
    int m_classVersion;
    unsigned int m_ready;
};
