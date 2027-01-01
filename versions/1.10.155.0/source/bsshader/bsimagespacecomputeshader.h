#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"

class BSImagespaceComputeShader : public BSImagespaceShader {
public:
    BSImagespaceComputeShader(const char * apFXPFilename);
    virtual ~BSImagespaceComputeShader();
};
