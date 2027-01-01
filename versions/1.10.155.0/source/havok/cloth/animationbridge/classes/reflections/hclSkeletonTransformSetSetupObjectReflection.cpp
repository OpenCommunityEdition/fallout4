#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/cloth/animationbridge/setup/transformset/hclskeletontransformsetsetupobject.h"

extern const hkClass hclSkeletonTransformSetSetupObjectClass;
extern const hkClass hkaSkeletonClass;
extern const hkClass hclTransformSetSetupObjectClass;
extern const hkTypeInfo hclSkeletonTransformSetSetupObjectTypeInfo;

static const hkInternalClassMember hclSkeletonTransformSetSetupObjectClass_Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSkeletonTransformSetSetupObject, m_name), 0},
    {"skeleton", &hkaSkeletonClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclSkeletonTransformSetSetupObject, m_skeleton), 0},
    {"worldFromModel", 0, 0, hkClassMember::TYPE_MATRIX4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSkeletonTransformSetSetupObject, m_worldFromModel), 0},
};

const hkClass hclSkeletonTransformSetSetupObjectClass(
    "hclSkeletonTransformSetSetupObject",
    &hclTransformSetSetupObjectClass,
    sizeof(hclSkeletonTransformSetSetupObject),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclSkeletonTransformSetSetupObjectClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hclSkeletonTransformSetSetupObject::staticClass() {
    return hclSkeletonTransformSetSetupObjectClass;
}

static void finishLoadedObjecthclSkeletonTransformSetSetupObject(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclSkeletonTransformSetSetupObject(f);
}

static void cleanupLoadedObjecthclSkeletonTransformSetSetupObject(void *p) {
    static_cast<hclSkeletonTransformSetSetupObject *>(p)->~hclSkeletonTransformSetSetupObject();
}

static const void *getVtablehclSkeletonTransformSetSetupObject() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclSkeletonTransformSetSetupObject)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclSkeletonTransformSetSetupObject(f);
    return u.pointer;
}

const hkTypeInfo hclSkeletonTransformSetSetupObjectTypeInfo(
    "hclSkeletonTransformSetSetupObject",
    "!hclSkeletonTransformSetSetupObject",
    finishLoadedObjecthclSkeletonTransformSetSetupObject,
    cleanupLoadedObjecthclSkeletonTransformSetSetupObject,
    getVtablehclSkeletonTransformSetSetupObject(),
    sizeof(hclSkeletonTransformSetSetupObject));
