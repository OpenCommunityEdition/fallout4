#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/cloth/cloth/collide/hclcollidable.h"

extern const hkClass hclCollidableClass;
extern const hkClass hclShapeClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hclCollidableTypeInfo;

static const hkInternalClassMember hclCollidableClass_Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclCollidable, m_name), 0},
    {"transform", 0, 0, hkClassMember::TYPE_TRANSFORM, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclCollidable, m_transform), 0},
    {"linearVelocity", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclCollidable, m_linearVelocity), 0},
    {"angularVelocity", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclCollidable, m_angularVelocity), 0},
    {"pinchDetectionEnabled", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclCollidable, m_pinchDetectionEnabled), 0},
    {"pinchDetectionPriority", 0, 0, hkClassMember::TYPE_INT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclCollidable, m_pinchDetectionPriority), 0},
    {"pinchDetectionRadius", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclCollidable, m_pinchDetectionRadius), 0},
    {"shape", &hclShapeClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclCollidable, m_shape), 0},
};

const hkClass hclCollidableClass(
    "hclCollidable",
    &hkReferencedObjectClass,
    sizeof(hclCollidable),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclCollidableClass_Members),
    8,
    0,
    0,
    0,
    3);

const hkClass &hclCollidable::staticClass() {
    return hclCollidableClass;
}

static void finishLoadedObjecthclCollidable(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclCollidable(f);
}

static void cleanupLoadedObjecthclCollidable(void *p) {
    static_cast<hclCollidable *>(p)->~hclCollidable();
}

static const void *getVtablehclCollidable() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclCollidable)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclCollidable(f);
    return u.pointer;
}

const hkTypeInfo hclCollidableTypeInfo(
    "hclCollidable",
    "!hclCollidable",
    finishLoadedObjecthclCollidable,
    cleanupLoadedObjecthclCollidable,
    getVtablehclCollidable(),
    sizeof(hclCollidable));
