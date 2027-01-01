#pragma once
#include "bscore/bscoretypes.h"

class BSUInt128 {
public:
    BSUInt128();

    friend bool operator==(const BSUInt128 &arLeft, const BSUInt128 &arRight) { return arLeft.Low == arRight.Low && arLeft.High == arRight.High; }

    friend bool operator>(const BSUInt128 &arLeft, const BSUInt128 &arRight) {
        if (arLeft.High == arRight.High)
            return arLeft.Low > arRight.Low;
        return arLeft.High > arRight.High;
    }

private:
    unsigned __int64 Low;
    unsigned __int64 High;
};
