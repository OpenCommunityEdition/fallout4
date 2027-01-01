#include "bscore/bsassert.h"
#include "bsshader/bsrenderpass.h"
#include "bsshader/bsshader.h"
#include "bsshader/shaders/bsdistanttreeshader.h"

int BSsprintf(char *, unsigned __int64, const char *, ...);
#undef BS_FILE
#define BS_FILE "Shaders\\BSDistantTreeShader.cpp"

BSDistantTreeShader::BSDistantTreeShader() : BSShader("DistantTree"), uiNumInstances(0) {
    iShaderType = 2;
    pInstance = this;
}

BSDistantTreeShader::~BSDistantTreeShader() {
    pInstance = 0;
    DeleteShaders();
}

void BSDistantTreeShader::Shutdown() {
    DeleteShaders();
}

void BSDistantTreeShader::RestoreTechnique(unsigned int auiCurrentPass) {
    EndTechnique();
}

void BSDistantTreeShader::RestoreGeometry(BSRenderPass *apRenderPass) {}

void BSDistantTreeShader::GetTechniqueName(unsigned int auiTechniqueID, char *apBuffer, unsigned int auiBufferSize) {
    switch (auiTechniqueID) {
    case 1:
        BSsprintf(apBuffer, auiBufferSize, "BSDistantTreeDepth");
        break;
    case 0:
        BSsprintf(apBuffer, auiBufferSize, "BSDistantTree");
        break;
    }
}

unsigned int BSDistantTreeShader::GetTechniqueID(unsigned int auiPass) {
    BSASSERT(254, auiPass < 2, "BSDistantTreeShader: bad technique ID");
    return auiPass;
}
