#pragma once

class GrassParam {
public:
    GrassParam();
    const char * pcGeomFilename;  // 0x0
    unsigned int iGrassID;  // 0x8
    float fPositionRange;  // 0xc
    float fHeightRange;  // 0x10
    float fColorRange;  // 0x14
    float fWaveOffsetRange;  // 0x18
    float fWavePeriod;  // 0x1c
    bool bVertexLighting;  // 0x20
    bool bUniformScaing;  // 0x21
    bool bFitToSlope;  // 0x22
    bool bWind;  // 0x23
};
