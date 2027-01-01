#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkResource;
class hkRootLevelContainer;
class hkStreamReader;
class hkTypeInfoRegistry;
struct hkContainerHeapAllocator;

class hkLoader : public hkReferencedObject {
public:
    virtual hkRootLevelContainer * load(const char *);
    virtual hkRootLevelContainer * load(hkStreamReader *);
    virtual hkRootLevelContainer * load(const char *, hkTypeInfoRegistry *);
    virtual hkRootLevelContainer * load(hkStreamReader *, hkTypeInfoRegistry *);
    virtual void * load(const char *, const hkClass &);
    virtual void * load(hkStreamReader *, const hkClass &);
    virtual void * load(const char *, const hkClass &, hkTypeInfoRegistry *);
    virtual void * load(hkStreamReader *, const hkClass &, hkTypeInfoRegistry *);
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 nbytes);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    virtual ~hkLoader();
    hkArray<hkResource *, hkContainerHeapAllocator> m_loadedData;  // 0x10
};
