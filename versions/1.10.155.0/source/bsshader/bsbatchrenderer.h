#pragma once
#include "bscore/bstarray.h"
#include "bscore/bstsmallindexscattertable.h"
#include "bsshader/bsrenderpass.h"

class BSBatchRenderer;
class BSGeometry;
class BSShader;
class BSShaderMaterial;
class BSTArrayHeapAllocator;
class NiBound;
class NiCamera;
class NiPoint3;
struct PersistentPassList;
template <class T, class U> struct BSTSmallIndexScatterTableTraits;
template <class T> class BSSimpleList;

enum BATCHRENDERER_CREATION_MODE {
    BRCM_NORMAL = 99,
    BRCM_NO_GROUPS,
    BRCM_ALPHA_GROUP,
};

struct PersistentPassList {
    PersistentPassList() : pHead(0), pTail(0) {}
    void RemoveHeadUnchecked() {
        pHead = pHead->GetPassGroupNext();
        if (!pHead)
            pTail = 0;
    }
    void AddFront(BSRenderPass * apRenderPass) {
        if (!pHead)
            pTail = apRenderPass;
        apRenderPass->SetPassGroupNext(pHead);
        pHead = apRenderPass;
    }
    void AddBack(BSRenderPass * apRenderPass) {
        if (!pHead) {
            pHead = apRenderPass;
            pTail = apRenderPass;
        } else {
            pTail->SetPassGroupNext(apRenderPass);
            pTail = apRenderPass;
        }
        apRenderPass->SetPassGroupNext(0);
    }
    void Clear() {
        pHead = 0;
        pTail = 0;
    }
    void AlphaSort(const NiCamera * apCamera, bool abGetSortByClosestPoint);
    BSRenderPass * pHead;  // 0x0
    BSRenderPass * pTail;  // 0x8
};

class BSBatchRenderer {
public:
    enum eStateUpdateFlag {
        BSBR_NONE,
        BSBR_PASSCONSTANTS,
        BSBR_PASSTRANSFORM,
        BSBR_PASSSTATES = 4,
        BSBR_PASSTEXTURES = 8,
        BSBR_SHADERCONSTANTS = 16,
        BSBR_SHADERTRANSFORM = 32,
        BSBR_SHADERSTATES = 64,
        BSBR_SHADERTEXTURES = 128,
        BSBR_SHADER = 256,
        BSBR_ALL = 0xffff,
    };
    struct CommandBufferPassesData {
        CommandBufferPassesData();
        ~CommandBufferPassesData();
        void Reset();
        static const unsigned int MAX_DRAWS;
        char * pBuffer[8192];  // 0x0
        char ** pCurrentBuffer;  // 0x10000
        BSBatchRenderer::CommandBufferPassesData * pNext;  // 0x10008
        unsigned int uiFrame;  // 0x10010
        unsigned int OwnerIndex;  // 0x10014
    };
    struct CommandBufferPassesDataEntry {
        CommandBufferPassesDataEntry();
        ~CommandBufferPassesDataEntry();
        BSBatchRenderer::CommandBufferPassesData * pData;  // 0x0
        unsigned __int64 uiGroupAndPass;  // 0x8
    };
    class PassGroup {
    public:
        PassGroup() : pPassHead(0), uiPassEnum(0), usNextPassGroup(0xFFFF), usCommandBufferPasses(0xFFFF) {}
        ~PassGroup() {}
        void Clear(bool abReportNotEmpty, bool abFreePasses);
        void AddUnsorted(BSRenderPass * apRenderPass) {
            apRenderPass->SetPassGroupNext(pPassHead);
            pPassHead = apRenderPass;
        }
        BSRenderPass * GetHead() const { return pPassHead; }
        unsigned int QPassEnum() const { return uiPassEnum; }
        void SetPassEnum(unsigned int auiPassEnum) { uiPassEnum = auiPassEnum; }
        unsigned int QNextPassGroup() const { return usNextPassGroup; }
        void SetNextPassGroup(unsigned int ausNextPassGroup) { usNextPassGroup = ausNextPassGroup; }
        unsigned short QCommandBufferPasses() const { return usCommandBufferPasses; }
        void SetCommandBufferPasses(unsigned int ausPasses) { usCommandBufferPasses = ausPasses; }
    private:
        BSRenderPass * pPassHead;  // 0x0
        unsigned int uiPassEnum;  // 0x8
        unsigned short usNextPassGroup;  // 0xc
        unsigned short usCommandBufferPasses;  // 0xe
    };
    struct RenderPassMapAccess {
        static unsigned int QKeyHash(const BSTArray<BSBatchRenderer::PassGroup, BSTArrayHeapAllocator> & arGroupA, unsigned int auiIndex) {
            return arGroupA[auiIndex].QPassEnum();
        }
    };
    struct SimpleListCache {
        SimpleListCache() : pHead(0) {}
        BSSimpleList<unsigned int> * pHead;  // 0x0
    };
    enum GEOMETRY_GROUP_ENUM {
        GG_LODLAND,
        GG_LODOBJECTS,
        GG_MULTIINDEX_DECAL,
        GG_OPAQUE_DECAL,
        GG_BLENDED_DECAL,
        GG_REFRACTIVE,
        GG_1ST_PERSON_NONREFRACTIVE,
        GG_FADING,
        GG_NO_SHADOW,
        GG_LOW_ANISO,
        GG_UNDERWATER_FOG,
        GG_SSLR,
        GG_ZONLY,
        GG_POST_ZONLY,
        GG_SKYCLOUDS,
        GG_SMOOTHALPHATEST,
        GG_VATS_MASK_DEPTHONLY,
        GG_VATS_MASK,
        GG_SUN_GLARE,
        GG_BLOODSPLATTER,
        GG_Z_PREPASS,
        GG_WATER_STENCIL,
        GG_WATER_DEPTH,
        GG_COUNT,
        GG_NONE = -1,
    };
    class GeometryGroup {
    public:
        enum etFlags {
            BSSA_GEOMETRYGROUPFLAG_NOSORT,
        };
        GeometryGroup(int auiGroup) {
            PassList.pHead = 0;
            PassList.pTail = 0;
            ucFlags = 0;
            pBatchRenderer = 0;
            fDepth = 0.0f;
            uiCount = 0;
            ucGroup = static_cast<unsigned char>(auiGroup);
        }
        ~GeometryGroup();
        bool GetFlag(unsigned int auiFlag) { return (ucFlags & (1u << (auiFlag & 7))) > 0; }
        void SetFlag(unsigned int auiFlag, bool abSetFlag) {
            unsigned int uiMask = 1 << (auiFlag & 7);
            if (abSetFlag)
                ucFlags |= uiMask;
            else
                ucFlags &= ~uiMask;
        }
        float QDepth() const { return fDepth; }
        void SetDepth(float afDepth) { fDepth = afDepth; }
        unsigned int QCount() const { return uiCount; }
        void RegisterPass(BSRenderPass * apRenderPass, bool abAddToFront, bool abAutoClearPasses);
        void RemoveHead() {
            if (PassList.pHead) {
                --uiCount;
                PassList.RemoveHeadUnchecked();
            }
        }
        void ClearPasses(int aiShader);
        void ClearAndFreePasses(int aiShader);
        void Render(bool abAlphaPass);
        BSGeometry * GetGeom() { return PassList.pHead ? PassList.pHead->pGeometry : 0; }
        PersistentPassList * GetPassList() { return &PassList; }
        BSBatchRenderer * GetBatchRenderer() { return pBatchRenderer; }
        static const unsigned int NUM_FLAG_BITS;
        BSBatchRenderer * pBatchRenderer;  // 0x0
        PersistentPassList PassList;  // 0x8
        float fDepth;  // 0x18
        unsigned int uiCount;  // 0x1c
        unsigned char ucFlags;  // 0x20
        unsigned char ucGroup;  // 0x21
    };
    struct CommandBufferPassesMapAccess {
        static unsigned int QKeyHash(const BSTArray<BSBatchRenderer::CommandBufferPassesDataEntry, BSTArrayHeapAllocator> & arEntryA, unsigned int auiIndex) {
            unsigned __int64 uiKey = arEntryA[auiIndex].uiGroupAndPass;
            return static_cast<unsigned int>(uiKey >> 32) + static_cast<unsigned int>(uiKey);
        }
    };
    typedef BSTSmallIndexScatterTableTraits<BSTArray<BSBatchRenderer::PassGroup, BSTArrayHeapAllocator>, BSBatchRenderer::RenderPassMapAccess> RenderPassMapTraits;
    typedef BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BSBatchRenderer::PassGroup, BSTArrayHeapAllocator>, BSBatchRenderer::RenderPassMapAccess> > RenderPassMapType;
    typedef BSTSmallIndexScatterTableTraits<BSTArray<BSBatchRenderer::CommandBufferPassesDataEntry, BSTArrayHeapAllocator>, BSBatchRenderer::CommandBufferPassesMapAccess> CommandBufferPassesMapTraits;
    typedef BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BSBatchRenderer::CommandBufferPassesDataEntry, BSTArrayHeapAllocator>, BSBatchRenderer::CommandBufferPassesMapAccess> > CommandBufferPassesMapType;
    virtual ~BSBatchRenderer();
    BSBatchRenderer(BATCHRENDERER_CREATION_MODE aeBatchRendererCreationType);
    void ClearRenderPasses(int aiShader, bool abReportUnrendered, bool abFreePasses);
    void ClearPassGroups();
    static void Draw(BSRenderPass * apRenderPass);
    void RenderBatches(int aiShader, bool abAlphaPass, unsigned int auiGroup);
    void RenderBatchesInOrder(int aiShader, bool abAlphaPass);
    static bool RenderPassImmediately(BSRenderPass * apRenderpass, unsigned int uicurrentPass, bool abAlphaPass);
    static void RenderPassImmediatelySameTechnique(BSRenderPass * apRenderpass, bool abAlphaPass);
    static void RenderPassInstanceGroup(BSRenderPass * apRenderpass, unsigned int auiInstanceCount);
    static void InitSDM();
    static void SetRegisterCommandBuffers(bool abVal) { bRegisterCommandBuffers = abVal; }
    static bool QRegisterCommandBuffers() { return bRegisterCommandBuffers; }
    static bool BeginPass(unsigned int auiPass, BSShader * apShader);
    static void EndPass();
    void SetPassRange(unsigned int, unsigned int);
    bool QPassesWithinRange(int aiShader, unsigned int auiStartRange, unsigned int auiEndRange) const;
protected:
    static void RenderPassImmediately_Standard(BSRenderPass * apRenderPass, bool abAlphaPass);
    static void RenderPassImmediately_Skinned(BSRenderPass * apRenderPass, bool abAlphaPass);
    static void RenderPassImmediately_Custom(BSRenderPass * apRenderPass);
    bool RenderWithInstanceRenderer(unsigned int);
    void AddToPassMap(unsigned int & aruiGroupIndex, int aiShader, unsigned int auiPassEnum);
public:
    void RenderPassImpl(BSRenderPass * apPass, unsigned int auiPass, bool abAlphaPass);
    void RenderCommandBufferPassesImpl(const int aiShaderC, BSBatchRenderer::CommandBufferPassesData * apCommandBufferPassesData, const unsigned int auiGroupIndexC, const bool abAlphaPassC);
    static void RenderPersistentPassListImpl(PersistentPassList & arPassList, bool abAlphaPass);
    static void ResetShadowState();
    static void KillSDM();
    bool QHasActivePasses(unsigned int aiShader) const { return kActivePassIndexListA[aiShader][0] != 0xFFFF; }
    void ClearActivePasses(unsigned int aiShader) {
        kActivePassIndexListA[aiShader][1] = 0xFFFF;
        kActivePassIndexListA[aiShader][0] = 0xFFFF;
    }
    static void RenderPersistentPassList(PersistentPassList & arPassList, bool abAlphaPass);
    void RegisterPassGeometryGroup(BSRenderPass * apRenderPass, BSBatchRenderer::GEOMETRY_GROUP_ENUM aeGroup, bool abAddToFront);
    void RegisterAlphaPass(BSRenderPass * apRenderPass);
    void StartGroupingAlphas(const NiBound & aBound, bool abZPrePass, const NiCamera * apCamera, bool abGetSortByClosestPoint);
    void StopGroupingAlphas();
    void ResetGroupingAlphaGroups();
    void SortGroupingAlphaGroups();
    BSBatchRenderer::GeometryGroup * GetNextGroupingAlphasGroup();
    bool IsGroupingAlphas();
    bool IsAlphaGroupZPrePass();
    void SetAutoClearPasses(bool abClear) { bAutoClearPasses = abClear; }
    bool QAutoClearPasses() const { return bAutoClearPasses; }
    void RenderGeometryGroup(BSBatchRenderer::GEOMETRY_GROUP_ENUM aeGroup, bool abAlphaPass) {
        pGeometryGroupsA[aeGroup]->Render(abAlphaPass);
    }
    void SortAlphaPasses(const NiCamera * apCamera, bool abGetSortByClosestPoint);
    float GetNextAlphaDepth(const NiPoint3 & arViewDir, float afRadiusMultiplier);
    void RenderNextAlpha(const NiPoint3 & arViewDir, float afRadiusMultiplier, float afStopDepth);
    void ClearAlphaLists();
    int GetGroupCount(BSBatchRenderer::GEOMETRY_GROUP_ENUM aeGroup) const { return pGeometryGroupsA[aeGroup]->uiCount; }
    BSBatchRenderer::GeometryGroup * GetGroup(BSBatchRenderer::GEOMETRY_GROUP_ENUM aeGroup) { return pGeometryGroupsA[aeGroup]; }
    void RegisterPass(BSRenderPass * apRenderPass);
    void RegisterGeometryGroupPass(BSRenderPass * apRenderPass, BSBatchRenderer::GEOMETRY_GROUP_ENUM aGroup, BSBatchRenderer::GeometryGroup * apGeometryGroup, bool aAddToFront);
    static void SetGroupingAlphas(int aGroupingAlphas);
    static void SetCurrentAlphaGroup(BSBatchRenderer::GeometryGroup * apGeometryGroup);
    static void SetAlphaGroupZPrePass(bool aZPrePass);
    static int QGroupingAlphas();
    static BSBatchRenderer::GeometryGroup * QCurrentAlphaGroup();
    static bool QAlphaGroupZPrePass();
protected:
    void RegisterPassImpl(BSRenderPass * apRenderPass);
    void RegisterGeometryGroupPassImpl(BSRenderPass * apRenderPass, BSBatchRenderer::GEOMETRY_GROUP_ENUM aGroup, BSBatchRenderer::GeometryGroup * apGeometryGroup, bool aAddToFront);
    static void ShaderSetup(BSRenderPass * apRenderPass, BSShader * apShader);
    static void ShaderSetup(BSRenderPass * apRenderPass, BSShader * apShader, bool abAlphaPass);
    static void MaterialSetup(BSRenderPass *, BSShader *);
private:
    void UpdateCommandBufferPasses(unsigned int auiGroup, unsigned int auiPassEnum, char * apCommandBuffer, BSBatchRenderer::PassGroup * apPassGroup);
    BSBatchRenderer::CommandBufferPassesData * GetCommandBufferPasses(unsigned int auiGroup, unsigned int auiPassEnum, BSBatchRenderer::PassGroup * apPassGroup);
    BSBatchRenderer::CommandBufferPassesData * AllocateCommandBufferPassesData(unsigned int aOwnerIndex);
public:
    static const unsigned int usNextPassGroupNullC;
protected:
    static BSShader * pLastShader;
    static unsigned int uiLastPass;
    static const BSShaderMaterial * pLastMaterial;
    static bool bPIXEventStarted;
    static bool bRegisterCommandBuffers;
public:
    static BSBatchRenderer::SimpleListCache CacheInfo;
protected:
    static int iGroupingAlphas;
    static bool bAlphaGroupZPrePass;
    static BSBatchRenderer::GeometryGroup * pCurrentAlphaGroup;
private:
    static const unsigned int uiGroupingAlphasGroupMax;
protected:
    BSTArray<BSBatchRenderer::PassGroup, BSTArrayHeapAllocator> RenderPassA[13];  // 0x8
    BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BSBatchRenderer::PassGroup, BSTArrayHeapAllocator>, BSBatchRenderer::RenderPassMapAccess> > RenderPassMap[13];  // 0x140
    unsigned int kActivePassIndexListA[13][2];  // 0x2e0
    unsigned int uiCurrentFirstPass;  // 0x348
    unsigned int uiCurrentLastPass;  // 0x34c
    bool bAutoClearPasses;  // 0x350
#ifdef BETAVERSION
    GeometryGroup *pGeometryGroupsA[24];
#else
    BSBatchRenderer::GeometryGroup * pGeometryGroupsA[23];  // 0x358
#endif
    BSBatchRenderer::GeometryGroup * pAlphaGroup;  // 0x410
private:
    unsigned int uiGroupingAlphasGroupCount;  // 0x418
    BSBatchRenderer::GeometryGroup * pGroupingAlphasGroup;  // 0x420
    BSTArray<BSBatchRenderer::CommandBufferPassesDataEntry, BSTArrayHeapAllocator> CommandBufferPassesA;  // 0x428
    BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BSBatchRenderer::CommandBufferPassesDataEntry, BSTArrayHeapAllocator>, BSBatchRenderer::CommandBufferPassesMapAccess> > CommandBufferPasses;  // 0x440
    BSBatchRenderer::CommandBufferPassesData * pBufferPassesCurr;  // 0x460
    BSBatchRenderer::CommandBufferPassesData * pBufferPassesHead;  // 0x468
    BSBatchRenderer::CommandBufferPassesData ** ppBufferPassesTail;  // 0x470
    unsigned int BufferPassesCurrAllocFrame;  // 0x478
};
