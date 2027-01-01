#pragma once
#include "havok/common/base/system/io/iarchive/hkiarchive.h"
#include "havok/common/serialize/tagfile/binary/hkbinarytagfilecommon.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"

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

namespace `anonymous-namespace' {

struct ReferenceInfo {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    ReferenceInfo();
    void remember(hkDataArray_Value);
    void remember(hkDataObject_Value);
    void assign();
    hkDataObjectImpl * m_object;  // 0x0
    hkArray<hkDataArray_Value, hkContainerHeapAllocator> m_arrayRefs;  // 0x8
    hkArray<hkDataObject_Value, hkContainerHeapAllocator> m_objectRefs;  // 0x18
};

struct Reader {
    struct ForwardReferences {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        void remember(hkDataArray_Value);
        void remember(hkDataObject_Value);
        void assign(hkDataObject &);
        hkArray<hkDataArray_Value, hkContainerHeapAllocator> m_arrayRefs;  // 0x0
        hkArray<hkDataObject_Value, hkContainerHeapAllocator> m_objectRefs;  // 0x10
    };
    typedef hkDataObjectImpl ObjectImpl;
    typedef hkDataClassImpl ClassImpl;
    typedef hkPointerMap<int, hkDataObjectImpl *, hkContainerHeapAllocator> ReadObjects;
    typedef hkArray<hkDataClassImpl *, hkContainerHeapAllocator> ReadClasses;
    typedef hkPointerMap<int, Reader::ForwardReferences *, hkContainerHeapAllocator> ForwardReferenceMap;
    Reader(hkStreamReader *, hkDataWorld *);
    ~Reader();
    hkResult readHeader(hkBinaryTagfile::Header &);
    unsigned __int64 readInt64();
    unsigned __int64 readUint64();
    const char * readString();
    float readFloat();
    void readBitfield(int, hkLocalArray<unsigned char> &);
    void _readArrayInts(hkDataArray &, int);
    void _readArrayItems(hkDataArray &, int);
    void readBinaryValue(hkDataObject_Value, const hkDataClass_MemberInfo &);
    hkDataObject readObjectTopLevel(hkBinaryTagfile::TagType, const hkDataClassImpl *);
    hkResult readClass();
    hkDataObject readObjectTree();
    int m_tagfileVersion;  // 0x0
    hkIArchive m_ia;  // 0x8
    hkDataWorld * m_world;  // 0x28
    hkOstreamLogger * m_log;  // 0x30
    hkArray<hkDataClassImpl *, hkContainerHeapAllocator> m_classes;  // 0x38
    hkArray<char *, hkContainerHeapAllocator> m_prevStrings;  // 0x48
    int m_numPrevStringsStatic;  // 0x58
    hkArray<hkDataObjectImpl *, hkContainerHeapAllocator> m_rememberedObjects;  // 0x60
    hkPointerMap<int, Reader::ForwardReferences *, hkContainerHeapAllocator> m_forwardReferences;  // 0x70
};

}  // namespace `anonymous-namespace'
