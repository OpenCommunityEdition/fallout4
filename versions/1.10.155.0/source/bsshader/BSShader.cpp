#include "bsmain/bsiostream.h"
#include "bsshader/bsshader.h"
#ifdef BETAVERSION
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#endif

void BSShader::RecreateRendererData() {}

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
