#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/project/hkbprojectstringdata.h"

extern const hkClass hkbProjectStringDataClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbProjectStringDataTypeInfo;

static const hkInternalClassMember hkbProjectStringDataClass_Members[] = {
    {"animationFilenames", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRINGPTR, 0, 0, HK_OFFSET_OF(hkbProjectStringData, m_animationFilenames), 0},
    {"behaviorFilenames", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRINGPTR, 0, 0, HK_OFFSET_OF(hkbProjectStringData, m_behaviorFilenames), 0},
    {"characterFilenames", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRINGPTR, 0, 0, HK_OFFSET_OF(hkbProjectStringData, m_characterFilenames), 0},
    {"eventNames", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRINGPTR, 0, 0, HK_OFFSET_OF(hkbProjectStringData, m_eventNames), 0},
    {"animationPath", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbProjectStringData, m_animationPath), 0},
    {"behaviorPath", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbProjectStringData, m_behaviorPath), 0},
    {"characterPath", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbProjectStringData, m_characterPath), 0},
    {"scriptsPath", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbProjectStringData, m_scriptsPath), 0},
    {"fullPathToSource", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbProjectStringData, m_fullPathToSource), 0},
    {"rootPath", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbProjectStringData, m_rootPath), 0},
};

const hkClass hkbProjectStringDataClass(
    "hkbProjectStringData",
    &hkReferencedObjectClass,
    sizeof(hkbProjectStringData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbProjectStringDataClass_Members),
    10,
    0,
    0,
    0,
    2);

const hkClass &hkbProjectStringData::staticClass() {
    return hkbProjectStringDataClass;
}

static void finishLoadedObjecthkbProjectStringData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbProjectStringData(f);
}

static void cleanupLoadedObjecthkbProjectStringData(void *p) {
    static_cast<hkbProjectStringData *>(p)->~hkbProjectStringData();
}

static const void *getVtablehkbProjectStringData() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbProjectStringData)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbProjectStringData(f);
    return u.pointer;
}

const hkTypeInfo hkbProjectStringDataTypeInfo(
    "hkbProjectStringData",
    "!hkbProjectStringData",
    finishLoadedObjecthkbProjectStringData,
    cleanupLoadedObjecthkbProjectStringData,
    getVtablehkbProjectStringData(),
    sizeof(hkbProjectStringData));
