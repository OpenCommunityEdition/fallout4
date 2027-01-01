#include "havok/animation/animation/motion/parameterized/hkaparameterizedreferenceframe.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkaParameterizedReferenceFrameClass;

const hkClass &hkaParameterizedReferenceFrame::staticClass() {
    return hkaParameterizedReferenceFrameClass;
}
