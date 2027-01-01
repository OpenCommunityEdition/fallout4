#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/common/base/types/geometry/localframe/hklocalframe.h"

extern hkClass hkLocalFrameClass;
extern hkClass hkLocalFrameGroupClass;
extern hkClass hkSimpleLocalFrameClass;

const hkClass &hkLocalFrame::staticClass() {
    return hkLocalFrameClass;
}

const hkClass &hkLocalFrameGroup::staticClass() {
    return hkLocalFrameGroupClass;
}

const hkClass &hkSimpleLocalFrame::staticClass() {
    return hkSimpleLocalFrameClass;
}
