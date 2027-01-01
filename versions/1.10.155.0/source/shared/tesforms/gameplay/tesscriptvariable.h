#pragma once
#include "bscore/bsstring.h"

class TESFile;
struct SCRIPT_LOCAL;
struct ScriptVariable;
template <class T, int U> class DynamicMemoryManagementPol;

struct SCRIPT_LOCAL {
    SCRIPT_LOCAL(SCRIPT_LOCAL *apCopy) {
        bIsInteger = apCopy->bIsInteger;
        uiID = apCopy->uiID;
        fValue = apCopy->fValue;
    }
    SCRIPT_LOCAL() : uiID(0), fValue(0.0f), bIsInteger(false) {}
    unsigned int uiID;
    float fValue;
    bool bIsInteger;
};

struct ScriptVariable {
    ScriptVariable(ScriptVariable *apCopy);
    ScriptVariable();
    bool Compare(ScriptVariable *apCompare);
    void Load(TESFile *apFile);
    SCRIPT_LOCAL data;
    BSStringT<char, -1, DynamicMemoryManagementPol> cName;
};
