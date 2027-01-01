#pragma once
#include "gamebryo/corelibs/nimain/nitlargearray.h"

class NiFormArray;
class TESForm;

class NiFormArray : public NiTLargePrimitiveArray<TESForm *> {
public:
    void InsertFormAt(unsigned int aiIndex, TESForm * apForm);
    void InsertArrayAt(unsigned int aiIndex, NiFormArray * apArray);
    unsigned int GetIndexForForm(TESForm * apForm) const;
    TESForm * GetFormAt(unsigned int aiIndex) const;
};
