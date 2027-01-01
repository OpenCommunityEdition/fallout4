#pragma once
#include "havok/common/base/container/string/hkstring.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkClass;
class hkPackfileHeader;
class hkPackfileSectionHeader;
class hkStreamReader;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkResult;
template <class T, class Allocator> class hkArray;

class hkPackfileHeader {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkPackfileHeader);
    static const hkClass &staticClass();
    hkPackfileHeader() {
        hkString::memSet(this, -1, sizeof(*this));
        m_magic[0] = 0x57e0e057;
        m_magic[1] = 0x10c0c010;
        m_contentsVersion[0] = 0;
        m_flags = 0;
    }

    hkPackfileSectionHeader *getSectionHeader(void *, int) const;
    const hkPackfileSectionHeader *getSectionHeader(const void *, int) const;
    hkResult readPredicates(hkStreamReader *, hkArray<unsigned short, hkContainerHeapAllocator> &) const;
    static hkResult readHeader(hkStreamReader *, hkPackfileHeader &);
    static const hkInternalClassMember Members[];
    int m_magic[2];
    int m_userTag;
    int m_fileVersion;
    unsigned char m_layoutRules[4];
    int m_numSections;
    int m_contentsSectionIndex;
    int m_contentsSectionOffset;
    int m_contentsClassNameSectionIndex;
    int m_contentsClassNameSectionOffset;
    char m_contentsVersion[16];
    int m_flags;
    unsigned short m_maxpredicate;
    unsigned short m_predicateArraySizePlusPadding;
};
