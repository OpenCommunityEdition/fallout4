#pragma once

class hkClass;
class hkPackfileHeader;
class hkPackfileSectionHeader;
class hkStreamReader;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkResult;
template <class T, class U> class hkArray;

class hkPackfileHeader {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkPackfileHeader();
    hkPackfileSectionHeader * getSectionHeader(void *, int) const;
    const hkPackfileSectionHeader * getSectionHeader(const void *, int) const;
    hkResult readPredicates(hkStreamReader *, hkArray<unsigned short, hkContainerHeapAllocator> &) const;
    static hkResult readHeader(hkStreamReader *, hkPackfileHeader &);
    static const hkInternalClassMember Members[0];
    int m_magic[2];  // 0x0
    int m_userTag;  // 0x8
    int m_fileVersion;  // 0xc
    unsigned char m_layoutRules[4];  // 0x10
    int m_numSections;  // 0x14
    int m_contentsSectionIndex;  // 0x18
    int m_contentsSectionOffset;  // 0x1c
    int m_contentsClassNameSectionIndex;  // 0x20
    int m_contentsClassNameSectionOffset;  // 0x24
    char m_contentsVersion[16];  // 0x28
    int m_flags;  // 0x38
    unsigned short m_maxpredicate;  // 0x3c
    unsigned short m_predicateArraySizePlusPadding;  // 0x3e
};
