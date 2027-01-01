#pragma once
#include <directxmath.h>
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "gamebryo/corelibs/nimain/nicullingprocess.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSCompoundFrustum;
class BSCuller;
class BSFadeNode;
class BSGeometry;
class BSMultiBound;
class BSMultiBoundShape;
class BSOcclusionPlane;
class BSPortalGraphEntry;
class BSShaderAccumulator;
class NiAVObject;
class NiAccumulator;
class NiBound;
class NiCamera;
class NiFrustumPlanes;
class NiNode;
class NiRTTI;
class NiVisibleArray;
template <class T, class U> struct BSTDefaultScatterTable;
namespace CullingJob { struct SubGroup; struct SubGroupAlloc; }

class BSCuller {
public:
    struct GeometryFlags {
        GeometryFlags();
        bool bCullResults;  // 0x0
        bool bAlwaysRender;  // 0x1
        bool bBeginGroupingAlphas;  // 0x2
        bool bEndGroupingAlphas;  // 0x3
        bool bNoSortGroupedAlphas;  // 0x4
    };
    BSCuller();
    ~BSCuller();
    void SetClipPlanes(const DirectX::XMFLOAT4A * apPlanes);
    void SetClipPlanes(const NiFrustumPlanes & apPlanes);
    const DirectX::XMFLOAT4A * QPlanes() const;
    void SetCompoundFrustum(BSCompoundFrustum * apCompoundFrustum);
    int Add(NiAVObject * apObj, const NiBound & aBound, int aiCombinedStart);
    void StartGroupingAlphas(bool abNoSort);
    void StopGroupingAlphas();
    void IgnorePrecull(bool abIgnorePrecull);
    void Process(bool abUsePreviousResults);
    bool QVis(unsigned int auiObj) const;
    bool QBeginGroupingAlphas(unsigned int auiObj) const;
    bool QEndGroupingAlphas(unsigned int auiObj) const;
    bool QNoSortGroupedAlphas(unsigned int) const;
    NiAVObject * QObj(unsigned int auiObj) const;
    unsigned int QSize() const;
    bool QIgnorePrecull() const;
    bool TestSingle(NiAVObject & aObject);
private:
    void ProcessVectorFrustum(bool abUsePreviousResults);
    void ProcessCompoundFrustum(bool abUsePreviousResults);
    bool TestBaseVisibility(const DirectX::XMFLOAT4A & aBound);
public:
    static const unsigned int CULLERSIZE;
protected:
    DirectX::XMFLOAT4A kPlanes[6];  // 0x0
    DirectX::XMFLOAT4A fpSphereBounds[512];  // 0x60
    NiAVObject * pObject[512];  // 0x2060
    BSCuller::GeometryFlags pFlags[512];  // 0x3060
    BSCompoundFrustum * pCompoundFrustum;  // 0x3a60
    unsigned int uiSize;  // 0x3a68
    bool bBeginGroupingAlphas;  // 0x3a6c
    bool bEndGroupingAlphas;  // 0x3a6d
    bool bNoSortGroupedAlphas;  // 0x3a6e
    bool bIgnorePrecull;  // 0x3a6f
};

namespace CullingJob {

struct SubGroupAlloc {
    static void * Allocate(unsigned int auiSize);
    static void Deallocate(void * apBlock);
};

struct SubGroup {
    typedef BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1> CullerArena;
    typedef BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Iterator CullerIter;
    SubGroup();
    ~SubGroup();
    BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1> kP1GeomCuller;  // 0x0
    BSCuller * pCurP1;  // 0x38
};

}  // namespace CullingJob

class BSCullingGroup {
public:
    struct CullerArenaAlloc {
        static void * Allocate(unsigned int aSize);
        static void Deallocate(void * apBlock);
    };
    typedef BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1> CullerArena;
    typedef BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::Iterator CullerIter;
    typedef BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16> SubGroupArena;
    typedef BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::Iterator SubGroupIter;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 apPtr);
    static void operator delete(void *, void *);
    static void operator delete(void * ptr);
    BSCullingGroup();
    ~BSCullingGroup();
    void SetCamera(const NiCamera * apCamera);
    void SetClipPlanes(const NiFrustumPlanes & apPlanes);
    void SetCompoundFrustum(BSCompoundFrustum * apCompoundFrustum);
    void SetUseExistingVisibility(bool abReuse);
    void StartAdding(const NiCamera * apCamera);
    void Add(NiAVObject * apObj, const NiBound & aBound, const unsigned int aFlags);
    void Add(NiAVObject * apObj, const NiBound & aBound);
    void Add(NiAVObject * apObj);
    void Process(bool abFirstStageOnly);
    void AccumulatePasses(BSShaderAccumulator * apAccumulator) const;
    void Cleanup(bool abCleanP1, bool abCleanP2);
    void Reset();
    void SetCallFadeNodeOnVisible(bool abFNOV);
    bool QCallFadeNodeOnVisible() const;
    const NiCamera * QCamera() const;
    void SetIgnorePrecull(bool abIgnorePrecull);
    bool QIgnorePrecull() const;
    static void InitSDM();
    static void KillSDM();
protected:
    void ProcessNodeCuller(BSCuller & arNodeCuller, CullingJob::SubGroup * apSubGroup);
private:
    void AddP1Node(NiNode * apNode, CullingJob::SubGroup * apSubGroup);
    void AddP1FadeNode(BSFadeNode * apFadeNode, CullingJob::SubGroup * apSubGroup);
    void AddP1(BSGeometry * apGeom, const NiBound & aBound, bool abStartAlpha, bool abNoSortAlpha, bool abStopAlpha, CullingJob::SubGroup * apSubGroup);
protected:
    static const unsigned int CULLERSIZE;
    DirectX::XMFLOAT4A pCullingPlanes[6];  // 0x0
    BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16> kP1SubGroupA;  // 0x60
    BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1> kNodeCuller;  // 0x98
    BSCuller * pCurN;  // 0xd0
    BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1> kP1GeomCuller;  // 0xd8
    BSCuller * pCurP1;  // 0x110
    BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1> kP2GeomCuller;  // 0x118
    BSCuller * pCurP2;  // 0x150
    BSCompoundFrustum * pCompoundFrustum;  // 0x158
    const NiCamera * pCamera;  // 0x160
    bool bUseExistingVis;  // 0x168
    bool bCallFadeNodeOnVisible;  // 0x169
    bool bIgnorePrecull;  // 0x16a
};

class BSCullingProcess : public NiCullingProcess {
public:
    enum BSCPCullingType {
        BSCP_CULL_NORMAL,
        BSCP_CULL_ALLPASS,
        BSCP_CULL_ALLFAIL,
        BSCP_CULL_IGNOREMULTIBOUNDS,
        BSCP_CULL_FORCEMULTIBOUNDSNOUPDATE,
    };
    virtual void AppendNonAccum(NiAVObject &);
    virtual bool TestBaseVisibility(const NiBound & aBound) const;
    virtual bool TestBaseVisibility(BSOcclusionPlane & aBound);
    virtual bool TestBaseVisibility(BSMultiBound & aBound);
    virtual const NiRTTI * GetRTTI() const;
    BSCullingProcess(NiVisibleArray * apVisibleSet);
    virtual ~BSCullingProcess();
    void SetAccumulator(NiAccumulator * apAccumulator);
    const NiPointer<NiAccumulator> & GetAccumulator() const;
    void SetCullMode(BSCullingProcess::BSCPCullingType abTF);
    BSCullingProcess::BSCPCullingType QCullMode() const;
    virtual void Process(const NiCamera * apCamera, NiAVObject * apScene, NiVisibleArray * apVisibleSet);
    virtual void Process(NiAVObject * apObject);
    void ProcessNonRecurse(const NiCamera * apCamera, NiAVObject * apScene);
    void ProcessNonRecurse(NiAVObject * apObject);
    virtual void AppendVirtual(BSGeometry & kVisible);
    void PushCullMode(BSCullingProcess::BSCPCullingType aeType);
    void PopCullMode();
    BSCompoundFrustum * QCompoundFrustum() const;
    void SetCompoundFrustum(BSCompoundFrustum * apCompoundFrustum);
    BSPortalGraphEntry * QPortalGraphEntry() const;
    void SetPortalGraphEntry(BSPortalGraphEntry * apPortalGraphEntry);
    bool AddShared(NiAVObject * apObject);
    void ClearSharedMap();
    bool TestBaseVisibility(BSMultiBoundShape & aBound);
    void SetRecurseToGeometry(bool abRecurse);
    bool QRecurseToGeometry() const;
    static const NiRTTI ms_RTTI;
protected:
    static const unsigned int CULLTYPE_STACK_SIZE;
    BSTHashMap<NiAVObject *, bool, BSTDefaultScatterTable> kRoomSharedMap;  // 0x120
    BSPortalGraphEntry * pPortalGraphEntry;  // 0x150
    BSCullingProcess::BSCPCullingType kCullMode;  // 0x158
    BSCullingProcess::BSCPCullingType eTypeStackA[10];  // 0x15c
    unsigned int iCTStackIndex;  // 0x184
    BSCompoundFrustum * pCompoundFrustum;  // 0x188
    NiPointer<NiAccumulator> spAccumulator;  // 0x190
    bool bRecurseToGeometry;  // 0x198
};
