#pragma once
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/memory/memoryclasses/hkmemoryclasses.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/serialize/resource/hkresource.h"

class hkClassNameRegistry;
class hkTypeInfo;
class hkTypeInfoRegistry;
struct hkContainerHeapAllocator;
struct hkVariant;

class hkPackfileData : public hkResource {
public:
    struct Chunk {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        Chunk();
        Chunk(void *, int, HK_MEMORY_CLASS);
        void * pointer;  // 0x0
        int numBytes;  // 0x8
        HK_MEMORY_CLASS memClass;  // 0xc
    };
    typedef hkPointerMap<void *, const char *, hkContainerHeapAllocator> TrackedObjectMap;
    typedef hkStringMap<const hkTypeInfo *, hkContainerHeapAllocator> TrackedTypeMap;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkPackfileData(const hkClassNameRegistry *);
    virtual ~hkPackfileData();
    virtual void callDestructors();
    virtual void getImportsExports(hkArray<hkResource::Import, hkContainerHeapAllocator> &, hkArray<hkResource::Export, hkContainerHeapAllocator> &) const;
    virtual const char * getName() const;
    void setName(const char *);
    void disableDestructors();
    virtual void * getContentsPointer(const char *, const hkTypeInfoRegistry *) const;
    virtual const char * getContentsTypeName() const;
    void addAllocation(void *);
    bool isDirty() const;
    void addChunk(void *, int, HK_MEMORY_CLASS);
    void trackObject(void *, const char *);
    void addExport(const char *, void *);
    void removeExport(void *);
    void addImport(const char *, void **);
    void removeImport(void **);
    void setContentsWithName(void *, const char *);
    void setPackfileClassNameRegistry(const hkClassNameRegistry *);
    unsigned int finishedObjects() const;
protected:
    void * m_topLevelObject;  // 0x10
    char * m_name;  // 0x18
    hkPointerMap<void *, const char *, hkContainerHeapAllocator> m_trackedObjects;  // 0x20
    hkStringMap<const hkTypeInfo *, hkContainerHeapAllocator> m_trackedTypes;  // 0x30
    hkRefPtr<const hkClassNameRegistry> m_packfileClassRegistry;  // 0x48
    unsigned int m_destructorsEnabled;  // 0x50
    hkArray<void *, hkContainerHeapAllocator> m_memory;  // 0x58
    hkArray<hkPackfileData::Chunk, hkContainerHeapAllocator> m_chunks;  // 0x68
    hkArray<hkResource::Export, hkContainerHeapAllocator> m_exports;  // 0x78
    hkArray<hkResource::Import, hkContainerHeapAllocator> m_imports;  // 0x88
    hkArray<hkVariant, hkContainerHeapAllocator> m_postFinishObjects;  // 0x98
};
