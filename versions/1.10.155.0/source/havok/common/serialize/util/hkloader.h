#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkResource;
class hkRootLevelContainer;
class hkStreamReader;
class hkTypeInfoRegistry;
struct hkContainerHeapAllocator;

class hkLoader : public hkReferencedObject {
public:
    virtual hkRootLevelContainer *load(const char *);
    virtual hkRootLevelContainer *load(hkStreamReader *);
    virtual hkRootLevelContainer *load(const char *, hkTypeInfoRegistry *);
    virtual hkRootLevelContainer *load(hkStreamReader *, hkTypeInfoRegistry *);
    virtual void *load(const char *, const hkClass &);
    virtual void *load(hkStreamReader *, const hkClass &);
    virtual void *load(const char *, const hkClass &, hkTypeInfoRegistry *);
    virtual void *load(hkStreamReader *, const hkClass &, hkTypeInfoRegistry *);
    HK_DECLARE_CLASS_ALLOCATOR(hkLoader);
    virtual ~hkLoader();
    hkArray<hkResource *, hkContainerHeapAllocator> m_loadedData;
};
