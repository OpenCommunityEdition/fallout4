#pragma once
#include "havok/common/base/container/string/hkstring.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/serialize/resource/hkresource.h"

class hkClass;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
template <class T, class Allocator> class hkArray;

class hkPackfileSectionHeader {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkPackfileSectionHeader);
    static const hkClass &staticClass();
    hkPackfileSectionHeader() { hkString::memSet(this, 0, 8); }
    void *getStart(void *);
    int getDataSize() const { return m_localFixupsOffset; }
    int getLocalSize() const { return m_globalFixupsOffset - m_localFixupsOffset; }
    int getGlobalSize() const { return m_virtualFixupsOffset - m_globalFixupsOffset; }
    int getFinishSize() const { return m_exportsOffset - m_virtualFixupsOffset; }
    int getExportsSize() const { return m_importsOffset - m_exportsOffset; }
    int getImportsSize() const { return m_endOffset - m_importsOffset; }
    void getExports(const void *, hkArray<hkResource::Export, hkContainerHeapAllocator> &) const;
    void getImports(const void *, hkArray<hkResource::Import, hkContainerHeapAllocator> &) const;
    static const hkInternalClassMember Members[];
    char m_sectionTag[19];
    char m_nullByte;
    int m_absoluteDataStart;
    int m_localFixupsOffset;
    int m_globalFixupsOffset;
    int m_virtualFixupsOffset;
    int m_exportsOffset;
    int m_importsOffset;
    int m_endOffset;
    int m_pad[4];
};
