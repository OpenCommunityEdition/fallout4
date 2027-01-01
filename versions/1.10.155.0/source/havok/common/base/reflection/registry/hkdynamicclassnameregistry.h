#pragma once
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/source/common/base/reflection/registry/hkclassnameregistry.h"

class hkClass;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class hkDynamicClassNameRegistry : public hkClassNameRegistry {
public:
    virtual void setName(const char *);
    virtual void registerClass(const hkClass *, const char *);
    virtual void registerList(const hkClass * const *);
    virtual void merge(const hkStringMap<const hkClass *, hkContainerHeapAllocator> &);
    virtual void merge(const hkClassNameRegistry &);
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkDynamicClassNameRegistry(const char *);
    virtual const char * getName() const;
    virtual const hkClass * getClassByName(const char *) const;
    virtual void getClasses(hkArray<const hkClass *, hkContainerHeapAllocator> &) const;
protected:
    const char * m_name;  // 0x10
    hkStringMap<const hkClass *, hkContainerHeapAllocator> m_map;  // 0x18
};
