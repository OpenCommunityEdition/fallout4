#pragma once
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/animation/animation/animation/hkaanimation.h"
#include "havok/source/animation/animation/animation/hkaannotationtrack.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"

class hkQsTransformf;
class hkQuaternionf;
class hkStringPtr;
class hkaMirroredSkeleton;
class hkaPose;
struct hkContainerHeapAllocator;
template <class T> class hkArrayBase;

class hkaMirroredSkeleton : public hkReferencedObject {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkaMirroredSkeleton(const hkaSkeleton *);
    virtual ~hkaMirroredSkeleton();
    const hkaSkeleton::Partition * getPartitions() const;
    int getNumPartitions() const;
    void mirrorRegularBone(hkQsTransformf &, int) const;
    void mirrorAdditiveBone(hkQsTransformf &, int) const;
    void mirrorExtractedMotion(hkQsTransformf &) const;
    void mirrorPairedBone(hkQsTransformf &, int, bool) const;
    void setAllBoneInvariantsFromReferencePose(const hkQuaternionf &, float);
    void setAllBoneInvariantsFromSymmetricPose(const hkQuaternionf &, float, const hkQsTransformf *);
    void setAllBoneInvariantsFromSymmetricPose(const hkQuaternionf &, float, const hkaPose &);
    const hkQuaternionf & getBoneInvariant(int) const;
    void setBoneInvariant(int, const hkQuaternionf &);
    void setPartitionPairMap(const short *, int);
    short getPartitionPair(short) const;
    void setBonePair(short, short);
    void setBonePairMap(const short *, int);
    short getBonePair(short) const;
    void setAnnotationPair(hkaAnnotationTrack::Annotation *, hkaAnnotationTrack::Annotation *);
    void setAnnotationNamePair(const char *, const char *);
    const char * getAnnotationNamePair(const char *) const;
    void clearAllAnnotationPairs();
    static void computeBonePairingFromNames(const hkArrayBase<hkStringPtr> &, const hkArrayBase<hkStringPtr> &, const hkaSkeleton *, short *);
    void computeBonePairingFromNames(const hkArrayBase<hkStringPtr> &, const hkArrayBase<hkStringPtr> &);
    static void computePartitionPairingFromNames(const hkArrayBase<hkStringPtr> &, const hkArrayBase<hkStringPtr> &, const hkaSkeleton *, short *);
    void computePartitionPairingFromNames(const hkArrayBase<hkStringPtr> &, const hkArrayBase<hkStringPtr> &);
    static int getNumDataChunks();
    void getDataChunks(hkaAnimation::DataChunk *) const;
    static const hkaMirroredSkeleton * convertDataChunks(hkaAnimation::DataChunk *);
    static void mirrorBonesNormal(hkQsTransformf *, const short *, const hkQuaternionf *, const short *, int);
    static void mirrorBonesAdditive(hkQsTransformf *, const short *, const hkQuaternionf *, const short *, int);
    const short * getBonePairMap() const;
    const hkQuaternionf * getInvariants() const;
private:
    int getBoneParent(int) const;
    void canonicalize(hkQuaternionf &, float, const hkQuaternionf *, int);
    static void inplaceSwap(hkQsTransformf *, const short *, int);
    int numBones() const;
    short * m_bonePairMap;  // 0x10
    short * m_partitionPairMap;  // 0x18
    const hkaSkeleton * m_skeleton;  // 0x20
    const short * m_parentIndices;  // 0x28
    int m_numBones;  // 0x30
    hkQuaternionf * m_boneInvariants;  // 0x38
    hkStringMap<const char *, hkContainerHeapAllocator> m_annotationNameMap;  // 0x40
    const hkaSkeleton::Partition * m_partitions;  // 0x58
    short m_numPartitions;  // 0x60
};
