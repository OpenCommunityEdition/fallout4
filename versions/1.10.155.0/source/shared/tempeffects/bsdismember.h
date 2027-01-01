#pragma once
#include <xmmintrin.h>
#include "bscore/bscoremath.h"
#include "bscore/bsnonreentrantspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstlocklessqueue.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bspointerhandle.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "shared/misc/handletypes.h"
#include "shared/tesforms/character/bgsbodypartdefs.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"

class Actor;
class ActorValueInfo;
class BGSDismembermentManager;
class BSDismembermentExtraData;
class BSDismembermentLimbExtraData;
class BSFixedString;
class BSShaderTextureSet;
class BSSubIndexTriShape;
class BSTArrayHeapAllocator;
class INISettingCollection;
class NiAVObject;
class NiNode;
class NiRTTI;
class NiTransform;
class TESObjectREFR;
struct BSTObjectArenaScrapAlloc;
struct DISMEMBERMENT_CREATION_DATA;
struct FinalizeDismembermentData;
struct HavokBodySaveLoad;
template <class T, class U, int V> class BSTObjectArena;
template <class T, class U> class BSPointerHandle;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class NiPointer;
template <class T> class SettingT;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <int T, int U> class BSUntypedPointerHandle;
template <int T> struct BSTObjectArenaScrapAlignAlloc;
namespace BSDismember { class DismembermentData; struct ComputeSegmentData; struct DismemberCSData; struct MeatCapData; struct VertexData; }
namespace BSGraphics { class IndexBuffer; class StructuredBuffer; class TriShapeDataAccess; class VertexBuffer; }

namespace BSDismember {

enum FilterCutType {
    FILTER_CUT_NONE,
    FILTER_CUT_BODY,
    FILTER_CUT_LIMB,
    FILTER_CUT_STUMP = 4,
    FILTER_CUT_BODY_MEAT_CUFF = 8,
    FILTER_CUT_LIMB_MEAT_CUFF = 16,
};

struct MeatCapData {
    struct EdgeIntersect {
        EdgeIntersect() : uiIntersectedVert(0), uiNumIntersections(0) {}
        ~EdgeIntersect() {}
        unsigned __int64 uiTriID[64];  // 0x0
        unsigned short uiEdgeVert0;  // 0x200
        unsigned short uiEdgeVert1;  // 0x202
        unsigned short uiIntersectedVert;  // 0x204
        unsigned short uiNumIntersections;  // 0x206
    };
    MeatCapData();
    ~MeatCapData() {}
    BSSubIndexTriShape * CreateTriShapeFromData();
    void Init();
    NiPoint3 VertexA[2048];  // 0x0
    NiPoint3 NormalA[2048];  // 0x6000
    NiPoint3 BinormalA[2048];  // 0xc000
    NiPoint3 TangentA[2048];  // 0x12000
    NiPoint2 TexCoord0A[2048];  // 0x18000
    NiPoint2 TexCoord1A[2048];  // 0x1c000
    NiColorA ColorA[2048];  // 0x20000
    NiColorA SkinBoneWeightsA[2048];  // 0x28000
    unsigned char SkinBoneIndicesA[8192];  // 0x30000
    float EyeData[2048];  // 0x32000
    unsigned short IndexA[6144];  // 0x34000
    unsigned short OldToNewIndexArray[6144];  // 0x37000
    BSDismember::MeatCapData::EdgeIntersect EdgeIntersectA[6144];  // 0x3a000
    unsigned short ucFlags[2048];  // 0x346000
    unsigned short uiIndexCount;  // 0x347000
    unsigned short uiVertCount;  // 0x347002
    unsigned short OldToNewIndexCount;  // 0x347004
    unsigned int EdgeIntersectCount;  // 0x347008
};

struct VertexData {
private:
    VertexData(const BSDismember::VertexData &);
public:
    VertexData();
    ~VertexData();
private:
    BSDismember::VertexData & operator=(const BSDismember::VertexData &);
public:
    NiColorA Color;  // 0x0
    NiColorA BoneWeights;  // 0x10
    NiPoint3A Position;  // 0x20
    NiPoint3A Normal;  // 0x30
    NiPoint3A Binormal;  // 0x40
    NiPoint3A Tangent;  // 0x50
    NiPoint2 TexCoord0;  // 0x60
    NiPoint2 TexCoord1;  // 0x70
    unsigned char uiBoneIndex[4];  // 0x80
    unsigned short uiOriginalIndex;  // 0x90
    unsigned short uiMyIndex;  // 0xa0
    float fEyeData;  // 0xb0
};

struct ComputeSegmentData {
    unsigned int StartIndexNumPrimitives;  // 0x0
    unsigned int ForceNoCut;  // 0x4
    unsigned int ForceBody;  // 0x8
    unsigned int ForceLimb;  // 0xc
};

struct DismemberOutput {
    DismemberOutput();
    NiPoint3A MinExtents;  // 0x0
    NiPoint3A MaxExtents;  // 0x10
    unsigned int IndexBufferSize[4];  // 0x20
    unsigned int IndexBufferSize2[4];  // 0x30
    unsigned int BoneUsage[8];  // 0x40
    unsigned int VertexBufferSize;  // 0x60
};

struct DismemberCSData {
    DismemberCSData(BSSubIndexTriShape * apTri, const __m128 & arCutPos, const __m128 & arCutNormal, const NiTransform & arSharedXForm, const NiTransform & arReferencePose, const unsigned int aSegmentId);
    void ClearBuffers();
    void DeleteBuffers();
    NiPoint3A RefPoseBinormal;  // 0x0
    NiPoint3A RefPoseTangent;  // 0x10
    NiTransform RefPose;  // 0x20
    BSDismember::DismemberOutput DismembermentComputeOutput;  // 0x60
    unsigned int OriginalStride;  // 0xd0
    unsigned int NewStride;  // 0xd4
    unsigned __int64 OriginalVertexDesc;  // 0xd8
    unsigned __int64 NewVertexDesc;  // 0xe0
    unsigned int CreatedVertexBufferSize;  // 0xe8
    BSGraphics::VertexBuffer * pNewVertexBuffer;  // 0xf0
    unsigned int NewVertexBufferSize;  // 0xf8
    BSGraphics::StructuredBuffer * pOutputStructuredBuffer;  // 0x100
    BSGraphics::IndexBuffer * pNewBodyIndexBuffer;  // 0x108
    unsigned int NewBodyIndexBufferSize;  // 0x110
    BSGraphics::IndexBuffer * pNewLimbIndexBuffer;  // 0x118
    unsigned int NewLimbIndexBufferSize;  // 0x120
    unsigned int NewSubsegmentBufferSize;  // 0x124
    BSGraphics::IndexBuffer * pNewStumpIndexBuffer;  // 0x128
    BSGraphics::IndexBuffer * pNewLimbStumpIndexBuffer;  // 0x130
    BSGraphics::IndexBuffer * pNewBodyMeatCuffIndexBuffer;  // 0x138
    BSGraphics::IndexBuffer * pNewLimbMeatCuffIndexBuffer;  // 0x140
    NiTransform SharedXForm;  // 0x150
    NiTransform OriginOffset;  // 0x190
    __m128 CutPos;  // 0x1d0
    __m128 CutNormal;  // 0x1e0
    NiPointer<BSSubIndexTriShape> pOriginalTri;  // 0x1f0
    unsigned int SegmentId;  // 0x1f8
};

class DismembermentData {
public:
    struct InitParams {
    private:
        InitParams(const BSDismember::DismembermentData::InitParams &);
    public:
        InitParams(BSSubIndexTriShape * apTri, const __m128 & arvCutPos, const __m128 & arvCutNormal, const NiTransform & arSharedXForm, const NiTransform & arOriginOffset);
    private:
        BSDismember::DismembermentData::InitParams & operator=(const BSDismember::DismembermentData::InitParams &);
    public:
        const NiTransform kSharedXForm;  // 0x0
        const NiTransform kOriginOffset;  // 0x40
        const __m128 vCutPos;  // 0x80
        const __m128 vCutNormal;  // 0x90
        BSSubIndexTriShape * pOriginalTri;  // 0xa0
    };
private:
    DismembermentData(const BSDismember::DismembermentData & arInitParams);
public:
    DismembermentData(const BSDismember::DismembermentData::InitParams & arInitParams);
    ~DismembermentData();
    BSSubIndexTriShape *QOriginalTri() const { return pOriginalTri; }
    BSDismember::MeatCapData *QMeatCapData() { return &MCData; }
    const BSDismember::MeatCapData * QMeatCapData() const;
    const unsigned char *QVertices() const { return pVerts; }
    unsigned short QIndex(unsigned int auiIndex) const { return pIndices[auiIndex]; }
    const unsigned char * QBones() const;
    void SetFlag(unsigned int auiIndex, unsigned char ucFlag) {
        if (auiIndex < uiNumTris)
            pFlags[auiIndex] = ucFlag;
    }
    unsigned char QFlag(unsigned int) const;
    const unsigned __int64 QVertexDesc() const { return uiVertDesc; }
    const unsigned int QStride() const { return uiStride; }
private:
    BSDismember::DismembermentData & operator=(const BSDismember::DismembermentData &);
    BSDismember::MeatCapData MCData;  // 0x0
public:
    NiTransform kRefPose;  // 0x347010
    const NiTransform kSharedXForm;  // 0x347050
    const NiTransform kOriginOffset;  // 0x347090
    const __m128 vCutPos;  // 0x3470d0
    const __m128 vCutNormal;  // 0x3470e0
    __m128 vMinExtents;  // 0x3470f0
    __m128 vMaxExtents;  // 0x347100
private:
    BSSubIndexTriShape * pOriginalTri;  // 0x347110
    BSGraphics::TriShapeDataAccess * pTriData;  // 0x347118
    BSGraphics::TriShapeDataAccess * pCustomData;  // 0x347120
    const unsigned char * pVerts;  // 0x347128
    const unsigned short * pIndices;  // 0x347130
    const unsigned char * pBones;  // 0x347138
    unsigned char * pFlags;  // 0x347140
    unsigned __int64 uiVertDesc;  // 0x347148
    unsigned int uiStride;  // 0x347150
public:
    unsigned int uiSegment;  // 0x347154
    unsigned int uiSubSegment;  // 0x347158
    unsigned int uiNumTris;  // 0x34715c
    bool bNoBodyStump;  // 0x347160
    bool bForceBody;  // 0x347161
    bool bForceLimb;  // 0x347162
    bool bValid;  // 0x347163
};

}  // namespace BSDismember

class BSDismembermentLimbExtraData : public NiExtraData {
public:
    enum GEOMETRY_TYPE {
        GEOMETRY_TYPE_LIMB,
        GEOMETRY_TYPE_BODY_STUMP,
        GEOMETRY_TYPE_LIMB_STUMP,
        GEOMETRY_TYPE_BODY_MEAT_CUFF,
        GEOMETRY_TYPE_LIMB_MEAT_CUFF,
        GEOMETRY_TYPE_COUNT,
    };
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> * apStrings);
#endif
    BSDismembermentLimbExtraData(const int aiValue, BSDismembermentLimbExtraData::GEOMETRY_TYPE aeGeometryType);
    virtual ~BSDismembermentLimbExtraData();
    static const BSFixedString &Tag() { return sTag; }
    static BSDismembermentLimbExtraData *Find(const NiAVObject *apObject) {
        return apObject ? static_cast<BSDismembermentLimbExtraData *>(apObject->GetExtraData(sTag)) : 0;
    }
    void SetGeometryType(BSDismembermentLimbExtraData::GEOMETRY_TYPE);
    int GetValue() const { return iValue; }
    BSDismembermentLimbExtraData::GEOMETRY_TYPE QGeometryType() const { return eGeometryType; }
    static const NiRTTI ms_RTTI;
private:
    static const BSFixedString sTag;
    int iValue;  // 0x18
    BSDismembermentLimbExtraData::GEOMETRY_TYPE eGeometryType;  // 0x1c
};

class BSDismembermentExtraData : public NiExtraData {
public:
    typedef BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> BodyPartSeveredLimbObjects;
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> * apStrings);
#endif
    BSDismembermentExtraData();
    virtual ~BSDismembermentExtraData() {}
    static const BSFixedString &Tag() { return sTag; }
    static BSDismembermentExtraData *Find(const NiAVObject *apObject) {
        return apObject ? static_cast<BSDismembermentExtraData *>(apObject->GetExtraData(sTag)) : 0;
    }
    void AddObjectForBodyPart(BGSBodyPartDefs::LIMB_ENUM aeBodyPart, NiAVObject * apObject);
    bool AnySeveredLimbObjectsForBodyPart(BGSBodyPartDefs::LIMB_ENUM aeBodyPart);
    void ClearAndDetachAllObjectsForBodyPart(BGSBodyPartDefs::LIMB_ENUM aeBodyPart);
    static const NiRTTI ms_RTTI;
private:
    static const BSFixedString sTag;
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> LimbObjectsA[16];  // 0x18
};

struct DISMEMBERMENT_CREATION_DATA {
    DISMEMBERMENT_CREATION_DATA(const DISMEMBERMENT_CREATION_DATA & aRhs);
    DISMEMBERMENT_CREATION_DATA();
    ~DISMEMBERMENT_CREATION_DATA();
    const DISMEMBERMENT_CREATION_DATA & operator=(const DISMEMBERMENT_CREATION_DATA & aRhs);
    NiTransform ReferencePose;  // 0x0
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;  // 0x40
    NiPointer<NiNode> spModelRoot;  // 0x48
    NiPointer<NiNode> spDismemberBone;  // 0x50
    NiPointer<BSShaderTextureSet> spDismemberTexSet;  // 0x58
    NiPointer<BSShaderTextureSet> spMeatCollarTexSet;  // 0x60
    BGSObjectInstance DismemberObject;  // 0x68
    const ActorValueInfo * pDismemberLocation;  // 0x78
    float fCutOffset;  // 0x80
    float fCutRadius;  // 0x84
    float fTessellationFactor;  // 0x88
    BGSBodyPartDefs::LIMB_ENUM eLimb;  // 0x8c
    BGSBodyPartDefs::CAUSE_OF_DEATH eDismemberCause;  // 0x90
    unsigned int uiSeg;  // 0x94
    bool bAlreadyDismembered;  // 0x98
    bool bBodyBloodSpray;  // 0x99
    bool bSpawnEffects;  // 0x9a
    bool bExplode;  // 0x9b
    bool bBloodyMess;  // 0x9c
    bool bModelSwapDismemberment;  // 0x9d
    bool bNoBodyStump;  // 0x9e
    bool bFindFirstValidChildBone;  // 0x9f
};

class BGSDismembermentManager : public BSTSingletonSDM<BGSDismembermentManager, BSTSingletonSDMOpStaticBuffer> {
public:
    class DismemberState {
        DismemberState(const BGSDismembermentManager::DismemberState & aData);
    public:
        DismemberState(const DISMEMBERMENT_CREATION_DATA & aData);
        ~DismemberState();
    private:
        BGSDismembermentManager::DismemberState & operator=(const BGSDismembermentManager::DismemberState &);
    public:
        DISMEMBERMENT_CREATION_DATA CreationData;  // 0x0
        BSTArray<BSDismember::DismemberCSData *, BSTArrayHeapAllocator> PostProcessShapeDataArray;  // 0xa0
        BSTArray<NiPointer<BSSubIndexTriShape>, BSTArrayHeapAllocator> PostProcessDecalArray;  // 0xb8
        NiPointer<NiNode> spPrevLimb;  // 0xd0
        NiNode * pLimbRoot;  // 0xd8
    };
    class DismemberStateRing {
    public:
        struct Buffer {
            char Data[224];  // 0x0
        };
        DismemberStateRing();
        ~DismemberStateRing();
        bool TryPush(const DISMEMBERMENT_CREATION_DATA & aData);
        static unsigned __int64 RingPos(unsigned __int64 aAbsolutePos);
        BGSDismembermentManager::DismemberState * GetStateAt(unsigned __int64 aAbsolutePosition);
        const BGSDismembermentManager::DismemberState * GetStateAt(unsigned __int64 aAbsolutePosition) const;
        unsigned __int64 QProcessCursor() const;
        unsigned __int64 QPostProcessCursor() const;
        unsigned __int64 QCommitted() const;
        void AdvanceProcessCursor();
        bool TryAdvancePostProcessCusror();
        void DeallocateState(BGSDismembermentManager::DismemberState * apState);
        void LockForIteration();
        void UnlockIteration();
    private:
        static const unsigned int BufferCount;
        static const unsigned int RingSizeC;
        static const unsigned __int64 WriteMarkC;
        BSTLocklessQueue::PtrMultiProdCons<BGSDismembermentManager::DismemberState, 256, 0> Free;  // 0x0
        BGSDismembermentManager::DismemberStateRing::Buffer BufferA[128];  // 0xa00
        BGSDismembermentManager::DismemberState * PendingA[256];  // 0x7a00
        __declspec(align(64)) BSTAtomicValue<unsigned __int64> Claimed;
        __declspec(align(64)) volatile unsigned __int64 Committed;
        __declspec(align(64)) unsigned __int64 ProcessCursor;
        __declspec(align(64)) volatile unsigned __int64 PostProcessCursor;
        __declspec(align(64)) BSTAtomicValue<unsigned __int64> ConsumptionBarrier;
    };
    BGSDismembermentManager();
    ~BGSDismembermentManager();
    void AddDismemberment(const DISMEMBERMENT_CREATION_DATA & arInput);
    void QueueDismemberment(const DISMEMBERMENT_CREATION_DATA & arInput);
    void GatherQueuedBodyPartsForDismemberment(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, BSTObjectArena<BGSBodyPartDefs::LIMB_ENUM, BSTObjectArenaScrapAlignAlloc<16>, 32> & arQueuedBodyParts);
    void ProcessQueuedDismemberments();
    void ProcessQueuedPostDismemberments();
    bool IsDismembermentQueueEmpty() const;
    void ProcessDismemberedLimb(const DISMEMBERMENT_CREATION_DATA & arInput, NiPointer<NiNode> & aspLimb, NiPointer<NiNode> & aspPrevLimb);
    void SpawnGoreEffects(const DISMEMBERMENT_CREATION_DATA & arInput, NiPointer<NiNode> & aspLimb, NiPointer<NiNode> & aspPrevLimb);
    void RemoveStumpAndMeatCuff(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, NiAVObject * apObject, BGSBodyPartDefs::LIMB_ENUM aeLimb);
    void AddDismembermentVelocityToLimb(const Actor & arActor, NiAVObject & arLimb3d);
    void AddFinalizeDismembermentObject(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahActor, NiAVObject * apObject, bool abRetarget3D, bool abDetach);
    void AddFinalizeDismembermentPhysicsLoad(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahActor, BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32> & arCachedPhysicsLoadData);
private:
    bool CollectShapes(const DISMEMBERMENT_CREATION_DATA & arInput, BSTArray<NiPointer<BSSubIndexTriShape>, BSTArrayHeapAllocator> & arDecalArray, BSTArray<NiPointer<BSSubIndexTriShape>, BSTArrayHeapAllocator> & arShapeArray, NiNode ** aRootNode);
    bool FindValidOffset(const NiNode * apBone, const DISMEMBERMENT_CREATION_DATA & arInput, const BSTArray<NiPointer<BSSubIndexTriShape>, BSTArrayHeapAllocator> & arShapeArray, float & aOffset);
    bool FindDismemberBone(const DISMEMBERMENT_CREATION_DATA & arInput, const BSTArray<NiPointer<BSSubIndexTriShape>, BSTArrayHeapAllocator> & arShapeArray, NiTransform & boneTransform);
    void FillConstantBuffer(const BSDismember::DismemberCSData & arDismemberData, BSDismember::ComputeSegmentData * const apComputeSegmentData, const unsigned int & numSegments, const unsigned int & aConstantBufferSizeMax, unsigned char * apConstantBuffer);
    void HandleLimbReplacement(const DISMEMBERMENT_CREATION_DATA & arInput, NiPointer<NiNode> & arLimbreplacement, NiPointer<NiNode> & aspPrevLimbReplacement);
    void ApplyDismemberment(BGSDismembermentManager::DismemberState & arInput);
    void ApplyPostDismemberment(BGSDismembermentManager::DismemberState & arInput);
    void FinalizeDismemberment(const DISMEMBERMENT_CREATION_DATA & arInput, NiPointer<NiNode> & aspLimb, NiPointer<NiNode> & aspPrevLimb);
    void MergePreviousSeveredLimbs(const DISMEMBERMENT_CREATION_DATA & arInput, NiPointer<NiNode> & aspLimb, NiPointer<NiNode> & aspPrevLimb, Actor * apActor);
    NiPointer<NiNode> DoModelSwapDismemberment(const DISMEMBERMENT_CREATION_DATA & arInput);
    bool DoCut(BGSDismembermentManager::DismemberState & arInput, NiPointer<NiNode> & aspPrevLimb);
    void PostprocessCut(NiPointer<NiNode> & aOutput, BGSDismembermentManager::DismemberState & arInput);
    void PackSegmentDataForCompute(const unsigned int aStartIndex, const unsigned int aNumPrimitives, const bool aForceBody, const bool aForceLimb, const bool aForceNoCut, BSDismember::ComputeSegmentData & aComputeSegmentData);
    bool GetHasPendingPostDismemberment(const DISMEMBERMENT_CREATION_DATA & arInput);
public:
    static SettingT<INISettingCollection> iNumSteps;
    static SettingT<INISettingCollection> bDisplayCutPlanes;
private:
    static const NiPoint3A NegOneC;
    static const unsigned int NumSubSegmentMaxC;
    BGSDismembermentManager::DismemberStateRing StateRing;  // 0x80
    BSNonReentrantSpinLock FinalizeDismembermentMapLock;  // 0x8400
    BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, FinalizeDismembermentData *, BSTDefaultScatterTable> FinalizeDismembermentMap;  // 0x8408
    NiPoint3A RefPoseBinormal;  // 0x8440
    NiPoint3A RefPoseTangent;  // 0x8450
    float fFinalCutOffset;  // 0x8460
};
