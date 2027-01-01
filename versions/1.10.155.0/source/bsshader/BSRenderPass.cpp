#include "bscore/bsnonreentrantspinlock.h"
#include "bscore/bssmallblockallocator.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsgraphics/bsgraphicsresourcecache.h"
#include "bsmain/xinisetting.h"
#include "bsshader/bslight.h"
#include "bsshader/bsrenderpass.h"
#include "bsshader/bsshader.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/debrisinstancegroup.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/nialphaproperty.h"

namespace { extern BSSmallBlockAllocatorUtil::TLockingUserPool<88, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock> *pRenderPassCacheAlloc; }
extern MEM_CONTEXT etMemContextS;

namespace {

SettingT<INISettingCollection> iRenderPassCacheSize("iRenderPassCacheSize:Display", 5120);

}  // namespace

void *BSRenderPass::operator new(unsigned __int64 size) {
    AutoMemContext memContext(MC_RENDER_PROPERTY, true, __FILE__, __LINE__);
    void *pAllocate = pRenderPassCacheAlloc->Allocate();
    return pAllocate;
}

void BSRenderPass::operator delete(void *apBuffer, unsigned __int64 aiValue) {
    pRenderPassCacheAlloc->Deallocate(apBuffer);
}

BSRenderPass::BSRenderPass() : pCommandBuffer(0), pShader(0), pShaderProperty(0), pGeometry(0), pInstanceGroupPass(0) {
    pDebrisInstanceGroupPass = 0;
    ppSceneLights = 0;
    pNext = 0;
    pPassGroupNext = 0;
    uiPassEnum = 0;
    eAccumulationHint = 0;
    ucExtraParam = 0;
    ucLODMode = 0;
    bFirstPerson = false;
    ucNumLights = 0;
}

BSRenderPass::BSRenderPass(BSShader *apShader, BSShaderProperty *apShaderProperty, BSGeometry *apGeometry, unsigned int auiPassEnum,
                           unsigned char ausNumLights, BSLight **appSceneLights) : pCommandBuffer(0), pShader(apShader),
                           pShaderProperty(apShaderProperty), pGeometry(apGeometry), pInstanceGroupPass(0) {
    pDebrisInstanceGroupPass = 0;
    ppSceneLights = 0;
    pNext = 0;
    pPassGroupNext = 0;
    eAccumulationHint = 0;
    ucExtraParam = 0;
    ucLODMode = 3;
    bFirstPerson = false;
    ucNumLights = ausNumLights;
    uiPassEnum = auiPassEnum;
    if (ausNumLights != 0)
        SetLights(ausNumLights, appSceneLights);
}

NiAlphaProperty *BSRenderPass::GetAlphaProperty() const {
    return pGeometry->QAlphaProperty();
}

void BSRenderPass::Set(BSShader *apShader, BSShaderProperty *apShaderProperty, BSGeometry *apGeometry, unsigned int auiPassEnum,
                       unsigned char ausNumLights, BSLight **appSceneLights) {
    pShader = apShader;
    pShaderProperty = apShaderProperty;
    uiPassEnum = auiPassEnum;
    pGeometry = apGeometry;
    eAccumulationHint = 0;
    SetLights(ausNumLights, appSceneLights);
    ucExtraParam = 0;
    ucLODMode = 3;
    bFirstPerson = false;
}

void BSRenderPass::SetNext(BSRenderPass *apPass) {
    if (apPass)
        apPass->pNext = pNext;
    pNext = apPass;
}
