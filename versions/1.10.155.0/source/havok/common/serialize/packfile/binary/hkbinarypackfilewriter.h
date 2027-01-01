#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/serialize/packfile/binary/hkbinarypackfilewriter.local.h"
#include "havok/common/serialize/packfile/hkpackfilewriter.h"
#include "havok/common/serialize/serialize/platform/hkplatformobjectwriter.h"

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
        const hkPackfileWriter::Options &m_options;
        hkArray<hkPackfileSectionHeader, hkContainerHeapAllocator> m_sectionHeaders;
        hkArray<WriteLocation, hkContainerHeapAllocator> m_locations;
        hkStreamWriter *m_stream;
        hkPlatformObjectWriter m_writer;
        hkStringMap<int, hkContainerHeapAllocator> m_usedClassNames;
        hkArray<hkRelocationInfo, hkContainerHeapAllocator> m_relocsBySect;
        hkBool m_endianSwapRequired;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkBinaryPackfileWriter);
    hkBinaryPackfileWriter(const hkPackfileWriter::Options &);
    virtual ~hkBinaryPackfileWriter();
    virtual hkResult save(hkStreamWriter *, const hkPackfileWriter::Options &);
private:
    void writeClassName(SaveContext &, const hkClass &, int);
    void fillSectionTags(SaveContext &);
    void writeAllObjects(SaveContext &);
    void doDeferredWrites(SaveContext &, int);
public:
    static const unsigned int CURRENT_FILE_VERSION;
    static const char *SECTION_TAG_CLASSNAMES;
private:
    hkBool m_writeSerializeIgnore;
};
