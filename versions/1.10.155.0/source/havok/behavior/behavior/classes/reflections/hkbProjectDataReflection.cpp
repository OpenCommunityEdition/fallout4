#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/project/hkbprojectdata.h"

extern const hkClass hkbProjectDataClass;
extern const hkClass hkbProjectStringDataClass;
extern const hkClassEnum *hkbTransitionEffectEventModeEnum;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbProjectDataTypeInfo;

static const hkInternalClassMember hkbProjectDataClass_Members[] = {
    {"worldUpWS", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbProjectData, m_worldUpWS), 0},
    {"stringData", &hkbProjectStringDataClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbProjectData, m_stringData), 0},
    {"defaultEventMode", 0, hkbTransitionEffectEventModeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkbProjectData, m_defaultEventMode), 0},
};

const hkClass hkbProjectDataClass(
    "hkbProjectData",
    &hkReferencedObjectClass,
    sizeof(hkbProjectData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbProjectDataClass_Members),
    3,
    0,
    0,
    0,
    2);

const hkClass &hkbProjectData::staticClass() {
    return hkbProjectDataClass;
}

static void finishLoadedObjecthkbProjectData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbProjectData(f);
}

static void cleanupLoadedObjecthkbProjectData(void *p) {
    static_cast<hkbProjectData *>(p)->~hkbProjectData();
}

static const void *getVtablehkbProjectData() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbProjectData)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbProjectData(f);
    return u.pointer;
}

const hkTypeInfo hkbProjectDataTypeInfo(
    "hkbProjectData",
    "!hkbProjectData",
    finishLoadedObjecthkbProjectData,
    cleanupLoadedObjecthkbProjectData,
    getVtablehkbProjectData(),
    sizeof(hkbProjectData));
