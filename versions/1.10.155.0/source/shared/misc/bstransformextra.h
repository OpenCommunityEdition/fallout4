#pragma once
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/nitransform.h"

class BSFixedString;
class NiRTTI;

class BSTransformExtra : public NiExtraData {
public:
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    BSTransformExtra() : NiExtraData(TagS) {}
    static const BSFixedString & Tag() { return TagS; }
    NiTransform & QTransform() { return kTransform; }
    static const NiRTTI ms_RTTI;
protected:
    static const BSFixedString TagS;
    NiTransform kTransform;  // 0x20
};
