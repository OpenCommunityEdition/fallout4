#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/geometryutilities/mesh/skin/hkskinbinding.h"

extern const hkClass hkSkinBindingClass;
extern const hkClass hkMeshShapeClass;
extern const hkTypeInfo hkSkinBindingTypeInfo;

const hkInternalClassMember hkSkinBinding::Members[] = {
    {"skin", &hkMeshShapeClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkSkinBinding, m_skin), 0},
    {"worldFromBoneTransforms", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_MATRIX4, 0, 0, HK_OFFSET_OF(hkSkinBinding, m_worldFromBoneTransforms), 0},
    {"boneNames", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRINGPTR, 0, 0, HK_OFFSET_OF(hkSkinBinding, m_boneNames), 0},
};

const hkClass hkSkinBindingClass(
    "hkSkinBinding",
    &hkMeshShapeClass,
    sizeof(hkSkinBinding),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkSkinBinding::Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hkSkinBinding::staticClass() {
    return hkSkinBindingClass;
}

static void finishLoadedObjecthkSkinBinding(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkSkinBinding(f);
}

static void cleanupLoadedObjecthkSkinBinding(void *p) {
    static_cast<hkSkinBinding *>(p)->~hkSkinBinding();
}

static const void *getVtablehkSkinBinding() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkSkinBinding)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkSkinBinding(f);
    return u.pointer;
}

const hkTypeInfo hkSkinBindingTypeInfo(
    "hkSkinBinding",
    "!hkSkinBinding",
    finishLoadedObjecthkSkinBinding,
    cleanupLoadedObjecthkSkinBinding,
    getVtablehkSkinBinding(),
    sizeof(hkSkinBinding));
