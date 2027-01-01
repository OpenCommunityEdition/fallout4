#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141ec7d60
// hkaSplineCompressedAnimation::hkaSplineCompressedAnimation   hkasplinecompressedanimationctor.cpp:68
namespace f4m_141ec7d70 {
// src: PC_PDB_2019 0x141ec7d70

class hkaAnimation
{
protected:
	hkaAnimation(const hkaAnimation& arOther);

public:
	virtual ~hkaAnimation();

private:
	unsigned char m_reserved[0x30];	// +0x08
};

class hkaInterleavedUncompressedAnimation : public hkaAnimation
{
private:
	unsigned char m_reserved[0x28];	// +0x38
};

// The resizable array the animation keeps its blocks in: the payload pointer, the element count and
// the capacity word whose top bit marks a buffer that must not be freed.
class hkArrayBase
{
public:
	hkArrayBase() : m_pData(0), m_iSize(0), m_iCapacityAndFlags((int)0x80000000u) {}

private:
	void* m_pData;				// +0x00
	int m_iSize;				// +0x08
	int m_iCapacityAndFlags;	// +0x0c
};

class hkaSplineCompressedAnimation : public hkaAnimation
{
public:
	struct PerTrackCompressionParams;
	struct AnimationCompressionParams;

	hkaSplineCompressedAnimation(const hkaInterleavedUncompressedAnimation& raw,
								 const PerTrackCompressionParams& trackParams,
								 const AnimationCompressionParams& animationParams);

private:
	void initialize(const hkaInterleavedUncompressedAnimation& raw,
					const PerTrackCompressionParams& trackParams,
					const AnimationCompressionParams& animationParams);

	int m_numFrames;				// +0x38
	int m_numBlocks;				// +0x3c
	int m_maxFramesPerBlock;		// +0x40
	int m_maskAndQuantizationSize;	// +0x44
	float m_blockDuration;			// +0x48
	float m_blockInverseDuration;	// +0x4c
	float m_frameDuration;			// +0x50
	int m_reserved54;				// +0x54
	hkArrayBase m_blockOffsets;		// +0x58
	hkArrayBase m_floatBlockOffsets;	// +0x68
	hkArrayBase m_transformOffsets;	// +0x78
	hkArrayBase m_floatOffsets;		// +0x88
	hkArrayBase m_data;				// +0x98
	int m_endian;					// +0xa8
};

hkaSplineCompressedAnimation::hkaSplineCompressedAnimation(const hkaInterleavedUncompressedAnimation& raw,
														   const PerTrackCompressionParams& trackParams,
														   const AnimationCompressionParams& animationParams)
	: hkaAnimation(raw)
{
	initialize(raw, trackParams, animationParams);
}
}   // namespace f4m_141ec7d70

// @f4 0x141ec8540
// hkaSplineCompressedAnimation::initialize   hkasplinecompressedanimationctor.cpp:76
namespace f4m_141ec8550 {
class hkaAnimation : public hkReferencedObject {
public:
    int m_type;
    float m_duration;
    int m_numberOfTransformTracks, m_numberOfFloatTracks;
};
class hkaInterleavedUncompressedAnimation : public hkaAnimation {};
class hkaSplineCompressedAnimation : public hkaAnimation {
public:
    struct TrackCompressionParams {
        float m_rotationTolerance, m_translationTolerance, m_scaleTolerance, m_floatingTolerance;
        unsigned short m_rotationDegree, m_translationDegree, m_scaleDegree, m_floatingDegree;
        enum RotationQuantization { POLAR32 };
        enum ScalarQuantization { BITS8 };
        hkEnum<RotationQuantization, unsigned char> m_rotationQuantizationType;
        hkEnum<ScalarQuantization, unsigned char> m_translationQuantizationType, m_scaleQuantizationType, m_floatQuantizationType;
    };
    struct PerTrackCompressionParams {
        hkArray<TrackCompressionParams> m_parameterPalette;
        hkArray<int> m_trackIndexToPaletteIndex;
        hkArray<int> m_floatTrackIndexToPaletteIndex;
    };
    struct AnimationCompressionParams;
private:
    void initialize(const hkaInterleavedUncompressedAnimation&, const TrackCompressionParams&, const AnimationCompressionParams&);
    void initialize(const hkaInterleavedUncompressedAnimation&, const PerTrackCompressionParams&, const AnimationCompressionParams&);
};

// src: PC_PDB_2019 0x141ec8550
void hkaSplineCompressedAnimation::initialize(const hkaInterleavedUncompressedAnimation& raw, const TrackCompressionParams& trackParams, const AnimationCompressionParams& animationParams) {
    PerTrackCompressionParams ptcp;
    ptcp.m_parameterPalette.pushBack(trackParams);
    ptcp.m_trackIndexToPaletteIndex.setSize(raw.m_numberOfTransformTracks);
    ptcp.m_floatTrackIndexToPaletteIndex.setSize(raw.m_numberOfFloatTracks);
    for (int i = 0; i < raw.m_numberOfTransformTracks; ++i)
        ptcp.m_trackIndexToPaletteIndex[i] = 0;
    for (int i = 0; i < raw.m_numberOfFloatTracks; ++i)
        ptcp.m_floatTrackIndexToPaletteIndex[i] = 0;
    initialize(raw, ptcp, animationParams);
}
}   // namespace f4m_141ec8550
