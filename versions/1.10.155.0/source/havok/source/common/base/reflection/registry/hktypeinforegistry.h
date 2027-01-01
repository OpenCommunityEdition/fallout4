#pragma once
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/object/hksingleton.h"

class hkTypeInfo;
class hkTypeInfoRegistry;
struct hkContainerHeapAllocator;

class hkTypeInfoRegistry : public hkReferencedObject, public hkSingleton<hkTypeInfoRegistry> {
public:
    virtual void registerTypeInfo(const hkTypeInfo *);
    virtual const hkTypeInfo * finishLoadedObject(void *, const char *) const;
    virtual const hkTypeInfo * cleanupLoadedObject(void *, const char *) const;
    virtual void merge(const hkTypeInfoRegistry &);
    virtual const hkTypeInfo * getTypeInfo(const char *) const;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkTypeInfoRegistry(int, int);
    void registerList(const hkTypeInfo * const *);
protected:
    hkStringMap<const hkTypeInfo *, hkContainerHeapAllocator> m_map;  // 0x10
    int m_finishFlag;  // 0x28
    int m_informMemoryTracker;  // 0x2c
};
