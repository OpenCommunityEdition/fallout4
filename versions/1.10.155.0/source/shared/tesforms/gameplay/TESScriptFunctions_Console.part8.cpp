#include "f4_common.h"


// @f4 0x140529690
// Script::ForceOutOfMemory   tesscriptfunctions_console.cpp:16080
namespace f4m_1405296a0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class Script {
public:
    static bool ForceOutOfMemory(SCRIPT_PARAMETER const* apParameters, char const* apCompiledParams,
                                 TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
                                 Script* apScript, ScriptLocals* apScriptLocals,
                                 float& afReturnValue, unsigned int& auiOffset);
};

// src: PC_PDB_2019 0x1405296a0
bool Script::ForceOutOfMemory(SCRIPT_PARAMETER const* apParameters, char const* apCompiledParams,
                              TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
                              Script* apScript, ScriptLocals* apScriptLocals,
                              float& afReturnValue, unsigned int& auiOffset) {
    return true;
}
}   // namespace f4m_1405296a0
