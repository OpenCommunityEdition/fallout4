#pragma once
#include "facegen/lasterror.hpp"

class FutErrorC {
public:
    FutErrorC();
    FutErrorCodeE code;  // 0x0
    char txt[256];  // 0x4
};
