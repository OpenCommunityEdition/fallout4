#pragma once

namespace Scaleform {

namespace Alg {

class Random {
public:
    enum RandomConstants {
        Random_SeedCount = 8,
    };
    class Generator {
    public:
        Generator();
        void SeedRandom(unsigned long);
        unsigned long NextRandom();
        float GetUnitFloat();
        unsigned long Q[8];  // 0x0
        unsigned long C;  // 0x20
        unsigned long I;  // 0x24
    };
    static unsigned long NextRandom();
    static void SeedRandom(unsigned long);
    static float GetUnitFloat();
};

}  // namespace Alg

}  // namespace Scaleform
