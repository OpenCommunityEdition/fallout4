#pragma once

class NiPoint2;
class NiPoint3;
class TESRegionPoint;

class TESRegionNoiseFunction {
public:
    virtual ~TESRegionNoiseFunction();
private:
    static float CosineInterpolate(float afVal1, float afVal2, float afFrac);
    static float SmoothedNoise(int aiX, int aiY, float (*NoiseFunc)(int, int));
    static float InterpolatedNoise(float afX, float afY, float (*NoiseFunc)(int, int));
public:
    TESRegionNoiseFunction(unsigned short asPersistence, unsigned short asOctaves);
    static float GetBasicNoise1(int aiX, int aiY);
    static float GetBasicNoise2(int aiX, int aiY);
    static float GetBasicNoise3(int aiX, int aiY);
    static float GetBasicNoise4(int aiX, int aiY);
    float GetValue(float afVal1, float afVal2, bool abInterp, bool abSmooth);
    float GetValue(TESRegionPoint * arCheck, bool abInterp, bool abSmooth);
    float GetValue(const NiPoint2 & arCheck, bool abInterp, bool abSmooth);
    float GetValue(const NiPoint3 & arCheck, bool abInterp, bool abSmooth);
private:
    unsigned short sPersistence;  // 0x8
    unsigned short sOctaves;  // 0xa
};
