#pragma once

struct ShortVert {
    bool NotZero(float afMult) const;
    static bool NotZero(short asV, float afMult);
    short sX;  // 0x0
    short sY;  // 0x2
    short sZ;  // 0x4
};
