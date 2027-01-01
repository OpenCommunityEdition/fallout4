#pragma once
#include "bscore/bsstring.h"

class TESFile;
struct SCRIPT_LOCAL;
struct ScriptVariable;
template <class T, int U> class DynamicMemoryManagementPol;

struct SCRIPT_LOCAL {
    SCRIPT_LOCAL(SCRIPT_LOCAL * apCopy);
    SCRIPT_LOCAL();
    unsigned int uiID;  // 0x0
    float fValue;  // 0x4
    bool bIsInteger;  // 0x8
};

struct ScriptVariable {
    ScriptVariable(ScriptVariable * apCopy);
    ScriptVariable();
    bool Compare(ScriptVariable * apCompare);
    void Load(TESFile * apFile);
    SCRIPT_LOCAL data;  // 0x0
    BSStringT<char, -1, DynamicMemoryManagementPol> cName;  // 0x10
};
