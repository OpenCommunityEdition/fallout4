#include "bscore/bsassert.h"
#include "bscore/win32/bsstring_win32.h"
#include "bsshader/bsshader.h"
#include "bsshader/shaders/bsskyshader.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "shared/sky/sky.h"

#undef BS_FILE
#define BS_FILE "Shaders\\BSSkyShader.cpp"

NiColorA BSSkyShader::pSkyColor[3];

BSSkyShader::BSSkyShader() : BSShader("Sky") {
    iShaderType = 7;
    pSkyColor[0] = NiColorA::BLACK;
    pSkyColor[1] = NiColorA::BLACK;
    pSkyColor[2] = NiColorA::BLACK;
    pInstance = this;
}

BSSkyShader::~BSSkyShader() {
    pInstance = 0;
}

void BSSkyShader::GetTechniqueName(unsigned int auiTechniqueID, char *apBuffer, unsigned int auiBufferSize) {
    switch (auiTechniqueID) {
    case 0:
        BSsprintf(apBuffer, auiBufferSize, "BSSkySunOcclude");
        break;
    case 8:
        BSsprintf(apBuffer, auiBufferSize, "BSSkySunGlare");
        break;
    case 2:
        BSsprintf(apBuffer, auiBufferSize, "BSSkyMoonAndStarsMask");
        break;
    case 3:
        BSsprintf(apBuffer, auiBufferSize, "BSSkyStars");
        break;
    case 5:
        BSsprintf(apBuffer, auiBufferSize, "BSSkyClouds");
        break;
    case 6:
        BSsprintf(apBuffer, auiBufferSize, "BSSkyCloudsLerp");
        break;
    case 7:
        BSsprintf(apBuffer, auiBufferSize, "BSSkyCloudsFade");
        break;
    case 4:
        BSsprintf(apBuffer, auiBufferSize, "BSSkyTexture");
        break;
    case 1:
        BSsprintf(apBuffer, auiBufferSize, "BSSky");
        break;
    }
}

unsigned int BSSkyShader::GetTechniqueCount() {
    return 9;
}

unsigned int BSSkyShader::GetTechniqueID(unsigned int auiPass) {
    BSASSERT(500, auiPass <= 9, "BSSkyShader: bad technique ID");
    return auiPass;
}
