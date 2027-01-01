#pragma once
#include "shared/tesforms/objects/tesobjectmisc.h"

class BGSKeyword;

class TESKey : public TESObjectMISC {
public:
    TESKey();
    virtual ~TESKey();
    virtual BGSKeyword *GetDefaultKeyword() const;
    static const unsigned int uiTypeID = KEYM_ID;
};
