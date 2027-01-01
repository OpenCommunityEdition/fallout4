#include "bscore/bstarray.h"
#include "bsgraphics/bsgraphicstypes.h"
#include "bsshader/bsrenderpass.h"
#include "bsshader/bsshader.h"
#include "bsshader/imagespaceeffect.h"
#include "bsshader/imagespacetexture.h"
#include "bsshader/shaders/bsimagespaceshader.h"
#include "gamebryo/corelibs/nimain/nitarray.h"

int BSsprintf(char *, unsigned __int64, const char *, ...);

void BSImagespaceShader::Initialize() {
    Load(pLoadStream);
}

void BSImagespaceShader::Shutdown() {
    DeleteShaders();
}

namespace {

#ifdef BETAVERSION
unsigned int GetImagespaceVertexConstantSize(unsigned int auiValue) {
    return 1;
}

unsigned int GetImagespacePixelConstantSize(unsigned int auiValue, unsigned int auiValue2) {
    return 1;
}

unsigned int GetImagespaceComputeConstantSize(unsigned int auiValue) {
    return 1;
}
#endif

}  // namespace

void BSImagespaceShader::ReloadShaders(bool abClear) {
    BSShader::ReloadShaders(abClear);
}

void BSImagespaceShader::GetTechniqueName(unsigned int auiTechniqueID, char *apBuffer, unsigned int auiBufferSize) {
    BSsprintf(apBuffer, auiBufferSize, "Imagespace");
}

void BSImagespaceShader::RestoreGeometry(BSRenderPass *apRenderPass) {
    for (unsigned int i = 0; i < TextureNamesA.QSize(); ++i) {
        if (pTextures.QBase()[i + 1])
            pTextures.QBase()[i + 1]->ClearFromDevice(i);
    }
}

BSGraphics::ShaderMacro *BSImagespaceShader::GetImagespaceFXMacros(BSGraphics::ShaderMacro *apMacros) {
    apMacros->Name = 0;
    apMacros->Definition = 0;
    return apMacros;
}
