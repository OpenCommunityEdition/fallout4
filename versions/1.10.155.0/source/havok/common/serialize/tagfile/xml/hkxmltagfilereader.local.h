#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/system/io/iarchive/hkiarchive.h"
#include "havok/common/serialize/tagfile/binary/hkbinarytagfilecommon.h"

class hkDataArray;
class hkDataArray_Value;
class hkDataClassImpl;
class hkDataObject;
class hkDataObjectImpl;
class hkDataObject_Value;
class hkDataWorld;
class hkOstreamLogger;
class hkStreamReader;
struct hkContainerHeapAllocator;
struct hkDataClass_MemberInfo;
struct hkResult;
template <class T> class hkLocalArray;
namespace hkBinaryTagfile { struct Header; }

namespace  {

struct ReferenceInfo {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ReferenceInfo);
    ReferenceInfo();
    void remember(hkDataArray_Value);
    void remember(hkDataObject_Value);
    void assign();
    hkDataObjectImpl *m_object;
    hkArray<hkDataArray_Value, hkContainerHeapAllocator> m_arrayRefs;
    hkArray<hkDataObject_Value, hkContainerHeapAllocator> m_objectRefs;
};

struct Reader {
    struct ForwardReferences {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ForwardReferences);
        void remember(hkDataArray_Value);
        void remember(hkDataObject_Value);
        void assign(hkDataObject &);
        hkArray<hkDataArray_Value, hkContainerHeapAllocator> m_arrayRefs;
        hkArray<hkDataObject_Value, hkContainerHeapAllocator> m_objectRefs;
    };
    typedef hkDataObjectImpl ObjectImpl;
    typedef hkDataClassImpl ClassImpl;
    typedef hkPointerMap<int, hkDataObjectImpl *, hkContainerHeapAllocator> ReadObjects;
    typedef hkArray<hkDataClassImpl *, hkContainerHeapAllocator> ReadClasses;
    typedef hkPointerMap<int, ForwardReferences *, hkContainerHeapAllocator> ForwardReferenceMap;
    Reader(hkStreamReader *, hkDataWorld *);
    ~Reader();
    hkResult readHeader(hkBinaryTagfile::Header &);
    unsigned __int64 readInt64();
    unsigned __int64 readUint64();
    const char *readString();
    float readFloat();
    void readBitfield(int, hkLocalArray<unsigned char> &);
    void _readArrayInts(hkDataArray &, int);
    void _readArrayItems(hkDataArray &, int);
    void readBinaryValue(hkDataObject_Value, const hkDataClass_MemberInfo &);
    hkDataObject readObjectTopLevel(hkBinaryTagfile::TagType, const hkDataClassImpl *);
    hkResult readClass();
    hkDataObject readObjectTree();
    int m_tagfileVersion;
    hkIArchive m_ia;
    hkDataWorld *m_world;
    hkOstreamLogger *m_log;
    hkArray<hkDataClassImpl *, hkContainerHeapAllocator> m_classes;
    hkArray<char *, hkContainerHeapAllocator> m_prevStrings;
    int m_numPrevStringsStatic;
    hkArray<hkDataObjectImpl *, hkContainerHeapAllocator> m_rememberedObjects;
    hkPointerMap<int, ForwardReferences *, hkContainerHeapAllocator> m_forwardReferences;
};

}  // namespace
