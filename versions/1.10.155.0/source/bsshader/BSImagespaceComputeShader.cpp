#include "bsshader/bsimagespacecomputeshader.h"
#include "bsshader/imagespaceeffect.h"
#include "bsshader/shaders/bsimagespaceshader.h"

BSImagespaceComputeShader::BSImagespaceComputeShader(const char *apFXPFilename) : BSImagespaceShader(apFXPFilename) {
    bIsComputeShader = true;
}

BSImagespaceComputeShader::~BSImagespaceComputeShader() {}
