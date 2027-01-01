#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/object/hksingleton.h"

class hkClass;
class hkTypeInfo;
class hkVtableClassRegistry;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class hkVtableClassRegistry : public hkReferencedObject, public hkSingleton<hkVtableClassRegistry> {
public:
    virtual void registerVtable(const void *, const hkClass *);
    virtual const hkClass * getClassFromVtable(const void *);
    virtual const hkClass * getClassFromVirtualInstance(const void *) const;
    virtual void getClasses(hkArray<const hkClass *, hkContainerHeapAllocator> &) const;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkVtableClassRegistry();
    void registerList(const hkTypeInfo * const *, const hkClass * const *);
    void merge(const hkVtableClassRegistry &);
protected:
    hkPointerMap<const void *, const hkClass *, hkContainerHeapAllocator> m_map;  // 0x10
};
