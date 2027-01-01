#pragma once
#include "bsanimation/bshkfloatcontroller.h"

class NiAVObject;
class hkbGeneratorOutput;

class BGShkMatFadeController : public BShkFloatController {
public:
    BGShkMatFadeController();
    virtual void Sync(const hkbGeneratorOutput & arOutput);
    void Reset();
    NiAVObject * QAVObjectTarget() const;
protected:
    float fLastFade;  // 0x18
};
