#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/system/io/oarchive/hkoarchive.h"
#include "havok/common/serialize/data/hkdataobjectdeclarations.h"
#include "havok/common/serialize/tagfile/hktagfilewriter.h"
#include "havok/common/serialize/typemanager/hktypemanager.h"

class hkDataArray;
class hkDataClass;
class hkDataClassImpl;
class hkDataObject;
class hkDataObjectImpl;
class hkDataObject_Value;
class hkDataWorld;
class hkOstreamLogger;
class hkStreamWriter;
struct hkContainerHeapAllocator;
struct hkContainerTempAllocator;
struct hkDataClass_MemberInfo;
struct hkResult;

namespace  {

struct Writer {
    struct HandleOps {
        static unsigned int hash(const hkDataObject_Handle &, unsigned int);
        static void invalidate(hkDataObject_Handle &);
        static unsigned int isValid(hkDataObject_Handle &);
        static unsigned int equal(const hkDataObject_Handle &, const hkDataObject_Handle &);
    };
    struct ObjectDetails {
        hkDataObject_Handle handle;
        int bitfieldStartIndex;
        int objectRememberTag;
    };
    struct MemberWriteFlags {
        MemberWriteFlags(int);
        int getNumBytes() const;
        void fromBytes(const unsigned char *, int);
        void toBytes(unsigned char *);
        unsigned char &memberInteresting(int);
        unsigned int isOk() const;
        hkArray<unsigned char, hkContainerTempAllocator> m_flags;
    };
    struct TodoItem {
        void set(const hkDataObject_Handle &, unsigned int);
        hkDataObject_Handle handle;
        unsigned int isStruct;
    };
    class ListenerCache {
    public:
        ListenerCache(hkTagfileWriter::AddDataObjectListener *);
        ~ListenerCache();
        hkDataObject getCachedDataObject(const hkDataObject &);
        hkDataObject callListenerAndCache(const hkDataObject &);
    private:
        hkTagfileWriter::AddDataObjectListener *m_listener;
        hkMap<hkDataObject_Handle, int, HandleOps, hkContainerHeapAllocator> m_indexFromHandle;
        hkArray<hkDataObject *, hkContainerTempAllocator> m_cachedObjects;
    };
    typedef hkDataObjectImpl ObjectImpl;
    typedef hkDataClassImpl ClassImpl;
    typedef hkMap<hkDataObject_Handle, int, HandleOps, hkContainerHeapAllocator> DoneObjects;
    typedef hkStringMap<int, hkContainerHeapAllocator> DoneClasses;
    Writer(hkStreamWriter *, hkTagfileWriter::AddDataObjectListener *, const hkTagfileWriter::Options &);
    ~Writer();
    void writeInt(__int64);
    void writeString(const char *);
    void writeFloat(float);
    void writeFloatArray(const double *, int);
    void writeFloatArray(const float *, int);
    int getWrittenClassId(const hkDataClass &);
    int writeClass(const hkDataClass &);
    unsigned int mayContainPointers(hkTypeManager::Type *);
    void scanArray(hkDataArray &, hkArray<TodoItem, hkContainerTempAllocator> &, unsigned int);
    void scanObjectForPointers(const hkDataObject &, hkArray<TodoItem, hkContainerTempAllocator> &, unsigned int);
    void scanObjectTree(const hkDataWorld *, const hkDataObject &, unsigned int);
    void _writeArrayItems(const hkDataArray &, int);
    void writeBinaryValue(const hkDataObject_Value &, const hkDataClass_MemberInfo &);
    void writeObjectReference(const hkDataObject &);
    void writeObjectReal(const hkDataObject &);
    void writeStructReal(const hkDataObject &);
    void _writeMembersCommon(const hkDataObject &, const ObjectDetails &);
    void writeHeader();
    hkResult writeObjectTree(const hkDataObject &);
    hkOArchive m_oa;
    hkStringMap<int, hkContainerHeapAllocator> m_writtenStrings;
    hkStringMap<int, hkContainerHeapAllocator> m_doneClasses;
    int m_currentRememberTag;
    hkMap<hkDataObject_Handle, int, HandleOps, hkContainerHeapAllocator> m_detailIndexFromObject;
    hkArray<unsigned char, hkContainerTempAllocator> m_bitfieldBuf;
    hkArray<ObjectDetails, hkContainerTempAllocator> m_details;
    ListenerCache m_listenerCache;
    hkOstreamLogger *m_log;
    const hkTagfileWriter::Options &m_options;
};

}  // namespace
