#include <intrin.h>
#include "bscore/bsnonreentrantspinlock.h"
#include "bscore/bssmallblockallocator.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsgraphics/bsgraphicsresourcecache.h"
#include "bsmain/xinisetting.h"
#include "bsshader/bslight.h"
#include "bsshader/bsrenderpass.h"
#include "bsshader/bsshader.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/debrisinstancegroup.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/nialphaproperty.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

namespace { BSLight **AllocateLightArray(unsigned int aCount); }
namespace { extern BSSmallBlockAllocatorUtil::TLockingUserPool<32, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock> *pLightArrayCacheAlloc; }
namespace BSGraphics { extern BSGraphics::Renderer gRenderer; }
namespace { extern BSSmallBlockAllocatorUtil::TLockingUserPool<88, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock> *pRenderPassCacheAlloc; }
extern MEM_CONTEXT etMemContextS;

namespace {

SettingT<INISettingCollection> iRenderPassCacheSize("iRenderPassCacheSize:Display", 5120);

void DeallocateLightArray(BSLight **appLights, unsigned int aCount) {
    if (aCount <= 4) {
        pLightArrayCacheAlloc->Deallocate(appLights);
        return;
    }
    delete[] appLights;
}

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

void BSRenderPass::SetLights(unsigned char aucNumLights, BSLight **appSceneLights) {
    BSLight **sceneLights = ppSceneLights;
    bool bResult = sceneLights && aucNumLights > ucNumLights;
    if (bResult) {
        if (ucNumLights <= 4)
            pLightArrayCacheAlloc->Deallocate(sceneLights);
        else
            delete[] sceneLights;
        ppSceneLights = 0;
    }
    if (!ppSceneLights && aucNumLights)
        ppSceneLights = AllocateLightArray(aucNumLights);
    ucNumLights = aucNumLights;
    for (unsigned char i = 0; i < aucNumLights; ++i)
        ppSceneLights[i] = appSceneLights[i];
}

BSRenderPass::~BSRenderPass() {
    BSLight **pData;
    char *pcString;
    BSLight **t = ppSceneLights;
    uiPassEnum = 0;
    if (t) {
        if (ucNumLights <= 4)
            pLightArrayCacheAlloc->Deallocate(t);
        else
            delete[] t;
        pData = t;
    } else {
        pData = 0;
    }
    char *otherT = pCommandBuffer;
    ppSceneLights = 0;
    ucExtraParam = 0;
    if (otherT) {
        BSGraphics::gRenderer.CleanupCommandBuffer(otherT);
        char *newT = pCommandBuffer;
        delete[] newT;
        pcString = newT;
    } else {
        pcString = reinterpret_cast<char *>(pData);
    }
    pCommandBuffer = 0;
}

void BSRenderPass::SetNext(BSRenderPass *apPass) {
    if (apPass)
        apPass->pNext = pNext;
    pNext = apPass;
}

void BSRenderPass::EnableBatchAllocMode(bool abEnable) {
    if (abEnable) {
        pRenderPassCacheAlloc->EnableBatchMode();
        pLightArrayCacheAlloc->EnableBatchMode();
    } else {
        pLightArrayCacheAlloc->DisableBatchMode();
        pRenderPassCacheAlloc->DisableBatchMode();
    }
}
