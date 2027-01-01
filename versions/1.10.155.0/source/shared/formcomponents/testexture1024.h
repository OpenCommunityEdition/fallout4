#pragma once
#include "shared/formcomponents/testexture.h"

class TESTexture1024 : public TESTexture {
public:
    virtual unsigned int GetMaxAllowedSize() { return 1024; }
};
