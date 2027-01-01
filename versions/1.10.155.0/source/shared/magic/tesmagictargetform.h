#pragma once
#include "shared/formcomponents/tesform.h"

class TESForm;

class TESMagicTargetForm {
public:
    static bool CanBeMagicTarget(TESForm *apForm) { return dynamic_cast<TESMagicTargetForm *>(apForm) != 0; }
};
