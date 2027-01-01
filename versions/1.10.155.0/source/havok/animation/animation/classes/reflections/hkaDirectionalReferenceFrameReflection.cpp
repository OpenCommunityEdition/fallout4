#include "havok/animation/animation/motion/parameterized/hkadirectionalreferenceframe.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkaDirectionalReferenceFrameClass;
extern const hkClass hkaParameterizedReferenceFrameClass;
extern const hkTypeInfo hkaDirectionalReferenceFrameTypeInfo;

static const hkInternalClassMember hkaDirectionalReferenceFrameClass_Members[] = {
    {"movementDir", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaDirectionalReferenceFrame, m_movementDir), 0},
};

const hkClass hkaDirectionalReferenceFrameClass(
    "hkaDirectionalReferenceFrame",
    &hkaParameterizedReferenceFrameClass,
    sizeof(hkaDirectionalReferenceFrame),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkaDirectionalReferenceFrameClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkaDirectionalReferenceFrame::staticClass() {
    return hkaDirectionalReferenceFrameClass;
}

static void finishLoadedObjecthkaDirectionalReferenceFrame(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkaDirectionalReferenceFrame(f);
}

static void cleanupLoadedObjecthkaDirectionalReferenceFrame(void *p) {
    static_cast<hkaDirectionalReferenceFrame *>(p)->~hkaDirectionalReferenceFrame();
}

static const void *getVtablehkaDirectionalReferenceFrame() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkaDirectionalReferenceFrame)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkaDirectionalReferenceFrame(f);
    return u.pointer;
}

const hkTypeInfo hkaDirectionalReferenceFrameTypeInfo(
    "hkaDirectionalReferenceFrame",
    "!hkaDirectionalReferenceFrame",
    finishLoadedObjecthkaDirectionalReferenceFrame,
    cleanupLoadedObjecthkaDirectionalReferenceFrame,
    getVtablehkaDirectionalReferenceFrame(),
    sizeof(hkaDirectionalReferenceFrame));
