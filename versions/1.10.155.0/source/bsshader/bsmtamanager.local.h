#pragma once
#include "bscore/bseventflags.h"
#include "bscore/bstarray.h"
#include "bsshader/bsbatchrenderer.h"
#ifdef BETAVERSION
#include "bsshader/bsshaderaccumulator.h"
#endif

class BSBatchRenderer;
class BSGeometry;
class BSRenderPass;
class BSTArrayHeapAllocator;
namespace BSMTAManager { class CalculateBoneMatricesTask; class JobData; class RegisterBatchRendererPassTask; class RegisterGeometryGroupPassTask; }

namespace BSMTAManager {

class RegisterObjectTask {
public:
    RegisterObjectTask(BSGeometry * apGeometry, int aGroupingAlphas, BSBatchRenderer::GeometryGroup * apCurrentAlphaGroup, bool aAlphaGroupZPrePass);
    RegisterObjectTask();
    void Execute();
    BSGeometry * pGeometry;  // 0x0
    int GroupingAlphas;  // 0x8
    BSBatchRenderer::GeometryGroup * pCurrentAlphaGroup;  // 0x10
    bool AlphaGroupZPrePass;  // 0x18
    BSMTAManager::JobData * pOwner;  // 0x20
    unsigned int RegisterBatchRendererPassIndex;  // 0x28
    unsigned int RegisterBatchRendererPassCount;  // 0x2c
    unsigned int RegisterGeometryGroupPassIndex;  // 0x30
    unsigned int RegisterGeometryGroupPassCount;  // 0x34
};

class CalculateBoneMatricesTask {
public:
    CalculateBoneMatricesTask(BSGeometry * apGeometry);
    CalculateBoneMatricesTask();
    bool operator==(const BSMTAManager::CalculateBoneMatricesTask & arRhs) const;
    void Execute();
    BSGeometry * pGeometry;  // 0x0
};

class RegisterBatchRendererPassTask {
public:
    RegisterBatchRendererPassTask(BSBatchRenderer * apBatchRenderer, BSRenderPass * apRenderPass);
    RegisterBatchRendererPassTask();
    void Execute();
    BSBatchRenderer * pBatchRenderer;  // 0x0
    BSRenderPass * pRenderPass;  // 0x8
};

class RegisterGeometryGroupPassTask {
public:
    RegisterGeometryGroupPassTask(BSBatchRenderer * apBatchRenderer, BSRenderPass * apRenderPass, BSBatchRenderer::GEOMETRY_GROUP_ENUM aGroup, BSBatchRenderer::GeometryGroup * apGeometryGroup, bool aAddToFront);
    RegisterGeometryGroupPassTask();
    void Execute();
    BSBatchRenderer * pBatchRenderer;  // 0x0
    BSRenderPass * pRenderPass;  // 0x8
    BSBatchRenderer::GeometryGroup * pGeometryGroup;  // 0x10
    BSBatchRenderer::GEOMETRY_GROUP_ENUM Group;  // 0x18
    bool AddToFront;  // 0x1c
};

class JobData {
public:
    JobData();
    void Init();
    void Kill();
    void Reset();
    BSTArray<BSMTAManager::RegisterBatchRendererPassTask, BSTArrayHeapAllocator> RegisterBatchRendererPassA;  // 0x0
    BSTArray<BSMTAManager::RegisterGeometryGroupPassTask, BSTArrayHeapAllocator> RegisterGeometryGroupPassA;  // 0x18
#ifdef BETAVERSION
    BSShaderAccumulator::DebugStats Stats;
#endif
    BSEventFlag FinishedEvent;  // 0x30
};

}  // namespace BSMTAManager
