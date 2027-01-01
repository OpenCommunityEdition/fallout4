#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/cloth/cloth/action/simplewind/hclsimplewindaction.h"

extern const hkClass hclSimpleWindActionClass;
extern const hkClass hclActionClass;
extern const hkTypeInfo hclSimpleWindActionTypeInfo;

const hkInternalClassMember hclSimpleWindAction::Members[] = {
    {"windDirection", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimpleWindAction, m_windDirection), 0},
    {"windMinSpeed", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimpleWindAction, m_windMinSpeed), 0},
    {"windMaxSpeed", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimpleWindAction, m_windMaxSpeed), 0},
    {"windFrequency", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimpleWindAction, m_windFrequency), 0},
    {"maximumDrag", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimpleWindAction, m_maximumDrag), 0},
    {"airVelocity", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimpleWindAction, m_airVelocity), 0},
    {"currentTime", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimpleWindAction, m_currentTime), 0},
};

const hkClass hclSimpleWindActionClass(
    "hclSimpleWindAction",
    &hclActionClass,
    sizeof(hclSimpleWindAction),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclSimpleWindAction::Members),
    7,
    0,
    0,
    0,
    0);

const hkClass &hclSimpleWindAction::staticClass() {
    return hclSimpleWindActionClass;
}

static void finishLoadedObjecthclSimpleWindAction(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclSimpleWindAction(f);
}

static void cleanupLoadedObjecthclSimpleWindAction(void *p) {
    static_cast<hclSimpleWindAction *>(p)->~hclSimpleWindAction();
}

static const void *getVtablehclSimpleWindAction() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclSimpleWindAction)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclSimpleWindAction(f);
    return u.pointer;
}

const hkTypeInfo hclSimpleWindActionTypeInfo(
    "hclSimpleWindAction",
    "!hclSimpleWindAction",
    finishLoadedObjecthclSimpleWindAction,
    cleanupLoadedObjecthclSimpleWindAction,
    getVtablehclSimpleWindAction(),
    sizeof(hclSimpleWindAction));
