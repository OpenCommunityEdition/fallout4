#pragma once
#include "shared/tesforms/character/bgskeyword.h"

class BGSAction : public BGSKeyword {
public:
    BGSAction();
    virtual ~BGSAction();
    unsigned int QIndex() const;
    static unsigned int QActionCount();
    static const unsigned int uiTypeID;
private:
    static unsigned int uiActionCount;
    unsigned int uiIndex;  // 0x28
};
