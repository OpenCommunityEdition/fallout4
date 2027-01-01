#pragma once
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/serialize/serialize/platform/hkplatformobjectwriter.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/serialize/packfile/hkpackfilewriter.h"

class hkClass;
class hkPackfileSectionHeader;
class hkRelocationInfo;
class hkStreamWriter;
struct hkContainerHeapAllocator;
struct hkResult;

class hkBinaryPackfileWriter : public hkPackfileWriter {
public:
    struct SaveContext {
        SaveContext(const hkPackfileWriter::Options &);
        const hkPackfileWriter::Options & m_options;  // 0x0
        hkArray<hkPackfileSectionHeader, hkContainerHeapAllocator> m_sectionHeaders;  // 0x8
        hkArray<WriteLocation, hkContainerHeapAllocator> m_locations;  // 0x18
        hkStreamWriter * m_stream;  // 0x28
        hkPlatformObjectWriter m_writer;  // 0x30
        hkStringMap<int, hkContainerHeapAllocator> m_usedClassNames;  // 0x50
        hkArray<hkRelocationInfo, hkContainerHeapAllocator> m_relocsBySect;  // 0x68
        hkBool m_endianSwapRequired;  // 0x78
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkBinaryPackfileWriter(const hkPackfileWriter::Options &);
    virtual ~hkBinaryPackfileWriter();
    virtual hkResult save(hkStreamWriter *, const hkPackfileWriter::Options &);
private:
    void writeClassName(hkBinaryPackfileWriter::SaveContext &, const hkClass &, int);
    void fillSectionTags(hkBinaryPackfileWriter::SaveContext &);
    void writeAllObjects(hkBinaryPackfileWriter::SaveContext &);
    void doDeferredWrites(hkBinaryPackfileWriter::SaveContext &, int);
public:
    static const unsigned int CURRENT_FILE_VERSION;
    static const char * SECTION_TAG_CLASSNAMES;
private:
    hkBool m_writeSerializeIgnore;  // 0x138
};
