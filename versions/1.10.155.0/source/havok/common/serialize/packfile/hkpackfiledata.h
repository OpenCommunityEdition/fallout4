#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/memory/memoryclasses/hkmemoryclasses.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/serialize/resource/hkresource.h"

class hkClassNameRegistry;
class hkTypeInfo;
class hkTypeInfoRegistry;
struct hkContainerHeapAllocator;
struct hkVariant;

class hkPackfileData : public hkResource {
public:
    struct Chunk {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Chunk);
        Chunk();
        Chunk(void *p, int n, HK_MEMORY_CLASS c) : pointer(p), numBytes(n), memClass(c) {}
        void *pointer;
        int numBytes;
        HK_MEMORY_CLASS memClass;
    };
    typedef hkPointerMap<void *, const char *, hkContainerHeapAllocator> TrackedObjectMap;
    typedef hkStringMap<const hkTypeInfo *, hkContainerHeapAllocator> TrackedTypeMap;
    HK_DECLARE_CLASS_ALLOCATOR(hkPackfileData);
    hkPackfileData(const hkClassNameRegistry *);
    virtual ~hkPackfileData();
    virtual void callDestructors();
    virtual void getImportsExports(hkArray<hkResource::Import, hkContainerHeapAllocator> &, hkArray<hkResource::Export, hkContainerHeapAllocator> &) const;
    virtual const char *getName() const { return m_name; }
    void setName(const char *);
    void disableDestructors() { m_destructorsEnabled = 0; }
    virtual void *getContentsPointer(const char *, const hkTypeInfoRegistry *) const;
    virtual const char *getContentsTypeName() const;
    void addAllocation(void *p) { m_memory.pushBack(p); }
    bool isDirty() const;
    void addChunk(void *p, int numBytes, HK_MEMORY_CLASS memClass) { m_chunks.pushBack(Chunk(p, numBytes, memClass)); }
    void trackObject(void *object, const char *typeName) { m_trackedObjects.insert(object, typeName); }
    void addExport(const char *, void *);
    void removeExport(void *);
    void addImport(const char *, void **);
    void removeImport(void **);
    void setContentsWithName(void *, const char *);
    void setPackfileClassNameRegistry(const hkClassNameRegistry *);
    unsigned int finishedObjects() const;
protected:
    void *m_topLevelObject;
    char *m_name;
    hkPointerMap<void *, const char *, hkContainerHeapAllocator> m_trackedObjects;
    hkStringMap<const hkTypeInfo *, hkContainerHeapAllocator> m_trackedTypes;
    hkRefPtr<const hkClassNameRegistry> m_packfileClassRegistry;
    unsigned int m_destructorsEnabled;
    hkArray<void *, hkContainerHeapAllocator> m_memory;
    hkArray<Chunk, hkContainerHeapAllocator> m_chunks;
    hkArray<hkResource::Export, hkContainerHeapAllocator> m_exports;
    hkArray<hkResource::Import, hkContainerHeapAllocator> m_imports;
    hkArray<hkVariant, hkContainerHeapAllocator> m_postFinishObjects;
};
