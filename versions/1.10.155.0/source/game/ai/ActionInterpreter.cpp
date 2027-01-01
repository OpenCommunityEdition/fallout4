#include "f4_common.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "TESObjectREFR.h"
#include "TESForm.h"

// @f4 0x140d6d810
// ActionInterpreter::InterpretAction   actioninterpreter.cpp:22
namespace f4m_140d6d820 {
char* BSFixedString_QString(char*);
char* TESIdleManager_GetIdleToPlay(char*, char*);
extern char* DAT_1458d0aa0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool ActionInterpreter_InterpretAction(char* arg0)
{
    char* result1 = BSFixedString_QString((arg0 + 0x28));
    if (result1 != 0) {
        uint8_t value2 = *reinterpret_cast<uint8_t*>(result1);
        if (value2 != 0) {
            return true;
        }
        char* value3 = DAT_1458d0aa0;
        char* result4 = TESIdleManager_GetIdleToPlay(value3, arg0);
        bool value5 = result4 != 0;
        if (value5 == 0) {
            *reinterpret_cast<uint32_t*>((arg0 + 0x38)) = 0xFFFFFFFF;
        }
        return value5;
    }
    char* value6 = DAT_1458d0aa0;
    char* result7 = TESIdleManager_GetIdleToPlay(value6, arg0);
    bool value8 = result7 != 0;
    if (value8 == 0) {
        *reinterpret_cast<uint32_t*>((arg0 + 0x38)) = 0xFFFFFFFF;
    }
    return value8;
}
}   // namespace f4m_140d6d820
