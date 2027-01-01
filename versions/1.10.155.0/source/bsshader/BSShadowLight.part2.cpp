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
