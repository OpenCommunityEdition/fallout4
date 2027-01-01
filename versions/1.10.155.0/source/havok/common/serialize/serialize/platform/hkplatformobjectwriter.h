#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/serialize/copier/hkobjectcopier.h"
#include "havok/common/serialize/serialize/hkobjectwriter.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkRelocationInfo;
class hkStreamWriter;
class hkStructureLayout;
struct hkContainerHeapAllocator;
struct hkResult;
template <class BITS, class STORAGE> class hkFlags;

class hkPlatformObjectWriter : public hkObjectWriter {
public:
    class Cache : public hkReferencedObject {
    public:
        HK_DECLARE_CLASS_ALLOCATOR(Cache);
        Cache(hkFinishLoadedObjectFlag);
        Cache();
        virtual ~Cache();
        hkClass *get(const hkClass *, const hkStructureLayout &);
        hkPointerMap<const void *, void *, hkContainerHeapAllocator> m_platformClassFromHostClass;
        hkPointerMap<const hkClass *, int, hkContainerHeapAllocator> m_platformClassComputed;
        hkArray<void *, hkContainerHeapAllocator> m_allocations;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkPlatformObjectWriter);
    hkPlatformObjectWriter(const hkStructureLayout &, Cache *, hkFlags<hkObjectCopier::ObjectCopierFlagBits, unsigned int>);
    virtual ~hkPlatformObjectWriter();
    virtual hkResult writeObject(hkStreamWriter *, const void *, const hkClass &, hkRelocationInfo &);
    virtual hkResult writeRaw(hkStreamWriter *, const void *, int);
    const hkStructureLayout &getLayout() const;
protected:
    hkObjectCopier *m_copier;
    Cache *m_cache;
};
