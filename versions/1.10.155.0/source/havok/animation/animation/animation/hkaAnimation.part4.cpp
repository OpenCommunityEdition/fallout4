#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <cstdint>

// @f4 0x141a61300
// hkaAnimation::getDataChunks   hkaanimation.cpp:141
namespace f4m_141a61310 {
extern char DAT_142dfe6e0;
extern const char DAT_142dfe720[];

void hkErrStream_ctor(void* out, void* buffer, int size);
void hkOstream_op_shift_left(void* str, const char* format);
int hkError_messageError(uint32_t id, void* buffer, const char* file, int line);
void hkErrStream_dtor(void* str);

void hkaAnimation_getDataChunks()
{
    char buffer[0x200];
    char message[0x20];

    hkErrStream_ctor(message, buffer, 0x200);
    hkOstream_op_shift_left(message, &DAT_142dfe6e0);

    if (hkError_messageError(0x54e32124, buffer, DAT_142dfe720, 0x90))
        __debugbreak();

    hkErrStream_dtor(message);
}
}   // namespace f4m_141a61310

// @f4 0x141a61450
// hkaAnimation::getAnnotations   hkaanimation.cpp:68
namespace f4m_141a61460 {
class hkaAnimatedReferenceFrame;

class hkaAnnotationTrack
{
public:
    struct Annotation
    {
        hkReal m_time;
        hkStringPtr m_text;
    };

    hkStringPtr m_trackName;
    hkArray<Annotation, hkContainerHeapAllocator> m_annotations;
};

class hkaAnimation : public hkReferencedObject
{
public:
    struct TrackAnnotation
    {
        hkUint16 m_trackID;
        hkaAnnotationTrack::Annotation m_annotation;
    };

    enum AnimationType : int;

    virtual hkUint32 getAnnotations(hkReal startTimeR, hkReal deltaTime, TrackAnnotation* annotations, hkUint32 maxNumAnnotations) const;

    hkEnum<AnimationType, int> m_type;
    hkReal m_duration;
    int m_numberOfTransformTracks;
    int m_numberOfFloatTracks;
    hkRefPtr<const hkaAnimatedReferenceFrame> m_extractedMotion;
    hkArray<hkaAnnotationTrack, hkContainerHeapAllocator> m_annotationTracks;
};

// src: PC_PDB_2019 0x141a61460
hkUint32 hkaAnimation::getAnnotations(hkReal startTimeR, hkReal deltaTime, TrackAnnotation* annotations, hkUint32 maxNumAnnotations) const
{
    if (maxNumAnnotations == 0)
    {
        return 0;
    }

    hkSimdFloat32 startTime;
    startTime.setFromFloat(startTimeR);
    hkSimdFloat32 delta;
    delta.setFromFloat(deltaTime);
    hkSimdFloat32 endTime;
    endTime.setAdd(startTime, delta);
    hkSimdFloat32 duration;
    duration.setFromFloat(m_duration);

    hkSimdFloat32 wrappedEnd;
    wrappedEnd.setSelect(duration.less(endTime), endTime - duration, hkSimdFloat32::getConstant<HK_QUADREAL_MINUS_MAX>());

    hkUint32 numAnnotations = 0;
    // Q14: local reference to m_annotationTracks preserves the original r14/r15 register assignment
    const hkArray<hkaAnnotationTrack, hkContainerHeapAllocator>& tracks = m_annotationTracks;
    const int numTracks = tracks.getSize();
    for (hkUint16 t = 0; t < numTracks; ++t)
    {
        const hkaAnnotationTrack& track = tracks[t];
        const int numTrackAnnotations = track.m_annotations.getSize();
        for (int a = 0; a < numTrackAnnotations; ++a)
        {
            hkSimdFloat32 annotationTime;
            annotationTime.setFromFloat(track.m_annotations[a].m_time);
            hkVector4fComparison inRange;
            inRange.setAnd(annotationTime.less(endTime), annotationTime.greaterEqual(startTime));
            inRange.setOr(inRange, annotationTime.less(wrappedEnd));
            if (inRange.anyIsSet())
            {
                TrackAnnotation& out = annotations[numAnnotations];
                out.m_trackID = t;
                out.m_annotation = track.m_annotations[a];
                // Q14: post-increment in comparison matches original ebp/esi allocation for numAnnotations and a
                if (numAnnotations++ + 1 == maxNumAnnotations)
                {
                    return numAnnotations;
                }
            }
        }
    }
    return numAnnotations;
}
}   // namespace f4m_141a61460
