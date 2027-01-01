#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/animation/animation/motion/hkaanimatedreferenceframe.h"

extern hkClass hkaAnimatedReferenceFrameClass;

const hkClass &hkaAnimatedReferenceFrame::staticClass() {
    return hkaAnimatedReferenceFrameClass;
}
