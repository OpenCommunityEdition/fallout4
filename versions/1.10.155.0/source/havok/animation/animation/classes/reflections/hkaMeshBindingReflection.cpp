#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/animation/animation/deform/skinning/hkameshbinding.h"

extern const hkClass hkaMeshBindingClass;
extern const hkClass hkaMeshBindingMappingClass;
extern const hkTypeInfo hkaMeshBindingMappingTypeInfo;
extern const hkClass hkxMeshClass;
extern const hkClass hkaSkeletonClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkaMeshBindingTypeInfo;

static const hkInternalClassMember hkaMeshBinding_MappingClass_Members[] = {
    {"mapping", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_INT16, 0, 0, HK_OFFSET_OF(hkaMeshBinding::Mapping, m_mapping), 0},
};

const hkClass hkaMeshBindingMappingClass(
    "hkaMeshBindingMapping",
    0,
    sizeof(hkaMeshBinding::Mapping),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkaMeshBinding_MappingClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkaMeshBinding::Mapping::staticClass() {
    return hkaMeshBindingMappingClass;
}

static void finishLoadedObjecthkaMeshBindingMapping(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkaMeshBinding::Mapping(f);
}

static void cleanupLoadedObjecthkaMeshBindingMapping(void *p) {
    static_cast<hkaMeshBinding::Mapping *>(p)->~Mapping();
}

const hkTypeInfo hkaMeshBindingMappingTypeInfo(
    "hkaMeshBindingMapping",
    "!hkaMeshBinding::Mapping",
    finishLoadedObjecthkaMeshBindingMapping,
    cleanupLoadedObjecthkaMeshBindingMapping,
    0,
    sizeof(hkaMeshBinding::Mapping));

static const hkInternalClassMember hkaMeshBindingClass_Members[] = {
    {"mesh", &hkxMeshClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkaMeshBinding, m_mesh), 0},
    {"originalSkeletonName", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaMeshBinding, m_originalSkeletonName), 0},
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaMeshBinding, m_name), 0},
    {"skeleton", &hkaSkeletonClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkaMeshBinding, m_skeleton), 0},
    {"mappings", &hkaMeshBindingMappingClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkaMeshBinding, m_mappings), 0},
    {"boneFromSkinMeshTransforms", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_TRANSFORM, 0, 0, HK_OFFSET_OF(hkaMeshBinding, m_boneFromSkinMeshTransforms), 0},
};

const hkClass hkaMeshBindingClass(
    "hkaMeshBinding",
    &hkReferencedObjectClass,
    sizeof(hkaMeshBinding),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkaMeshBindingClass_Members),
    6,
    0,
    0,
    0,
    3);

const hkClass &hkaMeshBinding::staticClass() {
    return hkaMeshBindingClass;
}

static void finishLoadedObjecthkaMeshBinding(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkaMeshBinding(f);
}

static void cleanupLoadedObjecthkaMeshBinding(void *p) {
    static_cast<hkaMeshBinding *>(p)->~hkaMeshBinding();
}

static const void *getVtablehkaMeshBinding() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkaMeshBinding)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkaMeshBinding(f);
    return u.pointer;
}

const hkTypeInfo hkaMeshBindingTypeInfo(
    "hkaMeshBinding",
    "!hkaMeshBinding",
    finishLoadedObjecthkaMeshBinding,
    cleanupLoadedObjecthkaMeshBinding,
    getVtablehkaMeshBinding(),
    sizeof(hkaMeshBinding));
