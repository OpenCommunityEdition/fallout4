#pragma once

class hkClass;
class hkFinishLoadedObjectFlag;
class hkaMirroredSkeleton;
class hkaSkeleton;
class hkbGeneratorPartitionInfo;
struct hkInternalClassMember;

class hkbGeneratorPartitionInfo {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
private:
    hkbGeneratorPartitionInfo(const hkbGeneratorPartitionInfo &);
public:
    hkbGeneratorPartitionInfo(hkFinishLoadedObjectFlag);
    hkbGeneratorPartitionInfo();
    ~hkbGeneratorPartitionInfo();
    void initWithPartitionIndices(const hkaSkeleton &, const short *, int);
    void initWithAllPartitions(const hkaSkeleton &);
    void mirror(const hkaSkeleton &, const hkaMirroredSkeleton &);
    void setNumLodBones(const hkaSkeleton &, short);
    void mergePartitionInfos(const hkaSkeleton &, const hkbGeneratorPartitionInfo &);
    bool hasPartitions() const;
    bool hasRootBone() const;
    bool hasPartitionIndex(const short) const;
    bool hasBoneIndex(const short) const;
    bool hasSameNumBones(const hkbGeneratorPartitionInfo &, short) const;
    bool isAllPartitions() const;
    short getBoneIndexFromTrackIdx(const hkaSkeleton &, const short) const;
    short getTrackIndexFromBoneIndex(short) const;
    short getNumBones() const;
    short getMaxNumPartitions() const;
    const unsigned int * getUsedPartitionMask() const;
    const unsigned int * getUsedBoneMask() const;
    void setNumBones(const hkaSkeleton &, short);
private:
    void truncateMasksToLOD(const hkaSkeleton &);
    void truncateBoneMaskToNumBones(int);
    void truncatePartitionMaskToNumBones(const hkaSkeleton &, int);
public:
    static const hkInternalClassMember Members[0];
private:
    unsigned int m_boneMask[8];  // 0x0
    unsigned int m_partitionMask[1];  // 0x20
    short m_numBones;  // 0x24
    short m_numMaxPartitions;  // 0x26
};
