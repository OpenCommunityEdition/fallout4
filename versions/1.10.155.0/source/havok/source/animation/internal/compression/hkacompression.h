#pragma once

class hkVector4f;

class hkaCompression {
public:
    static void approximateNURBSCurve(int, const float *, const hkVector4f *, int, float, int *, float *, int *, hkVector4f *);
    static const unsigned char * computePackedNurbsOffsets(const unsigned char *, const unsigned int *, unsigned int, unsigned int);
    static void sampleDynamicScalarsInternal(float *, int, const unsigned short *, const float *, const float *, const unsigned short *, int);
};
