#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/serialize/data/hkdataobjectdeclarations.h"
#include "havok/common/serialize/tagfile/hktagfilewriter.h"

class hkDataArray;
class hkDataClass;
class hkDataObject;
class hkOstream;
class hkStreamWriter;
struct hkContainerDebugAllocator;
struct hkContainerHeapAllocator;
struct hkDataObject_Handle;

namespace  {

struct Indenter {
    Indenter();
    const char *get() const;
    void left();
    void right();
    void clear();
    hkArray<char, hkContainerDebugAllocator> m_array;
};

struct HandleOps {
    static unsigned int hash(const hkDataObject_Handle &, unsigned int);
    static void invalidate(hkDataObject_Handle &);
    static unsigned int isValid(hkDataObject_Handle &);
    static unsigned int equal(const hkDataObject_Handle &, const hkDataObject_Handle &);
};

class SeenObjects {
public:
    struct Details {
        Details();
        hkDataObject_Handle m_handle;
        int m_index;
    };
    typedef hkMap<hkDataObject_Handle, int, HandleOps, hkContainerHeapAllocator> ObjectMap;
    typedef hkStringMap<int, hkContainerHeapAllocator> ClassMap;
    SeenObjects(hkTagfileWriter::AddDataObjectListener *);
    void scanObject(const hkDataObject &);
    int getObjectId(const hkDataObject &) const;
    void scanObjectMembers(const hkDataObject &);
    hkDataObject callListenerAndCache(const hkDataObject &);
    void addClass(const hkDataClass &);
    const hkArray<hkDataClass, hkContainerHeapAllocator> &getClasses() const;
    const hkArray<hkDataObject_Handle, hkContainerHeapAllocator> &getObjects() const;
private:
    hkMap<hkDataObject_Handle, int, HandleOps, hkContainerHeapAllocator> m_objectIndexFromHandle;
    hkArray<hkDataObject_Handle, hkContainerHeapAllocator> m_objects;
    hkTagfileWriter::AddDataObjectListener *m_listener;
    hkArray<hkDataObject, hkContainerHeapAllocator> m_cachedObjects;
    hkArray<hkDataClass, hkContainerHeapAllocator> m_classes;
    hkStringMap<int, hkContainerHeapAllocator> m_classIndexFromName;
};

struct Context {
    Context(hkTagfileWriter::AddDataObjectListener *, const hkTagfileWriter::Options &);
    void writeClass(const hkDataClass &, hkOstream &);
    void setContents(const hkDataObject &);
    void writeFloat(hkOstream &, float);
    void writeReals(hkOstream &, const float *, int);
    void writeArray(const hkDataArray &, hkOstream &);
    void writeObjectMembers(const hkDataObject &, hkOstream &);
    void writeObject(const hkDataObject &, hkOstream &);
    void writeFile(const hkDataObject &, hkStreamWriter *);
    Indenter m_indenter;
    SeenObjects m_seenObjects;
    const hkTagfileWriter::Options &m_options;
};

}  // namespace
