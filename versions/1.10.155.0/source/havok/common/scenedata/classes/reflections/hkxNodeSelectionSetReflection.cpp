#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/scenedata/selection/hkxnodeselectionset.h"

extern const hkClass hkxNodeSelectionSetClass;
extern const hkClass hkxNodeClass;
extern const hkClass hkxAttributeHolderClass;
extern const hkTypeInfo hkxNodeSelectionSetTypeInfo;

static const hkInternalClassMember hkxNodeSelectionSetClass_Members[] = {
    {"selectedNodes", &hkxNodeClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkxNodeSelectionSet, m_selectedNodes), 0},
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxNodeSelectionSet, m_name), 0},
};

const hkClass hkxNodeSelectionSetClass(
    "hkxNodeSelectionSet",
    &hkxAttributeHolderClass,
    sizeof(hkxNodeSelectionSet),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkxNodeSelectionSetClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkxNodeSelectionSet::staticClass() {
    return hkxNodeSelectionSetClass;
}

static void finishLoadedObjecthkxNodeSelectionSet(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkxNodeSelectionSet(f);
}

static void cleanupLoadedObjecthkxNodeSelectionSet(void *p) {
    static_cast<hkxNodeSelectionSet *>(p)->~hkxNodeSelectionSet();
}

static const void *getVtablehkxNodeSelectionSet() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkxNodeSelectionSet)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkxNodeSelectionSet(f);
    return u.pointer;
}

const hkTypeInfo hkxNodeSelectionSetTypeInfo(
    "hkxNodeSelectionSet",
    "!hkxNodeSelectionSet",
    finishLoadedObjecthkxNodeSelectionSet,
    cleanupLoadedObjecthkxNodeSelectionSet,
    getVtablehkxNodeSelectionSet(),
    sizeof(hkxNodeSelectionSet));
