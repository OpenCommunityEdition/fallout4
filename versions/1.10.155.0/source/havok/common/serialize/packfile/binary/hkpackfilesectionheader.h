#pragma once
#include "havok/source/common/serialize/resource/hkresource.h"

class hkClass;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
template <class T, class U> class hkArray;

class hkPackfileSectionHeader {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkPackfileSectionHeader();
    void * getStart(void *);
    int getDataSize() const;
    int getLocalSize() const;
    int getGlobalSize() const;
    int getFinishSize() const;
    int getExportsSize() const;
    int getImportsSize() const;
    void getExports(const void *, hkArray<hkResource::Export, hkContainerHeapAllocator> &) const;
    void getImports(const void *, hkArray<hkResource::Import, hkContainerHeapAllocator> &) const;
    static const hkInternalClassMember Members[0];
    char m_sectionTag[19];  // 0x0
    char m_nullByte;  // 0x13
    int m_absoluteDataStart;  // 0x14
    int m_localFixupsOffset;  // 0x18
    int m_globalFixupsOffset;  // 0x1c
    int m_virtualFixupsOffset;  // 0x20
    int m_exportsOffset;  // 0x24
    int m_importsOffset;  // 0x28
    int m_endOffset;  // 0x2c
    int m_pad[4];  // 0x30
};
