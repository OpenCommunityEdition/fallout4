#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/serialize/packfile/binary/hkpackfileheader.h"

extern const hkClass hkPackfileHeaderClass;
extern const hkTypeInfo hkPackfileHeaderTypeInfo;

static const hkInternalClassMember hkPackfileHeaderClass_Members[] = {
    {"magic", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 2, 0, HK_OFFSET_OF(hkPackfileHeader, m_magic), 0},
    {"userTag", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkPackfileHeader, m_userTag), 0},
    {"fileVersion", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkPackfileHeader, m_fileVersion), 0},
    {"layoutRules", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 4, 0, HK_OFFSET_OF(hkPackfileHeader, m_layoutRules), 0},
    {"numSections", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkPackfileHeader, m_numSections), 0},
    {"contentsSectionIndex", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkPackfileHeader, m_contentsSectionIndex), 0},
    {"contentsSectionOffset", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkPackfileHeader, m_contentsSectionOffset), 0},
    {"contentsClassNameSectionIndex", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkPackfileHeader, m_contentsClassNameSectionIndex), 0},
    {"contentsClassNameSectionOffset", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkPackfileHeader, m_contentsClassNameSectionOffset), 0},
    {"contentsVersion", 0, 0, hkClassMember::TYPE_CHAR, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hkPackfileHeader, m_contentsVersion), 0},
    {"flags", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkPackfileHeader, m_flags), 0},
    {"maxpredicate", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkPackfileHeader, m_maxpredicate), 0},
    {"predicateArraySizePlusPadding", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkPackfileHeader, m_predicateArraySizePlusPadding), 0},
};

const hkClass hkPackfileHeaderClass(
    "hkPackfileHeader",
    0,
    sizeof(hkPackfileHeader),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkPackfileHeaderClass_Members),
    13,
    0,
    0,
    0,
    2);

const hkClass &hkPackfileHeader::staticClass() {
    return hkPackfileHeaderClass;
}

static void cleanupLoadedObjecthkPackfileHeader(void *p) {
    static_cast<hkPackfileHeader *>(p)->~hkPackfileHeader();
}

const hkTypeInfo hkPackfileHeaderTypeInfo(
    "hkPackfileHeader",
    "!hkPackfileHeader",
    0,
    cleanupLoadedObjecthkPackfileHeader,
    0,
    sizeof(hkPackfileHeader));
