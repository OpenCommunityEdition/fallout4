#pragma once
#include "bscore/bsstaticarray.h"

class BSThreadStages : private BSStaticArray<void *> {
    BSThreadStages();
public:
    BSThreadStages(unsigned int auiCount);
    ~BSThreadStages();
    void Reset();
    void Signal(unsigned int auiIndex);
    bool Test(unsigned int auiIndex) const;
    void Wait(unsigned int auiIndex) const;
};
