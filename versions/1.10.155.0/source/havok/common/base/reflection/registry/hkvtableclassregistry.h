#pragma once
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/object/hksingleton.h"

class hkClass;
class hkTypeInfo;
class hkVtableClassRegistry;
struct hkContainerHeapAllocator;
template <class T, class Allocator> class hkArray;

class hkVtableClassRegistry : public hkReferencedObject, public hkSingleton<hkVtableClassRegistry> {
public:
    virtual void registerVtable(const void *, const hkClass *);
    virtual const hkClass *getClassFromVtable(const void *vtable) { return m_map.getWithDefault(vtable, 0); }
    virtual const hkClass *getClassFromVirtualInstance(const void *object) const {
        return m_map.getWithDefault(*static_cast<const void *const *>(object), 0);
    }

    virtual void getClasses(hkArray<const hkClass *, hkContainerHeapAllocator> &) const;
    HK_DECLARE_CLASS_ALLOCATOR(hkVtableClassRegistry);
    hkVtableClassRegistry() {}
    void registerList(const hkTypeInfo *const *, const hkClass *const *);
    void merge(const hkVtableClassRegistry &);
protected:
    hkPointerMap<const void *, const hkClass *, hkContainerHeapAllocator> m_map;
};
