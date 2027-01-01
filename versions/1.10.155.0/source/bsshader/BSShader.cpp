#include <windows.h>
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmain/bsiostream.h"
#include "bsshader/bsshader.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/bsshadermaterial.h"
#include "bsshader/bsshadertechniqueidmap.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bsskininstance.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/niskininstance.h"
#ifdef BETAVERSION
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#endif

namespace { extern NiSkinInstance *pCurrentSkinInstance; }
extern __declspec(thread) MEM_CONTEXT etMemContextS;
namespace BSGraphics { namespace Utility { void CalculateBoneMatrices(const BSGeometry &); } }

BSShader::BSShader(const char *apFXPFilename) : pFXPFilename(apFXPFilename) {
    if (apFXPFilename)
        BSShaderManager::RegisterShaderLoader(apFXPFilename, this);
}

BSShader::~BSShader() {
    if (pFXPFilename)
        BSShaderManager::UnregisterShaderLoader(pFXPFilename);
    DeleteShaders();
}

void BSShader::RecreateRendererData() {}

void BSShader::InvalidateSkinInstance() {
    pCurrentSkinInstance = 0;
}

void BSShader::SetupBoneMatrices(const BSGeometry &arGeometry, float *apDest, float *apPreviousBonesDest, unsigned int auiDestSize) {
    AutoMemContext memContext(MC_RENDER_SYSTEM, true, __FILE__, __LINE__);
    BSSkin::Instance *pSkinInstance = arGeometry.QSkinInstance();
    if (pSkinInstance && pSkinInstance->QBoneTransforms().QSize() != 0) {
        BSGraphics::Utility::CalculateBoneMatrices(arGeometry);
        void *pPreviousBoneMatrixCache = pSkinInstance->QPreviousBoneMatrixCache();
        if (apDest) {
            memcpy_s(apDest, auiDestSize, pSkinInstance->QBoneMatrixCache(), auiDestSize);
            memcpy_s(apPreviousBonesDest, auiDestSize, pPreviousBoneMatrixCache, auiDestSize);
        }
    }
}

void BSShader::SetupMaterial(const BSShaderMaterial *apShaderMaterial) {}

void BSShader::RestoreMaterial(const BSShaderMaterial *apShaderMaterial) {}

void BSShader::SetupMaterialSecondary(const BSShaderMaterial *apShaderMaterial) {}

#ifdef BETAVERSION
void BSShader::FreeFileBuffer(char *apBuffer) {
    MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(apBuffer);
}
#endif

void BSShader::ReloadShaders(bool apStream) {
    DeleteShaders();
}

void BSShader::ReloadShaders(BSIStream *apStream) {
    Load(apStream);
}

void BSShader::EndTechnique() const {
    pCurrentVertexShader = 0;
    pCurrentHullShader = 0;
    pCurrentDomainShader = 0;
    pCurrentPixelShader = 0;
    pCurrentComputeShader = 0;
}
