#include "havok/animation/animation/playback/control/hkaanimationcontrollistener.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/animation/animation/animation/hkaanimation.h"
#include "havok/source/animation/animation/animation/hkaanimationbinding.h"
#include "havok/source/animation/animation/mapper/hkaskeletonmapper.h"
#include "havok/source/animation/animation/playback/control/hkaanimationcontrol.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

hkaAnimationControl::hkaAnimationControl(const hkaAnimationBinding *binding) : m_binding(binding), m_motionTrackWeight(1.0f) {
    m_weight = 1.0f;
    m_localTime = 0.0f;
    initWeights();
}

hkaAnimationControl::~hkaAnimationControl() {
    for (int i = 0; i < m_listeners.getSize(); ++i)
        m_listeners[i]->controlDeletedCallback(this);
}

void hkaAnimationControl::initWeights() {
    if (m_binding.val()) {
        m_transformTrackWeights.reserve(16);
        m_transformTrackWeights.setSize(m_binding->m_animation->m_numberOfTransformTracks, 255);
        m_floatTrackWeights.reserve(16);
        m_floatTrackWeights.setSize(m_binding->m_animation->m_numberOfFloatTracks, 255);
    }
}

void hkaAnimationControl::setAnimationBinding(const hkaAnimationBinding *apHkaAnimationBinding) {
    m_binding = apHkaAnimationBinding;
    initWeights();
}

void hkaAnimationControl::addAnimationControlListener(hkaAnimationControlListener *apHkaAnimationControlListener) {
    m_listeners.pushBack(apHkaAnimationControlListener);
}

bool hkaAnimationControl::hasExtractedMotion() const {
    return m_binding && m_binding->m_animation->getExtractedMotion();
}

void hkaAnimationControl::getExtractedMotionDeltaReferenceFrame(float afValue, hkQsTransformf &arQsTransformf) const {
    getExtractedMotionDeltaReferenceFrameInternal(afValue, arQsTransformf, 0.0f, 0.0f);
}

void hkaAnimationControl::getExtractedMotionDeltaReferenceFrameInternal(float deltaTime, hkQsTransformf &deltaMotionOut,
    float cropStartAmount, float cropEndAmount) const {
    if (!hasExtractedMotion()) {
        deltaMotionOut.setIdentity();
        return;
    }
    float futureLocalTime;
    int loops;
    getFutureTime(deltaTime, futureLocalTime, loops);
    hkaAnimation *animation = m_binding->m_animation.val();
    animation->getExtractedMotionDeltaReferenceFrame(m_localTime, futureLocalTime, loops, deltaMotionOut, cropStartAmount, cropEndAmount);
}

int hkaAnimationControl::getNumberOfTransformTracks() const {
    return m_binding->m_animation->m_numberOfTransformTracks;
}

int hkaAnimationControl::getNumberOfFloatTracks() const {
    return m_binding->m_animation->m_numberOfFloatTracks;
}

int hkaAnimationControl::getNumTransformTrackToBoneIndices() const {
    return m_binding->m_transformTrackToBoneIndices.getSize();
}

const short *hkaAnimationControl::getTransformTrackToBoneIndices() const {
    return &m_binding->m_transformTrackToBoneIndices[0];
}

int hkaAnimationControl::getNumFloatTrackToFloatSlotIndices() const {
    return m_binding->m_floatTrackToFloatSlotIndices.getSize();
}

const short *hkaAnimationControl::getFloatTrackToFloatSlotIndices() const {
    return &m_binding->m_floatTrackToFloatSlotIndices[0];
}

int hkaAnimationControl::getNumPartitionIndices() const {
    return m_binding->m_partitionIndices.getSize();
}

const short *hkaAnimationControl::getPartitionIndices() const {
    return &m_binding->m_partitionIndices[0];
}

void hkaAnimationControl::sampleTracks(hkQsTransformf *apQsTransformf, float *apValue) const {
    m_binding->m_animation->sampleTracks(m_localTime, apQsTransformf, apValue);
}

void hkaAnimationControl::samplePartialTracks(unsigned int auiValue, hkQsTransformf *apQsTransformf, unsigned int auiValue2,
                                              float *apValue) const {
    m_binding->m_animation->samplePartialTracks(m_localTime, auiValue, apQsTransformf, auiValue2, apValue);
}

const hkaSkeletonMapper *hkaAnimationControl::getSkeletonMapper() const {
    return 0;
}
