#pragma once

namespace Scaleform {

namespace Render {

class PerlinGenerator {
public:
    struct NoisePrimeSet {
        unsigned int primes[4];  // 0x0
    };
    PerlinGenerator(unsigned int, unsigned int);
    float TurbulenceNoise(float, float);
    float InterpolatedNoise(float, float);
private:
    float Noise(int, int);
    float SmoothNoise(int, int);
    float LinearInterpolate(float, float, float);
    float CosInterpolate(float, float, float);
    static const Scaleform::Render::PerlinGenerator::NoisePrimeSet NoisePrimeFactors[0];
    Scaleform::Render::PerlinGenerator::NoisePrimeSet PrimeSet;  // 0x0
};

class LFSR {
public:
    LFSR(unsigned int);
    unsigned int Next(int);
private:
    static const unsigned int FeedbackPoly[0];
    unsigned int MaximumOutput;  // 0x0
    unsigned int FeedbackIndex;  // 0x4
};

}  // namespace Render

}  // namespace Scaleform
