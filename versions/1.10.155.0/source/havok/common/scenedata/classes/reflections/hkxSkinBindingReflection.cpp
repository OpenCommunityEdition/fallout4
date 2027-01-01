#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/scenedata/skin/hkxskinbinding.h"

extern const hkClass hkxSkinBindingClass;
extern const hkClass hkxMeshClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkxSkinBindingTypeInfo;

static const hkInternalClassMember hkxSkinBindingClass_Members[] = {
    {"mesh", &hkxMeshClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkxSkinBinding, m_mesh), 0},
    {"nodeNames", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRINGPTR, 0, 0, HK_OFFSET_OF(hkxSkinBinding, m_nodeNames), 0},
    {"bindPose", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_MATRIX4, 0, 0, HK_OFFSET_OF(hkxSkinBinding, m_bindPose), 0},
    {"initSkinTransform", 0, 0, hkClassMember::TYPE_MATRIX4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxSkinBinding, m_initSkinTransform), 0},
};

const hkClass hkxSkinBindingClass(
    "hkxSkinBinding",
    &hkReferencedObjectClass,
    sizeof(hkxSkinBinding),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkxSkinBindingClass_Members),
    4,
    0,
    0,
    0,
    2);

const hkClass &hkxSkinBinding::staticClass() {
    return hkxSkinBindingClass;
}

static void finishLoadedObjecthkxSkinBinding(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkxSkinBinding(f);
}

static void cleanupLoadedObjecthkxSkinBinding(void *p) {
    static_cast<hkxSkinBinding *>(p)->~hkxSkinBinding();
}

static const void *getVtablehkxSkinBinding() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkxSkinBinding)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkxSkinBinding(f);
    return u.pointer;
}

const hkTypeInfo hkxSkinBindingTypeInfo(
    "hkxSkinBinding",
    "!hkxSkinBinding",
    finishLoadedObjecthkxSkinBinding,
    cleanupLoadedObjecthkxSkinBinding,
    getVtablehkxSkinBinding(),
    sizeof(hkxSkinBinding));
