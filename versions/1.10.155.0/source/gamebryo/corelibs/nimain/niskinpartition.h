#pragma once
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitset.h"

class BSGeometry;
class BSGeometrySegmentData;
class BSGeometrySegmentFlagData;
class BSShader;
class NiRTTI;
class NiStream;

class NiSkinPartition : public NiObject {
public:
    class Interaction {
    public:
        unsigned int m_uiBone;  // 0x0
        float m_fWeight;  // 0x4
    };
    class VertexInteractions : public NiTPrimitiveSet<NiSkinPartition::Interaction> {
    public:
        unsigned int GetBone(unsigned int i) const;
        float GetWeight(unsigned int) const;
        float FindWeight(unsigned int uiBone) const;
        bool RemoveBone(unsigned int uiBone);
        void Unitize();
        void SortByWeight();
        void Truncate(unsigned int uiBones);
        bool SameBones(const NiSkinPartition::VertexInteractions & kI) const;
    protected:
        static int CompareWeights(const void * pv0, const void * pv1);
    };
    class Partition {
    public:
        Partition();
        ~Partition();
        bool QGlobalVB() const;
        void MakeGlobalIndex();
        void LoadBinary(NiStream & kStream, void * apVB, bool abDynamicPos);
        void SaveBinary(NiStream & kStream, unsigned int auiVertexCount);
        bool IsEqual(const NiSkinPartition::Partition & kPartition);
        void PostPrecache(bool bKeepTriList);
        unsigned int GetStripLengthSum() const;
        BSGeometrySegmentData * QSegmentData() const;
        bool QLevelActive(unsigned int auiSingleLevelLOD, unsigned int auiLODIndex);
        static bool IsLevelActive(unsigned int auiSingleLevelLOD, unsigned int auiLODIndex, unsigned int auiLODLevel);
    protected:
        static const unsigned int MAX_MODES;
        static bool bPartitionActiveTableS[2][4][3];
    public:
        void * pRendererData;  // 0x0
        unsigned __int64 uiVertexDesc;  // 0x8
        NiPointer<BSGeometrySegmentData> spSegmentData;  // 0x10
        unsigned short * m_pusBones;  // 0x18
        float * m_pfWeights;  // 0x20
        unsigned short * m_pusVertexMap;  // 0x28
        unsigned char * m_pucBonePalette;  // 0x30
        unsigned short * m_pusTriList;  // 0x38
        unsigned short * m_pusStripLengths;  // 0x40
        unsigned short m_usVertices;  // 0x48
        unsigned short m_usTriangles;  // 0x4a
        unsigned short m_usBones;  // 0x4c
        unsigned short m_usStrips;  // 0x4e
        unsigned short m_usBonesPerVertex;  // 0x50
        unsigned char m_ucLODLevel;  // 0x52
        bool m_bGlobalVB;  // 0x53
    };
    class BoneSetMerger {
    public:
        BoneSetMerger(const NiSkinPartition::BoneSet & kSet0, const NiSkinPartition::BoneSet & kSet1);
        bool Done() const;
        unsigned short GetNext();
    protected:
        NiSkinPartition::BoneSetMerger & operator=(const NiSkinPartition::BoneSetMerger &);
        unsigned int m_uiIndex[2];  // 0x0
        unsigned short m_usEl[2];  // 0x8
        const NiSkinPartition::BoneSet & m_kSet0;  // 0x10
        const NiSkinPartition::BoneSet & m_kSet1;  // 0x18
    };
    class TriangleSet : public NiTPrimitiveSet<unsigned short> {
    public:
        void AddTriangles(unsigned int uiPartition, const unsigned int * puiTriangleToPartition, unsigned int uiTriangles);
    };
    class BoneSet : public NiTPrimitiveSet<unsigned short> {
    public:
        BoneSet();
        bool Contains(const NiSkinPartition::BoneSet & kThat) const;
        unsigned int MergedSize(const NiSkinPartition::BoneSet & kThat) const;
        void Merge(const NiSkinPartition::BoneSet & kThat);
        bool ContainsTriangle(const unsigned short * pusTriangle, const NiSkinPartition::VertexInteractions * pkVertex) const;
        bool ContainsVertex(const NiSkinPartition::VertexInteractions & kVertex) const;
        void Sort();
        void SetWValue(int);
        int QWValue();
    protected:
        static int CompareBones(const void * pv0, const void * pv1);
        int iWValue;  // 0x10
    };
    typedef NiTPrimitiveSet<NiSkinPartition::BoneSet *> NiBoneSetCollection;
    virtual const NiRTTI * GetRTTI() const;
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
    NiSkinPartition();
    virtual ~NiSkinPartition();
    void ReplacePartitions(NiSkinPartition::Partition * pkPartitions, unsigned int uiPartitions);
    bool GetGlobalVB() const;
    void UseGlobalVB(bool abTF);
    unsigned int GetPartitionCount() const;
    const NiSkinPartition::Partition * GetPartitions() const;
    NiSkinPartition::Partition * GetPartitions();
    void SetPartitions(NiSkinPartition::Partition *, unsigned int);
    bool GetLevelActive(unsigned int auiSingleLevelLOD, unsigned int auiLODIndex);
    static const NiRTTI ms_RTTI;
    static const unsigned int MAX_PARTITIONS;
    static const unsigned int MAX_BONES_PER_PARTITION;
protected:
    unsigned int m_uiPartitions;  // 0x10
    NiSkinPartition::Partition * m_pkPartitions;  // 0x18
public:
    void * pPositions;  // 0x20
    unsigned int uiVertexCount;  // 0x28
};

struct SkinRenderData {
    SkinRenderData(BSShader * apShader, BSGeometry * apGeom, void * apDecl, unsigned int auiSingleLevelLOD, unsigned int auiLODIndex);
    BSShader * pShader;  // 0x0
    BSGeometry * pGeometry;  // 0x8
    void * pDecl;  // 0x10
    unsigned int uiSingleLevelLOD;  // 0x18
    unsigned int uiLODIndex;  // 0x1c
    float fSkinLODLevel;  // 0x20
    unsigned int uiDynamicOffset;  // 0x24
    bool bSetupBones;  // 0x28
    bool bDisableSubIndex;  // 0x29
    const BSGeometrySegmentFlagData * pVisData;  // 0x30
};
