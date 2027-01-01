#include "havok/animation/animation/motion/parameterized/hkaparameterizedreferenceframe.h"
#include "havok/common/base/reflection/hkclass.h"

extern const hkClass hkaParameterizedReferenceFrameClass;
extern const hkClass hkaDefaultAnimatedReferenceFrameClass;

const hkClass hkaParameterizedReferenceFrameClass(
    "hkaParameterizedReferenceFrame",
    &hkaDefaultAnimatedReferenceFrameClass,
    sizeof(hkaParameterizedReferenceFrame),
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

const hkClass &hkaParameterizedReferenceFrame::staticClass() {
    return hkaParameterizedReferenceFrameClass;
}
