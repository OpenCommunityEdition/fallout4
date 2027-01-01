#include <intrin.h>
#include "bscore/bstscattertable.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsmain/bsiostream.h"
#include "bsshader/bscomputeshader.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/bsshadertechniqueidmap.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"

BSComputeShader::BSComputeShader(const char *apFXPFilename) : pFXPFilename(apFXPFilename) {
    if (pFXPFilename)
        BSShaderManager::RegisterShaderLoader(pFXPFilename, this);
}

BSComputeShader::~BSComputeShader() {
    if (pFXPFilename)
        BSShaderManager::UnregisterShaderLoader(pFXPFilename);
}

void BSComputeShader::ReloadShaders(BSIStream *apStream) {
    LoadTechniquesFromStream(apStream);
}
