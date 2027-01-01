#include "havok/animation/animation/motion/parameterized/hkaangularreferenceframe.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkaAngularReferenceFrameClass;
extern const hkClass hkaParameterizedReferenceFrameClass;
extern const hkTypeInfo hkaAngularReferenceFrameTypeInfo;

static const hkInternalClassMember hkaAngularReferenceFrameClass_Members[] = {
    {"topAngle", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaAngularReferenceFrame, m_topAngle), 0},
    {"radius", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaAngularReferenceFrame, m_radius), 0},
};

const hkClass hkaAngularReferenceFrameClass(
    "hkaAngularReferenceFrame",
    &hkaParameterizedReferenceFrameClass,
    sizeof(hkaAngularReferenceFrame),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkaAngularReferenceFrameClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkaAngularReferenceFrame::staticClass() {
    return hkaAngularReferenceFrameClass;
}

static void finishLoadedObjecthkaAngularReferenceFrame(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkaAngularReferenceFrame(f);
}

static void cleanupLoadedObjecthkaAngularReferenceFrame(void *p) {
    static_cast<hkaAngularReferenceFrame *>(p)->~hkaAngularReferenceFrame();
}

static const void *getVtablehkaAngularReferenceFrame() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkaAngularReferenceFrame)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkaAngularReferenceFrame(f);
    return u.pointer;
}

const hkTypeInfo hkaAngularReferenceFrameTypeInfo(
    "hkaAngularReferenceFrame",
    "!hkaAngularReferenceFrame",
    finishLoadedObjecthkaAngularReferenceFrame,
    cleanupLoadedObjecthkaAngularReferenceFrame,
    getVtablehkaAngularReferenceFrame(),
    sizeof(hkaAngularReferenceFrame));
