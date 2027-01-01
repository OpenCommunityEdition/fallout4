#include "bsmain/bsiostream.h"
#include "bsshader/bscomputeshader.h"

void BSComputeShader::ReloadShaders(BSIStream *apStream) {
    LoadTechniquesFromStream(apStream);
}
