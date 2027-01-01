#pragma once
#include "havok/animation/animation/playback/control/hkaanimationcontrollistener.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/animation/animation/animation/hkaannotationtrack.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkQsTransformf;
class hkaAnimationControl;
class hkaSkeleton;
struct hkContainerHeapAllocator;

class hkaAnimatedSkeleton : public hkReferencedObject, protected hkaAnimationControlListener {
public:
    struct BoneAnnotation {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        unsigned short m_boneID;  // 0x0
        hkaAnnotationTrack::Annotation m_annotation;  // 0x8
    };
    virtual void stepDeltaTime(float);
    virtual void sampleAndCombineAnimations(hkQsTransformf *, float *) const;
    virtual void sampleAndCombinePartialAnimations(hkQsTransformf *, unsigned int, float *, unsigned int) const;
    virtual void sampleAndCombineSingleBone(hkQsTransformf *, short) const;
    virtual void sampleAndCombineSingleSlot(float *, short) const;
    virtual void sampleAndCombineIndividualBones(hkQsTransformf *, short *, unsigned int) const;
    virtual void sampleAndCombineIndividualSlots(float *, short *, unsigned int) const;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkaAnimatedSkeleton(const hkaSkeleton *);
    virtual ~hkaAnimatedSkeleton();
    const hkaSkeleton * getSkeleton() const;
    float getReferencePoseWeightThreshold() const;
    void setReferencePoseWeightThreshold(float);
    void getDeltaReferenceFrame(float, hkQsTransformf &) const;
    void addAnimationControl(hkaAnimationControl *);
    void removeAnimationControl(hkaAnimationControl *);
    int getNumAnimationControls() const;
    hkaAnimationControl * getAnimationControl(int) const;
    unsigned int getNumAnnotations(float) const;
    unsigned int getAnnotations(float, hkaAnimatedSkeleton::BoneAnnotation *, unsigned int) const;
    bool hasOnlyQuantizedAnimations() const;
protected:
    virtual void controlDeletedCallback(hkaAnimationControl *);
    void sampleAndCombineInternal(hkQsTransformf *, unsigned int, float *, unsigned int, bool) const;
    void sampleAndCombineIndividual(unsigned int, const short *, hkQsTransformf *, unsigned int, const short *, float *) const;
    hkArray<hkaAnimationControl *, hkContainerHeapAllocator> m_animationControls;  // 0x20
    const hkaSkeleton * m_skeleton;  // 0x30
    float m_referencePoseWeightThreshold;  // 0x38
    int m_numQuantizedAnimations;  // 0x3c
};
