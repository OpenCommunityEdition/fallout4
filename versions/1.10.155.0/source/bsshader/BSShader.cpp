#include "bsmain/bsiostream.h"
#include "bsshader/bsshader.h"

void BSShader::RecreateRendererData() {}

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
