#pragma once
#include "gamebryo/gamebryoenums.h"

class DoSetColor;
class DoSetColorAlpha;
class NiAVObject;
class NiColorA;

class DoSetColor {
public:
    DoSetColor(const NiColorA & aColor);
    BSVisit::BSVisitControl operator()(NiAVObject * apAVObject);
private:
    DoSetColor & operator=(const DoSetColor &);
    const NiColorA & kColor;  // 0x0
};

class DoSetColorAlpha {
public:
    DoSetColorAlpha(const float afColorAlpha);
    BSVisit::BSVisitControl operator()(NiAVObject * apAVObject);
private:
    DoSetColorAlpha & operator=(const DoSetColorAlpha &);
    const float fColorAlpha;  // 0x0
};
