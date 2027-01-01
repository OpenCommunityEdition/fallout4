#pragma once
#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/system/io/oarchive/hkoarchive.h"
#include "havok/common/serialize/data/hkdataobjectdeclarations.h"
#include "havok/common/serialize/typemanager/hktypemanager.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/serialize/tagfile/hktagfilewriter.h"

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

namespace `anonymous-namespace' {

struct Writer {
    struct HandleOps {
        static unsigned int hash(const hkDataObject_Handle &, unsigned int);
        static void invalidate(hkDataObject_Handle &);
        static unsigned int isValid(hkDataObject_Handle &);
        static unsigned int equal(const hkDataObject_Handle &, const hkDataObject_Handle &);
    };
    struct ObjectDetails {
        hkDataObject_Handle handle;  // 0x0
        int bitfieldStartIndex;  // 0x10
        int objectRememberTag;  // 0x14
    };
    struct MemberWriteFlags {
        MemberWriteFlags(int);
        int getNumBytes() const;
        void fromBytes(const unsigned char *, int);
        void toBytes(unsigned char *);
        unsigned char & memberInteresting(int);
        unsigned int isOk() const;
        hkArray<unsigned char, hkContainerTempAllocator> m_flags;  // 0x0
    };
    struct TodoItem {
        void set(const hkDataObject_Handle &, unsigned int);
        hkDataObject_Handle handle;  // 0x0
        unsigned int isStruct;  // 0x10
    };
    class ListenerCache {
    public:
        ListenerCache(hkTagfileWriter::AddDataObjectListener *);
        ~ListenerCache();
        hkDataObject getCachedDataObject(const hkDataObject &);
        hkDataObject callListenerAndCache(const hkDataObject &);
    private:
        hkTagfileWriter::AddDataObjectListener * m_listener;  // 0x0
        hkMap<hkDataObject_Handle, int, Writer::HandleOps, hkContainerHeapAllocator> m_indexFromHandle;  // 0x8
        hkArray<hkDataObject *, hkContainerTempAllocator> m_cachedObjects;  // 0x18
    };
    typedef hkDataObjectImpl ObjectImpl;
    typedef hkDataClassImpl ClassImpl;
    typedef hkMap<hkDataObject_Handle, int, Writer::HandleOps, hkContainerHeapAllocator> DoneObjects;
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
    void scanArray(hkDataArray &, hkArray<Writer::TodoItem, hkContainerTempAllocator> &, unsigned int);
    void scanObjectForPointers(const hkDataObject &, hkArray<Writer::TodoItem, hkContainerTempAllocator> &, unsigned int);
    void scanObjectTree(const hkDataWorld *, const hkDataObject &, unsigned int);
    void _writeArrayItems(const hkDataArray &, int);
    void writeBinaryValue(const hkDataObject_Value &, const hkDataClass_MemberInfo &);
    void writeObjectReference(const hkDataObject &);
    void writeObjectReal(const hkDataObject &);
    void writeStructReal(const hkDataObject &);
    void _writeMembersCommon(const hkDataObject &, const `anonymous-namespace'::Writer::ObjectDetails &);
    void writeHeader();
    hkResult writeObjectTree(const hkDataObject &);
    hkOArchive m_oa;  // 0x0
    hkStringMap<int, hkContainerHeapAllocator> m_writtenStrings;  // 0x20
    hkStringMap<int, hkContainerHeapAllocator> m_doneClasses;  // 0x38
    int m_currentRememberTag;  // 0x50
    hkMap<hkDataObject_Handle, int, Writer::HandleOps, hkContainerHeapAllocator> m_detailIndexFromObject;  // 0x58
    hkArray<unsigned char, hkContainerTempAllocator> m_bitfieldBuf;  // 0x68
    hkArray<Writer::ObjectDetails, hkContainerTempAllocator> m_details;  // 0x78
    `anonymous-namespace'::Writer::ListenerCache m_listenerCache;  // 0x88
    hkOstreamLogger * m_log;  // 0xb0
    const hkTagfileWriter::Options & m_options;  // 0xb8
};

}  // namespace `anonymous-namespace'
