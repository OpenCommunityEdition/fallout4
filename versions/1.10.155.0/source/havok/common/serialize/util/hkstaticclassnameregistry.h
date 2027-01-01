#pragma once
#include "havok/source/common/base/reflection/registry/hkclassnameregistry.h"

class hkClass;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class hkStaticClassNameRegistry : public hkClassNameRegistry {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkStaticClassNameRegistry(const hkClass * const *, int, const char *);
    hkStaticClassNameRegistry(hkClass * const *, int, const char *);
    virtual const char * getName() const;
    virtual const hkClass * getClassByName(const char *) const;
    virtual void getClasses(hkArray<const hkClass *, hkContainerHeapAllocator> &) const;
private:
    void checkIfReady() const;
    const char * m_name;  // 0x10
    const hkClass * const * m_classes;  // 0x18
    int m_classVersion;  // 0x20
    unsigned int m_ready;  // 0x24
};
