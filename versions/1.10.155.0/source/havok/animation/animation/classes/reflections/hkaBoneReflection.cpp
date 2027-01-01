#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/animation/animation/rig/hkabone.h"

extern const hkClass hkaBoneClass;
extern const hkTypeInfo hkaBoneTypeInfo;

static const hkInternalClassMember hkaBoneClass_Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaBone, m_name), 0},
    {"lockTranslation", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaBone, m_lockTranslation), 0},
};

const hkClass hkaBoneClass(
    "hkaBone",
    0,
    sizeof(hkaBone),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkaBoneClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkaBone::staticClass() {
    return hkaBoneClass;
}

static void finishLoadedObjecthkaBone(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkaBone(f);
}

static void cleanupLoadedObjecthkaBone(void *p) {
    static_cast<hkaBone *>(p)->~hkaBone();
}

const hkTypeInfo hkaBoneTypeInfo(
    "hkaBone",
    "!hkaBone",
    finishLoadedObjecthkaBone,
    cleanupLoadedObjecthkaBone,
    0,
    sizeof(hkaBone));
