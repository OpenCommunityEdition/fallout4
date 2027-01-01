#pragma once
#include "havok/common/base/container/string/hkstring.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

inline const hkbGeneratorOutput::TrackHeader * hkbGeneratorOutput::ConstTrack::getTrackHeader() const {
    return m_header;
}

inline const float * hkbGeneratorOutput::ConstTrack::getDataReal() const {
    return m_data;
}

inline const hkQsTransformf * hkbGeneratorOutput::ConstTrack::getDataQsTransform() const {
    return reinterpret_cast<const hkQsTransformf *>(m_data);
}

inline const signed char * hkbGeneratorOutput::ConstTrack::getIndices() const {
    return reinterpret_cast<signed char *>(m_data) + ((m_header->m_capacity * m_header->m_elementSizeBytes + 15) & ~15);
}

inline bool hkbGeneratorOutput::ConstTrack::isValid() const {
    return m_header->m_onFraction > 0.0f;
}

inline int hkbGeneratorOutput::ConstTrack::getNumData() const {
    return m_header->m_numData;
}

inline int hkbGeneratorOutput::ConstTrack::getCapacity() const {
    return m_header->m_capacity;
}

inline int hkbGeneratorOutput::ConstTrack::getElementSizeBytes() const {
    return m_header->m_elementSizeBytes;
}

inline hkbGeneratorOutput::TrackTypes hkbGeneratorOutput::ConstTrack::getType() const {
    return m_header->m_type;
}

inline float hkbGeneratorOutput::ConstTrack::getOnFraction() const {
    return m_header->m_onFraction;
}

inline bool hkbGeneratorOutput::ConstTrack::isPalette() const {
    return m_header->m_flags.anyIsSet(TRACK_FLAG_PALETTE);
}

inline bool hkbGeneratorOutput::ConstTrack::isSparse() const {
    return m_header->m_flags.anyIsSet(TRACK_FLAG_SPARSE);
}

inline float * hkbGeneratorOutput::Track::accessDataReal() {
    return m_data;
}

inline hkQsTransformf * hkbGeneratorOutput::Track::accessDataQsTransform() {
    return reinterpret_cast<hkQsTransformf *>(m_data);
}

inline signed char * hkbGeneratorOutput::Track::accessIndices() const {
    return reinterpret_cast<signed char *>(m_data) + ((m_header->m_capacity * m_header->m_elementSizeBytes + 15) & ~15);
}

inline void hkbGeneratorOutput::Track::setDataReal(const float * data, int numData) {
    float * out = m_data;
    for (int i = 0; i < numData; ++i)
        out[i] = data[i];
    setValid();
}

inline void hkbGeneratorOutput::Track::setDataQsTransform(const hkQsTransformf * data, int numData) {
    hkString::memCpy16(m_data, data, numData * (sizeof(hkQsTransformf) / 16));
    setValid();
}

inline void hkbGeneratorOutput::Track::setDataReal(int index, const float & data) {
    m_data[index] = data;
}

inline void hkbGeneratorOutput::Track::setDataQsTransform(int index, const hkQsTransformf & data) {
    accessDataQsTransform()[index] = data;
}

inline void hkbGeneratorOutput::Track::setValid() {
    m_header->m_onFraction = 1.0f;
}

inline void hkbGeneratorOutput::Track::setOnFraction(float onFraction) {
    m_header->m_onFraction = onFraction;
}

inline void hkbGeneratorOutput::Track::setNumData(short numData) {
    m_header->m_numData = numData;
}

inline hkbGeneratorOutput::~hkbGeneratorOutput() {
    if (m_deleteTracks)
        hkMemoryRouter::easyFree(hkMemoryRouter::getInstance().heap(), m_tracks);
}

inline void hkbGeneratorOutput::clearTracks() {
    for (int i = 0; i < m_tracks->m_masterHeader.m_numTracks; ++i) {
        m_tracks->m_trackHeaders[i].m_onFraction = 0.0f;
        m_tracks->m_trackHeaders[i].m_flags.clear(TRACK_FLAG_ADDITIVE_POSE | TRACK_FLAG_ADDITIVE_DEPRECATED_POSE);
        if (m_tracks->m_trackHeaders[i].m_flags.anyIsSet(TRACK_FLAG_PALETTE | TRACK_FLAG_SPARSE))
            m_tracks->m_trackHeaders[i].m_numData = 0;
    }
}

inline bool hkbGeneratorOutput::trackExists(int trackId) const {
    return m_tracks->m_masterHeader.m_numTracks > trackId && !m_tracks->m_trackHeaders[trackId].m_flags.anyIsSet(TRACK_FLAG_DISABLED);
}

inline void hkbGeneratorOutput::setValid(int trackId) {
    m_tracks->m_trackHeaders[trackId].m_onFraction = 1.0f;
}

inline bool hkbGeneratorOutput::isValid(int trackId) const {
    if (!trackExists(trackId))
        return false;
    return m_tracks->m_trackHeaders[trackId].m_onFraction > 0.0f;
}

inline hkbGeneratorOutput::ConstTrack hkbGeneratorOutput::getTrack(int trackId) const {
    return ConstTrack(&m_tracks->m_trackHeaders[trackId],
                      reinterpret_cast<float *>(reinterpret_cast<char *>(m_tracks) + m_tracks->m_trackHeaders[trackId].m_dataOffset));
}

inline hkbGeneratorOutput::Track hkbGeneratorOutput::accessTrack(int trackId) {
    return Track(&m_tracks->m_trackHeaders[trackId],
                 reinterpret_cast<float *>(reinterpret_cast<char *>(m_tracks) + m_tracks->m_trackHeaders[trackId].m_dataOffset));
}

inline hkbGeneratorOutput::TrackHeader & hkbGeneratorOutput::accessTrackHeader(int trackId) {
    return m_tracks->m_trackHeaders[trackId];
}

inline hkbGeneratorOutput::Tracks * hkbGeneratorOutput::accessTracks() {
    return m_tracks;
}

inline const hkbGeneratorOutput::Tracks * hkbGeneratorOutput::getTracks() const {
    return m_tracks;
}

inline const float * hkbGeneratorOutput::getTrackDataReal(int trackId) const {
    return reinterpret_cast<const float *>(reinterpret_cast<char *>(m_tracks) + m_tracks->m_trackHeaders[trackId].m_dataOffset);
}

inline const hkQsTransformf * hkbGeneratorOutput::getTrackDataQsTransform(int trackId) const {
    return reinterpret_cast<const hkQsTransformf *>(reinterpret_cast<char *>(m_tracks) + m_tracks->m_trackHeaders[trackId].m_dataOffset);
}

inline const hkQsTransformf & hkbGeneratorOutput::getWorldFromModel() const {
    return *getTrackDataQsTransform(TRACK_WORLD_FROM_MODEL);
}

inline const hkQsTransformf & hkbGeneratorOutput::getExtractedMotion() const {
    return *getTrackDataQsTransform(TRACK_EXTRACTED_MOTION);
}

inline const hkQsTransformf * hkbGeneratorOutput::getPoseLocal() const {
    return getTrackDataQsTransform(TRACK_POSE);
}

inline const float * hkbGeneratorOutput::getBoneWeights() const {
    return reinterpret_cast<const float *>(getPoseLocal() + m_tracks->m_trackHeaders[TRACK_POSE].m_numData);
}

inline const hkbGeneratorPartitionInfo & hkbGeneratorOutput::getPartitionInfo() const {
    return *reinterpret_cast<const hkbGeneratorPartitionInfo *>(getBoneWeights() + ((getNumBoneWeights() + 3) & ~3));
}

inline int hkbGeneratorOutput::getNumTracks() const {
    return m_tracks->m_masterHeader.m_numTracks;
}

inline int hkbGeneratorOutput::getNumData(int trackId) const {
    return trackExists(trackId) ? m_tracks->m_trackHeaders[trackId].m_numData : 0;
}

inline int hkbGeneratorOutput::getNumPoseLocal() const {
    return getNumData(TRACK_POSE);
}

inline int hkbGeneratorOutput::getNumBoneWeights() const {
    return trackExists(TRACK_POSE) ? m_tracks->m_trackHeaders[TRACK_POSE].m_numData + 1 : 0;
}

inline int hkbGeneratorOutput::getNumFloats() const {
    return getNumData(TRACK_FLOAT_SLOTS);
}

inline float * hkbGeneratorOutput::accessTrackDataReal(int trackId) {
    return reinterpret_cast<float *>(reinterpret_cast<char *>(m_tracks) + m_tracks->m_trackHeaders[trackId].m_dataOffset);
}

inline hkQsTransformf * hkbGeneratorOutput::accessTrackDataQsTransform(int trackId) {
    return reinterpret_cast<hkQsTransformf *>(reinterpret_cast<char *>(m_tracks) + m_tracks->m_trackHeaders[trackId].m_dataOffset);
}

inline hkQsTransformf & hkbGeneratorOutput::accessWorldFromModel() {
    return *accessTrackDataQsTransform(TRACK_WORLD_FROM_MODEL);
}

inline hkQsTransformf & hkbGeneratorOutput::accessExtractedMotion() {
    return *accessTrackDataQsTransform(TRACK_EXTRACTED_MOTION);
}

inline hkQsTransformf * hkbGeneratorOutput::accessPoseLocal() {
    return accessTrackDataQsTransform(TRACK_POSE);
}

inline float * hkbGeneratorOutput::accessBoneWeights() {
    return reinterpret_cast<float *>(accessPoseLocal() + m_tracks->m_trackHeaders[TRACK_POSE].m_numData);
}

inline hkbGeneratorPartitionInfo & hkbGeneratorOutput::accessPartitionInfo() {
    return *reinterpret_cast<hkbGeneratorPartitionInfo *>(accessBoneWeights() + ((getNumBoneWeights() + 3) & ~3));
}

inline bool hkbGeneratorOutput::isPoseAdditive() const {
    return m_tracks->m_trackHeaders[TRACK_POSE].m_flags.anyIsSet(TRACK_FLAG_ADDITIVE_POSE | TRACK_FLAG_ADDITIVE_DEPRECATED_POSE);
}
