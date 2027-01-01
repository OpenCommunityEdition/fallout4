#pragma once
#include "bsanimation/bshkfloatcontroller.h"

class NiAVObject;
class hkbGeneratorOutput;

class BShkVisibilityController : public BShkFloatController {
public:
    BShkVisibilityController() {}
    virtual void Sync(const hkbGeneratorOutput & arOutput);
    NiAVObject * QAVObjectTarget() const;
};
