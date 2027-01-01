#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/source/animation/animation/animation/hkaanimation.h"
#include "havok/source/animation/animation/animation/hkaanimationbinding.h"
#include "havok/source/animation/animation/mapper/hkaskeletonmapper.h"
#include "havok/source/animation/animation/playback/control/default/hkadefaultanimationcontrol.h"
#include "havok/source/animation/animation/playback/control/hkaanimationcontrol.h"
#include "havok/source/common/base/container/array/hkarray.h"

const hkaSkeletonMapper *hkaDefaultAnimationControl::getSkeletonMapper() const {
    if (!m_mapper)
        return 0;
    return m_mapper->m_mapper;
}

int hkaDefaultAnimationControl::getNumberOfTransformTracks() const {
    if (!m_mapper)
        return m_binding->m_animation->m_numberOfTransformTracks;
    return m_mapper->m_dstTrackToBoneIndices.getSize();
}

int hkaDefaultAnimationControl::getNumberOfFloatTracks() const {
    return m_binding->m_animation->m_numberOfFloatTracks;
}

int hkaDefaultAnimationControl::getNumTransformTrackToBoneIndices() const {
    if (!m_mapper)
        return m_binding->m_transformTrackToBoneIndices.getSize();
    return m_mapper->m_dstTrackToBoneIndices.getSize();
}

const short *hkaDefaultAnimationControl::getTransformTrackToBoneIndices() const {
    if (!m_mapper)
        return &m_binding->m_transformTrackToBoneIndices[0];
    return &m_mapper->m_dstTrackToBoneIndices[0];
}

void hkaDefaultAnimationControl::samplePartialTracks(unsigned int auiValue, hkQsTransformf *apQsTransformf, unsigned int auiValue2,
                                                     float *apValue) const {
    m_binding->m_animation->samplePartialTracks(m_localTime, auiValue, apQsTransformf, auiValue2, apValue);
}
