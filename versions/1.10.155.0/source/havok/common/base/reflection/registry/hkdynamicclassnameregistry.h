#pragma once
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/reflection/registry/hkclassnameregistry.h"

class hkClass;
struct hkContainerHeapAllocator;
template <class T, class Allocator> class hkArray;

class hkDynamicClassNameRegistry : public hkClassNameRegistry {
public:
    virtual void setName(const char *name) { m_name = name; }
    virtual void registerClass(const hkClass *klass, const char *name) { m_map.insert(name ? name : klass->getName(), klass); }
    virtual void registerList(const hkClass *const *classes) {
        while (*classes) {
            registerClass(*classes, 0);
            ++classes;
        }
    }

    virtual void merge(const hkStringMap<const hkClass *, hkContainerHeapAllocator> &map) {
        for (hkStringMap<const hkClass *, hkContainerHeapAllocator>::Iterator i = map.getIterator(); map.isValid(i); i = map.getNext(i)) {
            registerClass(map.getValue(i), 0);
        }
    }

    virtual void merge(const hkClassNameRegistry &registry) {
        hkArray<const hkClass *, hkContainerHeapAllocator> classes;
        registry.getClasses(classes);
        for (int i = 0; i < classes.getSize(); ++i) {
            registerClass(classes[i], 0);
        }
    }

    HK_DECLARE_CLASS_ALLOCATOR(hkDynamicClassNameRegistry);
    hkDynamicClassNameRegistry(const char *name) : m_name(name) {}
    virtual const char *getName() const { return m_name; }
    virtual const hkClass *getClassByName(const char *className) const { return m_map.getWithDefault(className, 0); }
    virtual void getClasses(hkArray<const hkClass *, hkContainerHeapAllocator> &classes) const {
        for (hkStringMap<const hkClass *, hkContainerHeapAllocator>::Iterator i = m_map.getIterator(); m_map.isValid(i); i = m_map.getNext(i)) {
            classes.expandOne() = m_map.getValue(i);
        }
    }

protected:
    const char *m_name;
    hkStringMap<const hkClass *, hkContainerHeapAllocator> m_map;
};
