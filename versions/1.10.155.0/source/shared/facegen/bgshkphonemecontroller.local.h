#pragma once
#include "bsanimation/bshkfloatcontroller.h"
#include "bsanimation/bshknontransformcontroller.h"
#include "bssystem/bsfixedstring.h"

class BSFaceGenAnimationData;
class BSFaceGenNiNode;
class NiAVObject;
class hkbGeneratorOutput;

class BGShkPhonemeController : public BShkFloatController {
public:
    enum TARGET_STATE {
        TS_GOOD = -1,
        TS_BAD,
        TS_SEARCHING,
        TS_SEARCHCOUNT = 6,
    };
    BGShkPhonemeController();
    virtual void Sync(const hkbGeneratorOutput & arOutput);
    virtual bool Init(BShkNonTransformController::ConstructionInfo & arCInfo);
    virtual bool FindTarget(const char * apName, NiAVObject * apRoot);
    BSFaceGenNiNode * QFaceGenNiNodeTarget() const;
    unsigned int QTargetMorph() const;
protected:
    void SetTargetValue(BSFaceGenAnimationData * apData, float afData);
    void SetTargetValue(float);
    float GetTargetValue(BSFaceGenAnimationData * apData) const;
    BSFixedString TargetName;  // 0x18
    unsigned short nTarget;  // 0x20
    short iTargetState;  // 0x22
};
