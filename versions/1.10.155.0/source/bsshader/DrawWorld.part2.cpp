#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "Setting.h"

// @f4 0x1428500f0
// DrawWorld::Restore1stPersonToWorld   drawworld.cpp:1463
namespace f4m_142850100 {
class NiPoint3 {
public:
    NiPoint3& operator=(const NiPoint3& kOther)
    {
        x = kOther.x;
        y = kOther.y;
        z = kOther.z;
        return *this;
    }

    float x, y, z;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&m_lRefCount);
        if (newRefCount == 0)
            DeleteThis();
    }

    volatile long m_lRefCount;  // 08
};

template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class NiAVObject : public NiRefObject {
public:
    char pad10[0x60 - 0x10];
    NiPoint3 m_kLocalTranslate;  // 60
    char pad6c[0xa0 - 0x6c];
    NiPoint3 m_kWorldTranslate;  // A0
    char padac[0x108 - 0xac];
    unsigned __int64 m_uFlags;   // 108
};

class BSTArrayIteratorBase {
public:
    ~BSTArrayIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTArrayIteratorBase {
public:
    BSTArrayIterator(T* p) : m_p(p) {}
    T& operator*() const { return *m_p; }
    BSTArrayIterator& operator++() { ++m_p; return *this; }
    bool operator!=(const BSTArrayIterator& kOther) const { return m_p != kOther.m_p; }

    T* m_p;
};

// A BSTArray of scene objects kept by DrawWorld.
struct ObjectArray {
    typedef BSTArrayIterator<NiPointer<NiAVObject> > iterator;

    iterator begin()
    {
        NiPointer<NiAVObject>* first = static_cast<NiPointer<NiAVObject>*>(alloc.data);
        if (!base.size)
            first = 0;
        return iterator(first);
    }

    iterator end()
    {
        NiPointer<NiAVObject>* last = 0;
        if (base.size)
            last = static_cast<NiPointer<NiAVObject>*>(alloc.data) + base.size;
        return iterator(last);
    }

    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

enum BSVisitControl {
    BSVC_CONTINUE = 0
};

class BSGeometry;

// BSVisit::TraverseScenegraphGeometries<lambda>
template <class F>
struct BSVisit_FUN_142858440 {
    static BSVisitControl Call(NiAVObject* apAVObject, const F& visitor);
};

template <class F>
inline BSVisitControl TraverseScenegraphGeometries(NiAVObject* apAVObject, const F& visitor)
{
    return BSVisit_FUN_142858440<F>::Call(apAVObject, visitor);
}

class BSThreadStagesManager {
public:
    static void SetThreadStage(unsigned int uiStage);
};

class BSShaderManager {
public:
    static void SetRenderMode(unsigned int uiMode);
};

struct EyeHolder {
    char pad00[0x28];
    NiAVObject* pEyeObject;  // 28
};

struct AccumulatorState {
    char pad000[0x30c];
    NiPoint3 kEyePosition;  // 30C
};

extern ObjectArray DrawWorld_Additional1stPersonGeom;          // first-person objects moved into the world
extern NiPoint3 DrawWorld_k1stPersonCameraLocation;             // saved camera position
extern NiAVObject* DrawWorld_sp1stPersonCamera;          // the camera
extern unsigned int DrawWorld_ui1stPersonThreadStage;         // saved thread stage
extern EyeHolder* DrawWorld_pCamera;
extern AccumulatorState* DrawWorld_pShadowSceneNode;

namespace DrawWorld {
    void Restore1stPersonToWorld();
}

// src: PC_PDB_2019 0x142850100
void DrawWorld::Restore1stPersonToWorld()
{
    for (NiPointer<NiAVObject>& spObject : DrawWorld_Additional1stPersonGeom) {
        spObject->m_uFlags &= ~0x800ull;
        TraverseScenegraphGeometries(spObject, [](BSGeometry*) -> BSVisitControl { return BSVC_CONTINUE; });
    }

    if (DrawWorld_Additional1stPersonGeom.alloc.data) {
        NiPointer<NiAVObject>* pItem = static_cast<NiPointer<NiAVObject>*>(DrawWorld_Additional1stPersonGeom.alloc.data);
        uint32_t uiCount = DrawWorld_Additional1stPersonGeom.base.size;
        if (uiCount) {
            for (size_t i = uiCount; i; --i) {
                pItem->~NiPointer<NiAVObject>();
                ++pItem;
            }
        }
        DrawWorld_Additional1stPersonGeom.alloc.Deallocate();
        DrawWorld_Additional1stPersonGeom.base.size = 0;
    }

    DrawWorld_sp1stPersonCamera->m_kWorldTranslate = DrawWorld_k1stPersonCameraLocation;
    BSThreadStagesManager::SetThreadStage(DrawWorld_ui1stPersonThreadStage);
    DrawWorld_pShadowSceneNode->kEyePosition = DrawWorld_pCamera->pEyeObject->m_kLocalTranslate;
    BSShaderManager::SetRenderMode(0);
}
}   // namespace f4m_142850100

// @f4 0x142857100
// DrawWorld::Imagespace   drawworld.cpp:4359
namespace f4m_142857110 {
enum MEM_CONTEXT { kImageSpaceMemoryContext = 0x1f };
extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }
    ~AutoMemContext() { etMemContextS = previousContext; }

private:
    MEM_CONTEXT previousContext;
};

namespace BSGraphics {
enum SetRenderTargetMode { kRestoreTarget = 3 };

class RenderTargetManager
{
public:
    void SetCurrentDepthStencilTarget(int target, SetRenderTargetMode mode, int slice, bool readOnly);
    void SetUseDynamicResolutionViewportAsDefaultViewport(bool enabled);
};
}

template <class T>
class NiRect
{
public:
    T left, right, top, bottom;
};

class NiCamera
{
public:
    const NiRect<float>& GetViewPort() const { return m_kPort; }
    void SetViewPort(const NiRect<float>& port) { m_kPort = port; }

private:
    unsigned char stateBeforeViewPort[0x184];
    NiRect<float> m_kPort;
};

class NiAccumulator {};
class NiBackToFrontAccumulator : public NiAccumulator {};
class NiAlphaAccumulator : public NiBackToFrontAccumulator {};
class BSShaderAccumulator : public NiAlphaAccumulator {};
class NiAVObject;

class BSCullingProcess
{
public:
    enum CullMode { kNormal, kAllPass };

    void SetCamera(const NiCamera* camera) { m_pkCamera = camera; }
    void SetCullMode(CullMode mode) { m_cullMode = mode; }
    void SetAccumulator(NiAccumulator* accumulator);

private:
    unsigned char stateBeforeCamera[0x18];
    const NiCamera* m_pkCamera;
    unsigned char stateBeforeCullMode[0x138];
    CullMode m_cullMode;
};

class ImageSpaceManager
{
public:
    void RenderEffectRange(int first, int last, int sourceTarget, int destinationTarget);
    static void Gamma(int sourceTarget, int destinationTarget, bool useDynamicResolution);
};

class BSBloodSplatterShader
{
public:
    static void ComputeScreenSpaceLightLoc(NiCamera* camera);
};

class BSShaderUtil
{
public:
    static void AccumulateScene(NiCamera*, NiAVObject*, BSCullingProcess&, bool);
    static void RenderScene(NiCamera*, BSShaderAccumulator*, bool);
};

extern "C" {
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
extern bool ImageSpaceManager_bEOFEnabled;
extern NiCamera* DrawWorld_pCamera;
extern const NiCamera* BSShaderManager_spCamera;
extern ImageSpaceManager* ImageSpaceManager_pInstance;
extern void (*DrawWorld_CompanionLocalMapRenderFn)();
extern void (*DrawWorld_Interface3DRenderFn)(int);
extern int DrawWorld_iDestination;
extern void (*DrawWorld_Interface3DPostAARenderFn)(int);
extern bool DrawWorld_bScreenSplatter;
extern BSCullingProcess* DrawWorld_pCullingProcess;
extern NiCamera* DrawWorld_pScreenSplatterCamera;
extern NiAVObject* DrawWorld_pScreenSplatterRoot;
extern BSShaderAccumulator* DrawWorld_spScreenSplatterAccum;
}

namespace DrawWorld {
// src: PC_PDB_2019 0x142857110
void Imagespace()
{
    AutoMemContext memoryContext(kImageSpaceMemoryContext);
    BSGraphics_gRenderTargetManager.SetCurrentDepthStencilTarget(0, BSGraphics::kRestoreTarget, 0, false);
    BSShaderManager_spCamera = DrawWorld_pCamera;
    const NiRect<float> viewport = DrawWorld_pCamera->GetViewPort();

    if (ImageSpaceManager_bEOFEnabled) {
        ImageSpaceManager_pInstance->RenderEffectRange(0, 13, 1, 1);
        DrawWorld_CompanionLocalMapRenderFn();
        DrawWorld_Interface3DRenderFn(1);
        ImageSpaceManager_pInstance->RenderEffectRange(15, 21, 1, DrawWorld_iDestination);
        BSGraphics_gRenderTargetManager.SetUseDynamicResolutionViewportAsDefaultViewport(false);
        DrawWorld_Interface3DPostAARenderFn(DrawWorld_iDestination);
    } else {
        DrawWorld_Interface3DRenderFn(1);
        ImageSpaceManager::Gamma(1, DrawWorld_iDestination, false);
    }
    DrawWorld_pCamera->SetViewPort(viewport);

    if (DrawWorld_bScreenSplatter) {
        BSCullingProcess* culling = DrawWorld_pCullingProcess;
        culling->SetCullMode(BSCullingProcess::kAllPass);
        BSBloodSplatterShader::ComputeScreenSpaceLightLoc(DrawWorld_pCamera);
        culling->SetCamera(DrawWorld_pScreenSplatterCamera);
        culling->SetAccumulator(DrawWorld_spScreenSplatterAccum);
        BSShaderUtil::AccumulateScene(DrawWorld_pScreenSplatterCamera, DrawWorld_pScreenSplatterRoot, *culling, false);
        BSShaderUtil::RenderScene(DrawWorld_pScreenSplatterCamera, DrawWorld_spScreenSplatterAccum, false);
        culling->SetAccumulator(nullptr);
        culling->SetCullMode(BSCullingProcess::kNormal);
    }
}
}
}   // namespace f4m_142857110

// @f4 0x142858f10
// BSCullingGroup::`scalar deleting destructor'
namespace f4m_142858f20 {
// src: PC_PDB_2019 0x142858f20
// BSShader/DrawWorld.cpp: BSCullingGroup::`scalar deleting destructor'

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

// The global memory manager and its initialization state.
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

class BSCuller;
class BSCompoundFrustum;
class NiCamera;

namespace CullingJob
{
struct SubGroup;
}

namespace DirectX
{
struct __declspec(align(16)) XMFLOAT4A
{
    float x, y, z, w;
};
}

template <class T, class Alloc, unsigned int N>
class BSTObjectArena
{
public:
    ~BSTObjectArena();

    void* pHead;
    void* pTail;
    void* pFree;
    unsigned int uiSize;
    unsigned int uiCapacity;
    void* pPages;
    void* pAllocator;
    unsigned int uiPageCount;
};

class BSCullingGroup
{
public:
    struct CullerArenaAlloc;

    ~BSCullingGroup() { Cleanup(true, true); }

    void Cleanup(bool bClearArenas, bool bReleaseCullers);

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
    bool bUseExistingVis;
    bool bCallFadeNodeOnVisible;
    bool bIgnorePrecull;
};

void* BSCullingGroup_scalar_deleting_destructor(BSCullingGroup* pGroup, unsigned int uiFlags)
{
    pGroup->~BSCullingGroup();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(pGroup, true);
    return pGroup;
}
}   // namespace f4m_142858f20
