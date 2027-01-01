#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/serialize/copier/hkobjectcopier.h"
#include "havok/common/serialize/serialize/hkobjectwriter.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkRelocationInfo;
class hkStreamWriter;
class hkStructureLayout;
struct hkContainerHeapAllocator;
struct hkResult;
template <class T, class U> class hkFlags;

class hkPlatformObjectWriter : public hkObjectWriter {
public:
    class Cache : public hkReferencedObject {
    public:
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        Cache(hkFinishLoadedObjectFlag);
        Cache();
        virtual ~Cache();
        hkClass * get(const hkClass *, const hkStructureLayout &);
        hkPointerMap<const void *, void *, hkContainerHeapAllocator> m_platformClassFromHostClass;  // 0x10
        hkPointerMap<const hkClass *, int, hkContainerHeapAllocator> m_platformClassComputed;  // 0x20
        hkArray<void *, hkContainerHeapAllocator> m_allocations;  // 0x30
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkPlatformObjectWriter(const hkStructureLayout &, hkPlatformObjectWriter::Cache *, hkFlags<hkObjectCopier::ObjectCopierFlagBits, unsigned int>);
    virtual ~hkPlatformObjectWriter();
    virtual hkResult writeObject(hkStreamWriter *, const void *, const hkClass &, hkRelocationInfo &);
    virtual hkResult writeRaw(hkStreamWriter *, const void *, int);
    const hkStructureLayout & getLayout() const;
protected:
    hkObjectCopier * m_copier;  // 0x10
    hkPlatformObjectWriter::Cache * m_cache;  // 0x18
};
