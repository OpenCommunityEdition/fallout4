#pragma once
#include "havok/source/behavior/behavior/driver/footik/hkbfootikdriver.h"

class hkbFootIkControlsModifier;
class hkbGeneratorOutput;

class hkbFootIkControlsModifierUtils {
public:
    static void modifyInternal(hkbFootIkControlsModifier &, hkbGeneratorOutput &, const hkbFootIkDriver::InternalLegData *, int);
    static void setLegOutputProperties(hkbFootIkControlsModifier &, const hkbFootIkDriver::InternalLegData *, int);
};
