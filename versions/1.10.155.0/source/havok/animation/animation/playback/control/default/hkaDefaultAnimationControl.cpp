#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/animation/animation/animation/hkaanimation.h"
#include "havok/source/animation/animation/animation/hkaanimationbinding.h"
#include "havok/source/animation/animation/mapper/hkaskeletonmapper.h"
#include "havok/source/animation/animation/playback/control/default/hkadefaultanimationcontrol.h"
#include "havok/source/animation/animation/playback/control/hkaanimationcontrol.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

hkaDefaultAnimationControl::hkaDefaultAnimationControl(const hkaAnimationBinding *binding, hkBool startEasedIn,
    int maxCycles) : hkaAnimationControl(binding) {
    m_binding = binding;
    m_masterWeight = 1.0f;
    m_playbackSpeed = 1.0f;
    m_overflowCount = 0;
    m_underflowCount = 0;
    m_easeInCurve.set(0.0f, 0.0f, 1.0f, 1.0f);
    m_easeOutCurve.set(1.0f, 1.0f, 0.0f, 0.0f);
    m_maxCycles = maxCycles;
    m_mapper = 0;
    if (startEasedIn) {
        m_easeStatus = EASED_IN;
        m_weight = 1.0f;
    } else {
        m_easeStatus = EASED_OUT;
        m_weight = 0.0f;
    }
    m_cropStartAmountLocalTime = 0.0f;
    m_cropEndAmountLocalTime = 0.0f;
    m_easeInvDuration = 10.0f;
    m_easeT = 1.0f;
}

hkaDefaultAnimationControl::hkaDefaultAnimationControl(const hkaDefaultAnimationControl &other) : hkaAnimationControl(other.m_binding.val()) {
    m_masterWeight = other.m_masterWeight;
    m_playbackSpeed = other.m_playbackSpeed;
    m_overflowCount = other.m_overflowCount;
    m_underflowCount = other.m_underflowCount;
    m_easeInCurve = other.m_easeInCurve;
    m_easeOutCurve = other.m_easeOutCurve;
    m_easeInvDuration = other.m_easeInvDuration;
    m_easeT = other.m_easeT;
    m_easeStatus = other.m_easeStatus;
    m_cropStartAmountLocalTime = other.m_cropStartAmountLocalTime;
    m_cropEndAmountLocalTime = other.m_cropEndAmountLocalTime;
    setSkeletonMapper(other.getSkeletonMapper());
}

const hkaSkeletonMapper *hkaDefaultAnimationControl::getSkeletonMapper() const {
    if (!m_mapper)
        return 0;
    return m_mapper->m_mapper;
}

hkaDefaultAnimationControlMapperData::~hkaDefaultAnimationControlMapperData() {
    const_cast<hkaSkeletonMapper *>(m_mapper)->removeReference();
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

void hkaDefaultAnimationControl::getExtractedMotionDeltaReferenceFrame(float deltaTime, hkQsTransformf &deltaMotionOut) const {
    hkQsTransformf deltaMotion;
    getExtractedMotionDeltaReferenceFrameInternal(deltaTime, deltaMotion, m_cropStartAmountLocalTime, m_cropEndAmountLocalTime);
    if (!m_mapper)
        deltaMotionOut = deltaMotion;
    else
        const_cast<hkaSkeletonMapper *>(m_mapper->m_mapper)->mapExtractedMotion(deltaMotion, deltaMotionOut);
}
