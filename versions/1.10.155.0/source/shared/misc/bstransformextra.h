#pragma once
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/nitransform.h"

class BSFixedString;
class NiRTTI;

class BSTransformExtra : public NiExtraData {
public:
    virtual const NiRTTI * GetRTTI() const;
    BSTransformExtra();
    static const BSFixedString & Tag();
    NiTransform & QTransform();
    static const NiRTTI ms_RTTI;
protected:
    static const BSFixedString TagS;
    NiTransform kTransform;  // 0x20
};
