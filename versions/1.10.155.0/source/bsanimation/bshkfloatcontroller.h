#pragma once
#include "bsanimation/bshknontransformcontroller.h"

class hkbGeneratorOutput;

class BShkFloatController : public BShkNonTransformController {
public:
    BShkFloatController() {}
    float GetValue(const hkbGeneratorOutput &) const;
    float GetRawValue(const hkbGeneratorOutput & arOutput) const;
};
