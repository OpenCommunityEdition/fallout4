#pragma once
#include "shared/formcomponents/testexture.h"

class TESIcon : public TESTexture {
public:
    TESIcon();
    static unsigned int GetComponentType();
    virtual const char *GetDefaultPath() const;
    static const unsigned int uiComponentType = 'NCIC';
};
