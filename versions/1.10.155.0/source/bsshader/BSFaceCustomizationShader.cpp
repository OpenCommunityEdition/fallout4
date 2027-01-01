#include "bsshader/bsfacecustomizationshader.h"
#include "bsshader/bsrenderpass.h"
#include "bsshader/bsshadermaterial.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"

int BSsprintf(char *, unsigned __int64, const char *, ...);

BSFaceCustomizationShader::~BSFaceCustomizationShader() {
    pInstance = 0;
}

unsigned int BSFaceCustomizationShader::GetShaderDeclFromID(unsigned int auiID) {
    return 0;
}

void BSFaceCustomizationShader::SetupMaterial(const BSShaderMaterial *apMaterial) {}

void BSFaceCustomizationShader::RestoreMaterial(const BSShaderMaterial *apShaderMaterial) {}

void BSFaceCustomizationShader::RestoreGeometry(BSRenderPass *apCurrentPass) {}

void BSFaceCustomizationShader::GetTechniqueName(unsigned int auiTechniqueID, char *apBuffer, unsigned int auiBufferSize) {
    BSsprintf(apBuffer, auiBufferSize, "BSFaceCustomization");
}

unsigned int BSFaceCustomizationShader::GetTechniqueCount() {
    return 1;
}
