#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics2012/collide/shape/hkpshapecontainer.h"

extern hkClass hkpShapeContainerClass;
extern const hkClass hkpSingleShapeContainerClass;
extern const hkClass hkpShapeClass;
extern const hkClass hkpShapeContainerClass;
extern const hkTypeInfo hkpSingleShapeContainerTypeInfo;

const hkClass &hkpShapeContainer::staticClass() {
    return hkpShapeContainerClass;
}

const hkInternalClassMember hkpSingleShapeContainer::Members[] = {
    {"childShape", &hkpShapeClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkpSingleShapeContainer, m_childShape), 0},
};

const hkClass hkpSingleShapeContainerClass(
    "hkpSingleShapeContainer",
    &hkpShapeContainerClass,
    sizeof(hkpSingleShapeContainer),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpSingleShapeContainer::Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkpSingleShapeContainer::staticClass() {
    return hkpSingleShapeContainerClass;
}

static void finishLoadedObjecthkpSingleShapeContainer(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpSingleShapeContainer(f);
}

static void cleanupLoadedObjecthkpSingleShapeContainer(void *p) {
    static_cast<hkpSingleShapeContainer *>(p)->~hkpSingleShapeContainer();
}

static const void *getVtablehkpSingleShapeContainer() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkpSingleShapeContainer)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkpSingleShapeContainer(f);
    return u.pointer;
}

const hkTypeInfo hkpSingleShapeContainerTypeInfo(
    "hkpSingleShapeContainer",
    "!hkpSingleShapeContainer",
    finishLoadedObjecthkpSingleShapeContainer,
    cleanupLoadedObjecthkpSingleShapeContainer,
    getVtablehkpSingleShapeContainer(),
    sizeof(hkpSingleShapeContainer));
