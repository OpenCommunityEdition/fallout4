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
        unsigned int m_uiBone;
        float m_fWeight;
    };
    class VertexInteractions : public NiTPrimitiveSet<Interaction> {
    public:
        unsigned int GetBone(unsigned int i) const;
        float GetWeight(unsigned int) const;
        float FindWeight(unsigned int uiBone) const;
        bool RemoveBone(unsigned int uiBone);
        void Unitize();
        void SortByWeight();
        void Truncate(unsigned int uiBones);
        bool SameBones(const VertexInteractions &kI) const;
    protected:
        static int CompareWeights(const void *pv0, const void *pv1);
    };
    class Partition {
    public:
        Partition();
        ~Partition();
        bool QGlobalVB() const { return m_bGlobalVB; }
        void MakeGlobalIndex();
        void LoadBinary(NiStream &kStream, void *apVB, bool abDynamicPos);
        void SaveBinary(NiStream &kStream, unsigned int auiVertexCount);
        bool IsEqual(const Partition &kPartition);
        void PostPrecache(bool bKeepTriList);
        unsigned int GetStripLengthSum() const;
        BSGeometrySegmentData *QSegmentData() const { return spSegmentData; }
        bool QLevelActive(unsigned int auiSingleLevelLOD, unsigned int auiLODIndex);
        static bool IsLevelActive(unsigned int auiSingleLevelLOD, unsigned int auiLODIndex, unsigned int auiLODLevel);
    protected:
        static const unsigned int MAX_MODES;
        static bool bPartitionActiveTableS[2][4][3];
    public:
        void *pRendererData;
        unsigned __int64 uiVertexDesc;
        NiPointer<BSGeometrySegmentData> spSegmentData;
        unsigned short *m_pusBones;
        float *m_pfWeights;
        unsigned short *m_pusVertexMap;
        unsigned char *m_pucBonePalette;
        unsigned short *m_pusTriList;
        unsigned short *m_pusStripLengths;
        unsigned short m_usVertices;
        unsigned short m_usTriangles;
        unsigned short m_usBones;
        unsigned short m_usStrips;
        unsigned short m_usBonesPerVertex;
        unsigned char m_ucLODLevel;
        bool m_bGlobalVB;
    };
    class BoneSet;
    class BoneSetMerger {
    public:
        BoneSetMerger(const BoneSet &kSet0, const BoneSet &kSet1);
        bool Done() const;
        unsigned short GetNext();
    protected:
        BoneSetMerger &operator=(const BoneSetMerger &);
        unsigned int m_uiIndex[2];
        unsigned short m_usEl[2];
        const BoneSet &m_kSet0;
        const BoneSet &m_kSet1;
    };
    class TriangleSet : public NiTPrimitiveSet<unsigned short> {
    public:
        void AddTriangles(unsigned int uiPartition, const unsigned int *puiTriangleToPartition, unsigned int uiTriangles);
    };
    class BoneSet : public NiTPrimitiveSet<unsigned short> {
    public:
        BoneSet();
        bool Contains(const BoneSet &kThat) const;
        unsigned int MergedSize(const BoneSet &kThat) const;
        void Merge(const BoneSet &kThat);
        bool ContainsTriangle(const unsigned short *pusTriangle, const VertexInteractions *pkVertex) const;
        bool ContainsVertex(const VertexInteractions &kVertex) const;
        void Sort();
        void SetWValue(int);
        int QWValue();
    protected:
        static int CompareBones(const void *pv0, const void *pv1);
        int iWValue;
    };
    typedef NiTPrimitiveSet<BoneSet *> NiBoneSetCollection;
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
    NiSkinPartition();
    virtual ~NiSkinPartition();
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    void ReplacePartitions(Partition *pkPartitions, unsigned int uiPartitions);
    bool GetGlobalVB() const;
    void UseGlobalVB(bool abTF);
    unsigned int GetPartitionCount() const;
    const Partition *GetPartitions() const;
    Partition *GetPartitions();
    void SetPartitions(Partition *, unsigned int);
    bool GetLevelActive(unsigned int auiSingleLevelLOD, unsigned int auiLODIndex);
    static const NiRTTI ms_RTTI;
    static const unsigned int MAX_PARTITIONS;
    static const unsigned int MAX_BONES_PER_PARTITION;
protected:
    unsigned int m_uiPartitions;
    Partition *m_pkPartitions;
public:
    void *pPositions;
    unsigned int uiVertexCount;
};

struct SkinRenderData {
    SkinRenderData(BSShader *apShader, BSGeometry *apGeom, void *apDecl, unsigned int auiSingleLevelLOD, unsigned int auiLODIndex) :
        pShader(apShader),
        pGeometry(apGeom),
        pDecl(apDecl),
        uiSingleLevelLOD(auiSingleLevelLOD),
        uiLODIndex(auiLODIndex),
        fSkinLODLevel(0.0f),
        uiDynamicOffset(-1),
        bSetupBones(false),
        bDisableSubIndex(false),
        pVisData(0) {}

    BSShader *pShader;
    BSGeometry *pGeometry;
    void *pDecl;
    unsigned int uiSingleLevelLOD;
    unsigned int uiLODIndex;
    float fSkinLODLevel;
    unsigned int uiDynamicOffset;
    bool bSetupBones;
    bool bDisableSubIndex;
    const BSGeometrySegmentFlagData *pVisData;
};

#include "gamebryo/corelibs/nimain/niskinpartition.inl"
