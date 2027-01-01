#pragma once
#include "shared/formcomponents/tesmodel.h"

class TESModelRDT : public TESModel {
public:
    static unsigned int GetComponentType();
    static const unsigned int uiComponentType = 'DRMC';
};
