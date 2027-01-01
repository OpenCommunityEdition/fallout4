#pragma once
#include "havok/source/common/base/container/bitfield/hkbitfield.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hkQsTransformf;
class hkbGeneratorPartitionInfo;

class hkbGeneratorOutput {
public:
    enum TrackTypes {
        TRACK_TYPE_REAL,
        TRACK_TYPE_QSTRANSFORM,
        TRACK_TYPE_BINARY,
    };
    enum PoseTracks {
        START_OF_POSE_TRACKS,
        TRACK_WORLD_FROM_MODEL = 0,
        TRACK_EXTRACTED_MOTION,
        TRACK_POSE,
        END_OF_POSE_TRACKS,
        START_OF_POSE_DATA_TRACKS = 3,
        TRACK_FLOAT_SLOTS = 3,
        TRACK_ATTRIBUTES,
        END_OF_POSE_DATA_TRACKS,
    };
    enum FeatureTracks {
        START_OF_FEATURE_TRACKS = 5,
        TRACK_DOCKING_CONTROLS = 5,
        END_OF_FEATURE_TRACKS,
    };
    enum PhysicsOptionalTracks {
        START_OF_OPTIONAL_PHYSICS_TRACKS = 6,
        START_OF_HAND_IK_TRACKS = 6,
        TRACK_HAND_IK_CONTROLS_0 = 6,
        TRACK_HAND_IK_CONTROLS_1,
        TRACK_HAND_IK_CONTROLS_2,
        TRACK_HAND_IK_CONTROLS_3,
        END_OF_HAND_IK_TRACKS,
        END_OF_OPTIONAL_PHYSICS_TRACKS = 10,
        HAND_IK_CONTROLS_TRACK_COUNT = 4,
    };
    enum PhysicsRequiredTracks {
        START_OF_PHYSICS_TRACKS = 10,
        TRACK_CHARACTER_CONTROLLER_CONTROLS = 10,
        START_OF_RAGDOLL_TRACKS,
        TRACK_RIGID_BODY_RAGDOLL_CONTROLS = 11,
        TRACK_RIGID_BODY_RAGDOLL_BLEND_TIME,
        TRACK_POWERED_RAGDOLL_CONTROLS,
        TRACK_POWERED_RAGDOLL_WORLD_FROM_MODEL_MODE,
        TRACK_KEYFRAMED_RAGDOLL_BONES,
        TRACK_KEYFRAME_TARGETS,
        TRACK_ANIMATION_BLEND_FRACTION,
        END_OF_RAGDOLL_TRACKS,
        TRACK_FOOT_IK_CONTROLS = 18,
        END_OF_PHYSICS_TRACKS,
    };
    enum AiRequiredTracks {
        START_OF_AI_TRACKS = 19,
        TRACK_AI_CONTROL_CONTROLS_BLENDABLE = 19,
        TRACK_AI_CONTROL_CONTROLS_NON_BLENDABLE,
        END_OF_AI_TRACKS,
    };
    enum TrackCounts {
        NUM_POSE_TRACKS = 3,
        NUM_POSE_DATA_TRACKS = 5,
        NUM_DOCKING_TRACKS,
        NUM_HAND_IK_TRACKS = 10,
        NUM_CHARACTER_CONTROL_TRACKS,
        NUM_RAGDOLL_TRACKS = 18,
        NUM_FOOT_IK_TRACKS,
        NUM_PHYSICS_TRACKS = 19,
        NUM_STANDARD_TRACKS = 19,
        NUM_AI_TRACKS = 21,
        NUM_TRACKS = 21,
    };
    enum TrackFlags {
        TRACK_FLAG_ADDITIVE_POSE = 1,
        TRACK_FLAG_ADDITIVE_DEPRECATED_POSE,
        TRACK_FLAG_PALETTE = 4,
        TRACK_FLAG_SPARSE = 8,
        TRACK_FLAG_DISABLED = 16,
    };
    struct TrackHeader {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        short m_capacity;  // 0x0
        short m_numData;  // 0x2
        short m_dataOffset;  // 0x4
        short m_elementSizeBytes;  // 0x6
        float m_onFraction;  // 0x8
        hkFlags<hkbGeneratorOutput::TrackFlags, signed char> m_flags;  // 0xc
        hkEnum<hkbGeneratorOutput::TrackTypes, signed char> m_type;  // 0xd
    };
    struct TrackMasterHeader {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        int m_numBytes;  // 0x0
        int m_numTracks;  // 0x4
        signed char m_unused[8];  // 0x8
    };
    struct Tracks {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkbGeneratorOutput::TrackMasterHeader m_masterHeader;  // 0x0
        hkbGeneratorOutput::TrackHeader m_trackHeaders[1];  // 0x10
    };
    class ConstTrack {
    public:
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        ConstTrack(hkbGeneratorOutput::TrackHeader * header, float * data);
        const hkbGeneratorOutput::TrackHeader * getTrackHeader() const;
        const float * getDataReal() const;
        const hkQsTransformf * getDataQsTransform() const;
        const signed char * getIndices() const;
        bool isValid() const;
        int getNumData() const;
        int getCapacity() const;
        int getElementSizeBytes() const;
        hkbGeneratorOutput::TrackTypes getType() const;
        float getOnFraction() const;
        bool isPalette() const;
        bool isSparse() const;
    protected:
        hkbGeneratorOutput::TrackHeader * m_header;  // 0x0
        float * m_data;  // 0x8
    };
    class Track : public hkbGeneratorOutput::ConstTrack {
    public:
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        Track(hkbGeneratorOutput::TrackHeader * header, float * data);
        float * accessDataReal();
        hkQsTransformf * accessDataQsTransform();
        signed char * accessIndices() const;
        void setDataReal(int, const float &);
        void setDataReal(const float *, int);
        void setDataQsTransform(int, const hkQsTransformf &);
        void setDataQsTransform(const hkQsTransformf *, int);
        void setValid();
        void setOnFraction(float);
        void setNumData(short numData);
    };
    struct OutputSetup {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        OutputSetup();
        int m_numBones;  // 0x0
        int m_numRagdollBones;  // 0x4
        int m_numAttributes;  // 0x8
        int m_numHands;  // 0xc
        int m_numFloatSlots;  // 0x10
        int m_numTracks;  // 0x14
        hkBitField m_enabledTracks;  // 0x18
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbGeneratorOutput(int);
    hkbGeneratorOutput(hkbGeneratorOutput::Tracks *);
    hkbGeneratorOutput(const hkbGeneratorOutput::OutputSetup &);
    hkbGeneratorOutput();
    ~hkbGeneratorOutput();
    void clearTracks();
    void setValid(int trackId);
    bool isValid(int trackId) const;
    bool trackExists(int trackId) const;
    hkbGeneratorOutput::ConstTrack getTrack(int) const;
    hkbGeneratorOutput::Track accessTrack(int trackId);
    hkbGeneratorOutput::TrackHeader & accessTrackHeader(int);
    hkbGeneratorOutput::Tracks * accessTracks();
    const hkbGeneratorOutput::Tracks * getTracks() const;
    const float * getTrackDataReal(int trackId) const;
    const hkQsTransformf * getTrackDataQsTransform(int trackId) const;
    const hkQsTransformf & getWorldFromModel() const;
    const hkQsTransformf & getExtractedMotion() const;
    const hkQsTransformf * getPoseLocal() const;
    const float * getBoneWeights() const;
    const hkbGeneratorPartitionInfo & getPartitionInfo() const;
    const float * getFloats() const;
    const float * getAttributes() const;
    int getNumTracks() const;
    int getNumEnabledTracks() const;
    int getNumPoseLocal() const;
    int getNumRagdollBones() const;
    int getNumBoneWeights() const;
    int getNumFloats() const;
    int getNumAttributes() const;
    int getNumData(int) const;
    int getCapacity(int) const;
    float * accessTrackDataReal(int trackId);
    hkQsTransformf * accessTrackDataQsTransform(int trackId);
    hkQsTransformf & accessWorldFromModel();
    hkQsTransformf & accessExtractedMotion();
    hkQsTransformf * accessPoseLocal();
    float * accessBoneWeights();
    hkbGeneratorPartitionInfo & accessPartitionInfo();
    void setPoseAdditive(signed char);
    bool isPoseAdditive() const;
    signed char getPoseAdditive() const;
    void setPoseLocalDense();
    void clearPoseData();
private:
    hkbGeneratorOutput::Tracks * m_tracks;  // 0x0
    bool m_deleteTracks;  // 0x8
};
