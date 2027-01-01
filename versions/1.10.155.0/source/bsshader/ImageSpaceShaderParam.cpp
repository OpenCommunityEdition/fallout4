#include "bscore/memorymanager.h"
#include "bsshader/imagespaceshaderparam.h"

void ImageSpaceShaderParam::ClearConstantGroup() {
    float *pData = pfVertexConstantGroup;
    if (pData) {
        delete[] pData;
        pfVertexConstantGroup = 0;
        iVSize = 0;
    }
    float *pOtherData = pfPixelConstantGroup;
    if (pOtherData) {
        delete[] pOtherData;
        pfPixelConstantGroup = 0;
        iPSize = 0;
    }
}

void ImageSpaceShaderParam::SetVertexConstant(int aiIndex, float *const apfVal) {
    float fval0 = apfVal[0], fval1 = apfVal[1], fval2 = apfVal[2], fval3 = apfVal[3];
    SetVertexConstant(aiIndex, fval0, fval1, fval2, fval3);
}

void ImageSpaceShaderParam::SetVertexConstant(int aiIndex, float afVal0, float afVal1, float afVal2, float afVal3) {
    __int64 ioffset = aiIndex * 4;
    float *pfvalues = pfVertexConstantGroup;
    pfvalues[ioffset] = afVal0;
    pfvalues[ioffset + 1] = afVal1;
    pfvalues[ioffset + 2] = afVal2;
    pfvalues[ioffset + 3] = afVal3;
}

void ImageSpaceShaderParam::SetPixelConstant(int aiIndex, float *const apfVal) {
    float fval0 = apfVal[0], fval1 = apfVal[1], fval2 = apfVal[2], fval3 = apfVal[3];
    SetPixelConstant(aiIndex, fval0, fval1, fval2, fval3);
}

void ImageSpaceShaderParam::SetPixelConstant(int aiIndex, float afVal0, float afVal1, float afVal2, float afVal3) {
    __int64 ioffset = aiIndex * 4;
    float *pfvalues = pfPixelConstantGroup;
    pfvalues[ioffset] = afVal0;
    pfvalues[ioffset + 1] = afVal1;
    pfvalues[ioffset + 2] = afVal2;
    pfvalues[ioffset + 3] = afVal3;
}
