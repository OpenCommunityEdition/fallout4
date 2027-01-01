#include "havok/animation/animation/motion/parameterized/hkaparameterizedanimationreferenceframe.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkaParameterizedAnimationReferenceFrameClass;
extern const hkClass hkaDefaultAnimatedReferenceFrameClass;
extern const hkTypeInfo hkaParameterizedAnimationReferenceFrameTypeInfo;

static const hkInternalClassEnumItem hkaParameterizedAnimationReferenceFrameParameterTypeEnumItems[] = {
    {0, "UNKNOWN"},
    {1, "LINEAR_SPEED"},
    {2, "LINEAR_DIRECTION"},
    {3, "TURN_SPEED"},
};

static const hkInternalClassEnum hkaParameterizedAnimationReferenceFrameEnums[] = {
    {"ParameterType", hkaParameterizedAnimationReferenceFrameParameterTypeEnumItems, 4, 0, 0},
};

const hkClassEnum *hkaParameterizedAnimationReferenceFrameParameterTypeEnum = reinterpret_cast<const hkClassEnum *>(&hkaParameterizedAnimationReferenceFrameEnums[0]);

static const hkInternalClassMember hkaParameterizedAnimationReferenceFrameClass_Members[] = {
    {"parameterValues", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_REAL, 0, 0, HK_OFFSET_OF(hkaParameterizedAnimationReferenceFrame, m_parameterValues), 0},
    {"parameterTypes", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_INT32, 0, 0, HK_OFFSET_OF(hkaParameterizedAnimationReferenceFrame, m_parameterTypes), 0},
};

const hkClass hkaParameterizedAnimationReferenceFrameClass(
    "hkaParameterizedAnimationReferenceFrame",
    &hkaDefaultAnimatedReferenceFrameClass,
    sizeof(hkaParameterizedAnimationReferenceFrame),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkaParameterizedAnimationReferenceFrameEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkaParameterizedAnimationReferenceFrameClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkaParameterizedAnimationReferenceFrame::staticClass() {
    return hkaParameterizedAnimationReferenceFrameClass;
}

static void cleanupLoadedObjecthkaParameterizedAnimationReferenceFrame(void *p) {
    static_cast<hkaParameterizedAnimationReferenceFrame *>(p)->~hkaParameterizedAnimationReferenceFrame();
}

static const void *getVtablehkaParameterizedAnimationReferenceFrame() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkaParameterizedAnimationReferenceFrame)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkaParameterizedAnimationReferenceFrame(f);
    return u.pointer;
}

static void finishLoadedObjecthkaParameterizedAnimationReferenceFrame(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkaParameterizedAnimationReferenceFrame(f);
}

const hkTypeInfo hkaParameterizedAnimationReferenceFrameTypeInfo(
    "hkaParameterizedAnimationReferenceFrame",
    "!hkaParameterizedAnimationReferenceFrame",
    finishLoadedObjecthkaParameterizedAnimationReferenceFrame,
    cleanupLoadedObjecthkaParameterizedAnimationReferenceFrame,
    getVtablehkaParameterizedAnimationReferenceFrame(),
    sizeof(hkaParameterizedAnimationReferenceFrame));
