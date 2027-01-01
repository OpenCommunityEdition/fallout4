#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x1428c9570
// BSShadowLight::AccumulateShadowMap   bsshadowlight.cpp:111
namespace f4m_1428c9580 {
template<class T, class Allocator, unsigned N>
class BSTObjectArena : private Allocator {
    struct Page;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned Size;
public:
    ~BSTObjectArena();
    BSTObjectArena() : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0),
        pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}
};

namespace DirectX {
struct __declspec(align(16)) XMFLOAT4A { float x, y, z, w; };
}
namespace CullingJob { struct SubGroup; }
class BSCuller;
class NiCamera;
class BSCompoundFrustum;

class BSCullingGroup {
    struct CullerArenaAlloc {};
    DirectX::XMFLOAT4A pCullingPlanes[6];
    BSTObjectArena<CullingJob::SubGroup, CullerArenaAlloc, 16> kP1SubGroupA;
    BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kNodeCuller;
    BSCuller* pCurN;
    BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kP1GeomCuller;
    BSCuller* pCurP1;
    BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kP2GeomCuller;
    BSCuller* pCurP2;
    BSCompoundFrustum* pCompoundFrustum;
    const NiCamera* pCamera;
    bool bUseExistingVis, bCallFadeNodeOnVisible, bIgnorePrecull;
public:
    BSCullingGroup() : pCurN(0), pCurP1(0), pCurP2(0), pCompoundFrustum(0),
        pCamera(0), bUseExistingVis(false), bCallFadeNodeOnVisible(false), bIgnorePrecull(true) {}
    ~BSCullingGroup() { Cleanup(true, true); }
    void StartAdding(const NiCamera*);
    void SetCamera(const NiCamera*);
    void SetClipPlanes(const class NiFrustumPlanes&);
    void SetCompoundFrustum(BSCompoundFrustum*);
    void Add(class NiAVObject*,const class NiBound&,unsigned);
    void Process(bool);
    void AccumulatePasses(class BSShaderAccumulator*) const;
    void Cleanup(bool,bool);
    void SetUseExistingVis(bool use) { bUseExistingVis = use; }
};

class NiBound { float center[3], radius; };
class NiAVObject {
public:
    char objectAndTransforms[0xb0];
    NiBound m_kWorldBound;
};
class NiAccumulator {
public:
    char refObject[16];
    const NiCamera* m_pkCamera;
};
class BSShaderAccumulator : public NiAccumulator {
public:
    void ClearDebugStats();
};
class NiFrustumPlanes { float planes[28]; };
class BSCullingProcess {
public:
    char cameraAndFrustum[0xac];
    NiFrustumPlanes kCustomCullPlanes;
    bool m_bCameraRelatedUpdates, bUpdateAccumulateFlag, bIgnorePreprocess, bCustomCullPlanes;
    char cullModesAndRoomMap[104];
    BSCompoundFrustum* pCompoundFrustum;
    void SetAccumulator(NiAccumulator*);
};
class BSShadowLight {
public:
    struct ShadowMapData {
        float kProjection[16];
        NiCamera* spCamera;
        BSShaderAccumulator* spAccumulator;
        int iShadowMap, iShadowMapIndex;
        NiFrustumPlanes kClipPlanes;
        float fUnitsPerTexel;
        int iUnitsPerTexel;
        unsigned kShadowMapRect[4];
        BSCullingProcess* pCullingProcess;
    };
    char lightAndShadowData[440];
    struct : BSTArrayHeapAllocator, BSTArrayBase {
        NiAVObject* operator[](unsigned i) const { return static_cast<NiAVObject**>(data)[i]; }
        bool ContainsBefore(NiAVObject* obj, unsigned end) const {
            for (unsigned j = 0; j < end; ++j)
                if ((*this)[j] == obj) return true;
            return false;
        }
    } kSceneAccumA;
    void AccumulateShadowMap(ShadowMapData&, BSCullingGroup*);
};
// src: PC_PDB_2019 0x1428c9580
void BSShadowLight::AccumulateShadowMap(ShadowMapData& aData, BSCullingGroup* apFullCuller) {
    aData.spAccumulator->ClearDebugStats();
    bool hasScene = kSceneAccumA.size != 0;
    aData.spAccumulator->m_pkCamera = aData.spCamera;
    aData.pCullingProcess->SetAccumulator(aData.spAccumulator);
    if (hasScene) {
        BSCullingGroup kculler;
        kculler.StartAdding(aData.spCamera);
        if (aData.pCullingProcess->bCustomCullPlanes)
            kculler.SetClipPlanes(aData.pCullingProcess->kCustomCullPlanes);
        kculler.SetCompoundFrustum(aData.pCullingProcess->pCompoundFrustum);
        for (unsigned i = 0; i < kSceneAccumA.size; ++i) {
            NiAVObject* obj = kSceneAccumA[i];
            if (!kSceneAccumA.ContainsBefore(obj, i) && obj)
                kculler.Add(obj, obj->m_kWorldBound, 0);
        }
        kculler.Process(false);
        kculler.AccumulatePasses(aData.spAccumulator);
        kculler.Cleanup(true, true);
    } else if (apFullCuller) {
        apFullCuller->SetCamera(aData.spCamera);
        apFullCuller->SetCompoundFrustum(aData.pCullingProcess->pCompoundFrustum);
        if (aData.pCullingProcess->bCustomCullPlanes)
            apFullCuller->SetClipPlanes(aData.pCullingProcess->kCustomCullPlanes);
        apFullCuller->SetUseExistingVis(false);
        apFullCuller->Process(false);
        apFullCuller->AccumulatePasses(aData.spAccumulator);
    }
}
}   // namespace f4m_1428c9580

// @f4 0x1428c9e80
// BSTArray<BSShadowLight::ShadowMapData,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_1428c9e90 {
class NiPlane {
public:
    NiPlane();
    float normal[3];
    float constant;
};

class NiFrustumPlanes {
    NiPlane m_akCullingPlanes[6];
    unsigned m_uiActivePlanes, m_uiBasePlaneStates, m_Pad[2];
public:
    NiFrustumPlanes() : m_uiActivePlanes(63), m_uiBasePlaneStates(63) {}
};

template <class T> struct NiRect {
    T left, right, top, bottom;
    NiRect() : left(0), right(0), top(0), bottom(0) {}
};

template <class T> class NiPointer {
    T* ptr;
public:
    NiPointer() : ptr(0) {}
};

class NiCamera;
class BSShaderAccumulator;
class BSCullingProcess;
extern unsigned int BSGraphics_RenderTargetManager_QShadowMapArrayDepthStencil(void *self);
namespace BSGraphics { class RenderTargetManager; }
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;

class BSShadowLight {
public:
    struct ShadowMapData {
        __declspec(align(16)) float kProjection[4][4];
        NiPointer<NiCamera> spCamera;
        NiPointer<BSShaderAccumulator> spAccumulator;
        int iShadowMap, iShadowMapIndex;
        NiFrustumPlanes kClipPlanes;
        float fUnitsPerTexel;
        int iUnitsPerTexel;
        NiRect<unsigned> kShadowMapRect;
        BSCullingProcess* pCullingProcess;
        bool bVisible, bClearRenderTarget, bResolveRenderTarget;

        ShadowMapData() : fUnitsPerTexel(0.0f),
            iUnitsPerTexel(0), kShadowMapRect(), pCullingProcess(0),
            bVisible(false), bClearRenderTarget(false), bResolveRenderTarget(false) {
            iShadowMap = BSGraphics_RenderTargetManager_QShadowMapArrayDepthStencil(&BSGraphics_gRenderTargetManager);
            iShadowMapIndex = 0;
        }
    };
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

template <>
// src: PC_PDB_2019 0x1428c9e90
void BSTArray<BSShadowLight::ShadowMapData, BSTArrayHeapAllocator>::ConstructDefaultItems(
    unsigned aiStartIndex, unsigned aiCount)
{
    BSShadowLight::ShadowMapData* next = static_cast<BSShadowLight::ShadowMapData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSShadowLight::ShadowMapData;
}
}   // namespace f4m_1428c9e90
