#pragma once
#include "shared/tesforms/character/bgskeyword.h"

class BGSAction : public BGSKeyword {
public:
    BGSAction();
    virtual ~BGSAction();
    unsigned int QIndex() const { return uiIndex; }
    static unsigned int QActionCount() { return uiActionCount; }
    static const unsigned int uiTypeID = AACT_ID;
private:
    static unsigned int uiActionCount;
    unsigned int uiIndex;
};
