#pragma once
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/reflection/registry/hkclassnameregistry.h"

class hkClass;
struct hkContainerHeapAllocator;
template <class T, class Allocator> class hkArray;

class hkDynamicClassNameRegistry : public hkClassNameRegistry {
public:
    virtual void setName(const char *name) { m_name = name; }
    virtual void registerClass(const hkClass *, const char *);
    virtual void registerList(const hkClass *const *);
    virtual void merge(const hkStringMap<const hkClass *, hkContainerHeapAllocator> &);
    virtual void merge(const hkClassNameRegistry &);
    HK_DECLARE_CLASS_ALLOCATOR(hkDynamicClassNameRegistry);
    hkDynamicClassNameRegistry(const char *);
    virtual const char *getName() const { return m_name; }
    virtual const hkClass *getClassByName(const char *className) const { return m_map.getWithDefault(className, 0); }
    virtual void getClasses(hkArray<const hkClass *, hkContainerHeapAllocator> &) const;
protected:
    const char *m_name;
    hkStringMap<const hkClass *, hkContainerHeapAllocator> m_map;
};
