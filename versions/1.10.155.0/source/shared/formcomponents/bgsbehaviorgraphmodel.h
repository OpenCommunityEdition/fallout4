#pragma once
#include "shared/formcomponents/tesmodel.h"

class BGSBehaviorGraphModel : public TESModel {
public:
    static unsigned int GetComponentType();
    virtual void SetModel(const char *apModel);
    static const unsigned int uiComponentType = 'MGBC';
};
