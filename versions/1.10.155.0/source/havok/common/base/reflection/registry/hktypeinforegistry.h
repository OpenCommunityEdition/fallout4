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
    virtual const hkTypeInfo *finishLoadedObject(void *, const char *) const;
    virtual const hkTypeInfo *cleanupLoadedObject(void *, const char *) const;
    virtual void merge(const hkTypeInfoRegistry &);
    virtual const hkTypeInfo *getTypeInfo(const char *typeName) const { return m_map.getWithDefault(typeName, 0); }
    HK_DECLARE_CLASS_ALLOCATOR(hkTypeInfoRegistry);
    hkTypeInfoRegistry(int, int);
    void registerList(const hkTypeInfo *const *);
protected:
    hkStringMap<const hkTypeInfo *, hkContainerHeapAllocator> m_map;
    int m_finishFlag;
    int m_informMemoryTracker;
};
