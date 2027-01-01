#include <string.h>
#include "bscore/bsassert.h"
#include "bscore/win32/bsstring_win32.h"
#include "bsshader/bsrenderpass.h"
#include "bsshader/bsshader.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/shaders/bsbloodsplattershader.h"
#include "gamebryo/corelibs/nimain/nicolor.h"

#undef BS_FILE
#define BS_FILE "Shaders\\BSBloodSplatterShader.cpp"

BSBloodSplatterShader::BSBloodSplatterShader() : BSShader("BloodSplatter") {
    iShaderType = 9;
    LightLoc.Set(0.9f, 0.9f, 0.0f, 0.1f);
    BSShaderManager::GetTexture("Textures\\Blood\\FXBloodFlare.dds", true, spDefaultFlareTexture, false, false, false);
    pInstance = this;
}

void BSBloodSplatterShader::RestoreGeometry(BSRenderPass *apRenderPass) {}

void BSBloodSplatterShader::GetTechniqueName(unsigned int auiTechniqueID, char *apBuffer, unsigned int auiBufferSize) {
    BSsprintf(apBuffer, auiBufferSize, "BloodSplatter");
    if (auiTechniqueID == 1)
        BSstrcat(apBuffer, auiBufferSize, "Flare");
}

unsigned int BSBloodSplatterShader::GetTechniqueID(unsigned int auiPass) {
    BSASSERT(307, auiPass < 2, "BSBloodSplatterShader: bad technique ID");
    return auiPass;
}

unsigned int BSBloodSplatterShader::GetTechniqueCount() {
    return 2;
}
