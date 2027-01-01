#pragma once
#include "bscore/bstarray.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"

class BSFixedString;
class BSTArrayHeapAllocator;
class NiRTTI;
class NiStream;
class hkaSkeleton;

class bhkPoseArray : public NiObject {
public:
    class bhkPose {
    public:
        bhkPose(const BSTArray<hkQsTransformf, BSTArrayHeapAllocator> &);
        bhkPose() {}
        ~bhkPose();
        const BSTArray<hkQsTransformf, BSTArrayHeapAllocator> &QBoneTransfA() const { return BoneTransfA; }
        void LoadBinary(NiStream &arStream);
        void SaveBinary(NiStream &arStream);
    protected:
        BSTArray<hkQsTransformf, BSTArrayHeapAllocator> BoneTransfA;
    };
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    static NiObject *CreateObject();
    bhkPoseArray(unsigned int auiNumBones, BSFixedString *apBoneNameA, unsigned int auiNumPose, bhkPose **apPoseA);
    bhkPoseArray();
    virtual ~bhkPoseArray();
    bool BoneMatch(const hkaSkeleton *apSkel);
    void CreatePoseForRagdoll(hkQsTransformf *apPoseTransfA, const hkaSkeleton *apSkeleton, unsigned int uiPoseIdx);
    unsigned int QNumBones();
    unsigned int QNumPoses();
    bhkPose *GetPoseAt(unsigned int);
    static const NiRTTI ms_RTTI;
protected:
    unsigned int uiNumBones;
    BSFixedString *BoneNameA;
    unsigned int uiNumPose;
    bhkPose **PoseA;
};
