#pragma once
#include "shared/formcomponents/tesmodel.h"

class TESModelPSA : public TESModel {
public:
    static unsigned int GetComponentType();
    static const unsigned int uiComponentType = 'MPMC';
};
