#include "havok/source/animation/animation/animation/hkaannotationtrack.h"
#include "havok/source/common/base/container/array/hkarray.h"

hkaAnnotationTrack::hkaAnnotationTrack() {}

hkaAnnotationTrack::hkaAnnotationTrack(const hkaAnnotationTrack &that) : m_trackName(that.m_trackName) {
    m_annotations = that.m_annotations;
}
