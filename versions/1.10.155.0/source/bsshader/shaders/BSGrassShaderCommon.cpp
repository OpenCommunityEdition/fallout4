#include "bsshader/shaders/bsgrassshadercommon.h"

namespace BSGrassShaderPixelConstants {

unsigned int GetSize(unsigned int auiValue, unsigned int auiValue2) {
    switch (auiValue) {
    case 0:
        return 1;
    case 1:
        return 1;
    }
    return 0;
}

}  // namespace BSGrassShaderPixelConstants

GrassParam::GrassParam() {
    fWavePeriod = 1.0f;
    bVertexLighting = false;
    bUniformScaing = false;
    bFitToSlope = false;
    bWind = false;
    iGrassID = 0;
    fPositionRange = 0.0f;
    fHeightRange = 0.0f;
    fColorRange = 0.0f;
    pcGeomFilename = 0;
    fWaveOffsetRange = 0.0f;
}

namespace BSGrassShaderMacros {

unsigned int GetVertexShaderID(unsigned int auiID) {
    return auiID;
}

unsigned int GetPixelShaderID(unsigned int auiID) {
    return auiID;
}

unsigned int GetShaderVersion() {
    return 9;
}

}  // namespace BSGrassShaderMacros
