#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/animation/animation/animation/hkaannotationtrack.h"

extern hkClass hkaAnnotationTrackClass;
extern hkClass hkaAnnotationTrackAnnotationClass;

const hkClass &hkaAnnotationTrack::Annotation::staticClass() {
    return hkaAnnotationTrackAnnotationClass;
}

const hkClass &hkaAnnotationTrack::staticClass() {
    return hkaAnnotationTrackClass;
}
