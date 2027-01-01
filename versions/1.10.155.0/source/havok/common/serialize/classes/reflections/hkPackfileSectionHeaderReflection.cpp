#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/serialize/packfile/binary/hkpackfilesectionheader.h"

extern const hkClass hkPackfileSectionHeaderClass;
extern const hkTypeInfo hkPackfileSectionHeaderTypeInfo;

static const hkInternalClassMember hkPackfileSectionHeaderClass_Members[] = {
    {"sectionTag", 0, 0, hkClassMember::TYPE_CHAR, hkClassMember::TYPE_VOID, 19, 0, HK_OFFSET_OF(hkPackfileSectionHeader, m_sectionTag), 0},
    {"nullByte", 0, 0, hkClassMember::TYPE_CHAR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkPackfileSectionHeader, m_nullByte), 0},
    {"absoluteDataStart", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkPackfileSectionHeader, m_absoluteDataStart), 0},
    {"localFixupsOffset", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkPackfileSectionHeader, m_localFixupsOffset), 0},
    {"globalFixupsOffset", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkPackfileSectionHeader, m_globalFixupsOffset), 0},
    {"virtualFixupsOffset", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkPackfileSectionHeader, m_virtualFixupsOffset), 0},
    {"exportsOffset", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkPackfileSectionHeader, m_exportsOffset), 0},
    {"importsOffset", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkPackfileSectionHeader, m_importsOffset), 0},
    {"endOffset", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkPackfileSectionHeader, m_endOffset), 0},
    {"pad", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 4, 0, HK_OFFSET_OF(hkPackfileSectionHeader, m_pad), 0},
};

const hkClass hkPackfileSectionHeaderClass(
    "hkPackfileSectionHeader",
    0,
    sizeof(hkPackfileSectionHeader),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkPackfileSectionHeaderClass_Members),
    10,
    0,
    0,
    0,
    1);

const hkClass &hkPackfileSectionHeader::staticClass() {
    return hkPackfileSectionHeaderClass;
}

static void cleanupLoadedObjecthkPackfileSectionHeader(void *p) {
    static_cast<hkPackfileSectionHeader *>(p)->~hkPackfileSectionHeader();
}

const hkTypeInfo hkPackfileSectionHeaderTypeInfo(
    "hkPackfileSectionHeader",
    "!hkPackfileSectionHeader",
    0,
    cleanupLoadedObjecthkPackfileSectionHeader,
    0,
    sizeof(hkPackfileSectionHeader));
