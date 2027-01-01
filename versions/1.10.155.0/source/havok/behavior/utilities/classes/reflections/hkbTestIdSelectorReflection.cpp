#include "havok/behavior/utilities/utils/hkbtestidselector.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbTestIdSelectorClass;
extern const hkClass hkbCustomIdSelectorClass;
extern const hkTypeInfo hkbTestIdSelectorTypeInfo;

static const hkInternalClassMember hkbTestIdSelectorClass_Members[] = {
    {"int", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbTestIdSelector, m_int), 0},
    {"real", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbTestIdSelector, m_real), 0},
    {"string", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbTestIdSelector, m_string), 0},
};

const hkClass hkbTestIdSelectorClass(
    "hkbTestIdSelector",
    &hkbCustomIdSelectorClass,
    sizeof(hkbTestIdSelector),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbTestIdSelectorClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hkbTestIdSelector::staticClass() {
    return hkbTestIdSelectorClass;
}

static void finishLoadedObjecthkbTestIdSelector(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbTestIdSelector(f);
}

static void cleanupLoadedObjecthkbTestIdSelector(void *p) {
    static_cast<hkbTestIdSelector *>(p)->~hkbTestIdSelector();
}

static const void *getVtablehkbTestIdSelector() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbTestIdSelector)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbTestIdSelector(f);
    return u.pointer;
}

const hkTypeInfo hkbTestIdSelectorTypeInfo(
    "hkbTestIdSelector",
    "!hkbTestIdSelector",
    finishLoadedObjecthkbTestIdSelector,
    cleanupLoadedObjecthkbTestIdSelector,
    getVtablehkbTestIdSelector(),
    sizeof(hkbTestIdSelector));
