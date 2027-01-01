#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/animation/animation/hkaanimationcontainer.h"

extern const hkClass hkaAnimationContainerClass;
extern const hkClass hkaSkeletonClass;
extern const hkClass hkaAnimationClass;
extern const hkClass hkaAnimationBindingClass;
extern const hkClass hkaBoneAttachmentClass;
extern const hkClass hkaMeshBindingClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkaAnimationContainerTypeInfo;

static const hkInternalClassMember hkaAnimationContainerClass_Members[] = {
    {"skeletons", &hkaSkeletonClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkaAnimationContainer, m_skeletons), 0},
    {"animations", &hkaAnimationClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkaAnimationContainer, m_animations), 0},
    {"bindings", &hkaAnimationBindingClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkaAnimationContainer, m_bindings), 0},
    {"attachments", &hkaBoneAttachmentClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkaAnimationContainer, m_attachments), 0},
    {"skins", &hkaMeshBindingClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkaAnimationContainer, m_skins), 0},
};

const hkClass hkaAnimationContainerClass(
    "hkaAnimationContainer",
    &hkReferencedObjectClass,
    sizeof(hkaAnimationContainer),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkaAnimationContainerClass_Members),
    5,
    0,
    0,
    0,
    1);

const hkClass &hkaAnimationContainer::staticClass() {
    return hkaAnimationContainerClass;
}

static void finishLoadedObjecthkaAnimationContainer(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkaAnimationContainer(f);
}

static void cleanupLoadedObjecthkaAnimationContainer(void *p) {
    static_cast<hkaAnimationContainer *>(p)->~hkaAnimationContainer();
}

static const void *getVtablehkaAnimationContainer() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkaAnimationContainer)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkaAnimationContainer(f);
    return u.pointer;
}

const hkTypeInfo hkaAnimationContainerTypeInfo(
    "hkaAnimationContainer",
    "!hkaAnimationContainer",
    finishLoadedObjecthkaAnimationContainer,
    cleanupLoadedObjecthkaAnimationContainer,
    getVtablehkaAnimationContainer(),
    sizeof(hkaAnimationContainer));
