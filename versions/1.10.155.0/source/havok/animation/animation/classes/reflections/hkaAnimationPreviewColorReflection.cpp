#include "havok/animation/animation/animation/util/hkaanimationpreviewcolor.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkaAnimationPreviewColorContainerClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkaAnimationPreviewColorContainerTypeInfo;

static const hkInternalClassMember hkaAnimationPreviewColorContainerClass_Members[] = {
    {"previewColor", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT32, 0, 0, HK_OFFSET_OF(hkaAnimationPreviewColorContainer, m_previewColor), 0},
};

const hkClass hkaAnimationPreviewColorContainerClass(
    "hkaAnimationPreviewColorContainer",
    &hkReferencedObjectClass,
    sizeof(hkaAnimationPreviewColorContainer),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkaAnimationPreviewColorContainerClass_Members),
    1,
    0,
    0,
    0,
    1);

const hkClass &hkaAnimationPreviewColorContainer::staticClass() {
    return hkaAnimationPreviewColorContainerClass;
}

static void finishLoadedObjecthkaAnimationPreviewColorContainer(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkaAnimationPreviewColorContainer(f);
}

static void cleanupLoadedObjecthkaAnimationPreviewColorContainer(void *p) {
    static_cast<hkaAnimationPreviewColorContainer *>(p)->~hkaAnimationPreviewColorContainer();
}

static const void *getVtablehkaAnimationPreviewColorContainer() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkaAnimationPreviewColorContainer)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkaAnimationPreviewColorContainer(f);
    return u.pointer;
}

const hkTypeInfo hkaAnimationPreviewColorContainerTypeInfo(
    "hkaAnimationPreviewColorContainer",
    "!hkaAnimationPreviewColorContainer",
    finishLoadedObjecthkaAnimationPreviewColorContainer,
    cleanupLoadedObjecthkaAnimationPreviewColorContainer,
    getVtablehkaAnimationPreviewColorContainer(),
    sizeof(hkaAnimationPreviewColorContainer));
