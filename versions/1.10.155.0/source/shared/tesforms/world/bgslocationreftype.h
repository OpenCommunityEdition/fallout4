#pragma once
#include "shared/tesforms/character/bgskeyword.h"

class BGSLocationRefType : public BGSKeyword {
public:
    BGSLocationRefType();
    virtual ~BGSLocationRefType();
    static const unsigned int uiTypeID = LCRT_ID;
};
