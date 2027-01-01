#include "bsshader/imagespacedata.h"

void ImageSpaceData::ClearModData() {
    fHighestFadeAmount = 0.0f;
    kModData.fDataA[0] = 0.0f;
    kModData.fDataA[1] = 0.0f;
    kModData.fDataA[2] = 0.0f;
    kModData.fDataA[3] = 0.0f;
    kModData.fDataA[4] = 0.0f;
    kModData.fDataA[5] = 0.0f;
    kModData.fDataA[6] = 0.0f;
    kModData.fDataA[13] = 0.0f;
    kModData.fDataA[19] = 0.0f;
    kModData.fDataA[16] = 0.0f;
    kModData.fDataA[17] = 0.0f;
}
