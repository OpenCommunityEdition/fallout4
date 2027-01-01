#pragma once
#include "gamebryo/corelibs/nimain/nicloningprocess.h"

class BSCloningProcess : public NiCloningProcess {
public:
    BSCloningProcess(float afScale) { SetScale(afScale); }
};
