#pragma once
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/object/hksingleton.h"

class hkTypeInfoRegistry;
struct hkContainerHeapAllocator;

class hkTypeInfoRegistry : public hkReferencedObject, public hkSingleton<hkTypeInfoRegistry> {
public:
    virtual void registerTypeInfo(const hkTypeInfo *info) { m_map.insert(info->getTypeName(), info); }
    virtual const hkTypeInfo *finishLoadedObject(void *object, const char *className) const {
        const hkTypeInfo *info = m_map.getWithDefault(className, 0);
        if (info) {
            info->finishLoadedObject(object, m_finishFlag);
            return info;
        }
        return 0;
    }

    virtual const hkTypeInfo *cleanupLoadedObject(void *object, const char *className) const {
        const hkTypeInfo *info = m_map.getWithDefault(className, 0);
        if (info) {
            info->cleanupLoadedObject(object);
        }
        return info;
    }

    virtual void merge(const hkTypeInfoRegistry &registry) {
        for (hkStringMap<const hkTypeInfo *, hkContainerHeapAllocator>::Iterator i = registry.m_map.getIterator(); registry.m_map.isValid(i); i = registry.m_map.getNext(i)) {
            m_map.insert(registry.m_map.getKey(i), registry.m_map.getValue(i));
        }
    }

    virtual const hkTypeInfo *getTypeInfo(const char *typeName) const { return m_map.getWithDefault(typeName, 0); }
    HK_DECLARE_CLASS_ALLOCATOR(hkTypeInfoRegistry);
    hkTypeInfoRegistry(int finishFlag, int informMemoryTracker) : m_finishFlag(finishFlag), m_informMemoryTracker(informMemoryTracker) {}
    void registerList(const hkTypeInfo *const *infos) {
        while (*infos) {
            registerTypeInfo(*infos);
            ++infos;
        }
    }

protected:
    hkStringMap<const hkTypeInfo *, hkContainerHeapAllocator> m_map;
    int m_finishFlag;
    int m_informMemoryTracker;
};
