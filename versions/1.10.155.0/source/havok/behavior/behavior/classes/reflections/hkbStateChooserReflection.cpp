#include "havok/behavior/behavior/statemachine/hkbstatechooser.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbStateChooserClass;
extern const hkClass hkbStateChooserWrapperClass;
extern const hkClass hkReferencedObjectClass;
extern const hkClass hkbCustomIdSelectorClass;
extern const hkTypeInfo hkbStateChooserWrapperTypeInfo;

const hkClass hkbStateChooserClass(
    "hkbStateChooser",
    &hkReferencedObjectClass,
    sizeof(hkbStateChooser),
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0);

const hkClass &hkbStateChooser::staticClass() {
    return hkbStateChooserClass;
}

const hkInternalClassMember hkbStateChooserWrapper::Members[] = {
    {"wrappedChooser", &hkbStateChooserClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbStateChooserWrapper, m_wrappedChooser), 0},
};

const hkClass hkbStateChooserWrapperClass(
    "hkbStateChooserWrapper",
    &hkbCustomIdSelectorClass,
    sizeof(hkbStateChooserWrapper),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbStateChooserWrapper::Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkbStateChooserWrapper::staticClass() {
    return hkbStateChooserWrapperClass;
}

static void finishLoadedObjecthkbStateChooserWrapper(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbStateChooserWrapper(f);
}

static void cleanupLoadedObjecthkbStateChooserWrapper(void *p) {
    static_cast<hkbStateChooserWrapper *>(p)->~hkbStateChooserWrapper();
}

static const void *getVtablehkbStateChooserWrapper() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbStateChooserWrapper)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbStateChooserWrapper(f);
    return u.pointer;
}

const hkTypeInfo hkbStateChooserWrapperTypeInfo(
    "hkbStateChooserWrapper",
    "!hkbStateChooserWrapper",
    finishLoadedObjecthkbStateChooserWrapper,
    cleanupLoadedObjecthkbStateChooserWrapper,
    getVtablehkbStateChooserWrapper(),
    sizeof(hkbStateChooserWrapper));
