#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include <memory>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <new>
#include <stdlib.h>
#include "BSScrapArray.h"
#include <functional>
#include "BSSpinLock.h"
#include <utility>
#include <cstdint>
#include <stdarg.h>
#include <string.h>
#include <stdio.h>

// @f4 0x141359250
// GameScript::LogFormError   bgsgamescriptutils.cpp:476
namespace f4m_141359260 {
extern "C" void GameScript_LogFormError(void* self, void* a, void* b, uint32_t c, uint32_t d);
extern "C" void GameScript_LogFormError_2(void* a, uint16_t b, void* c, void* d, uint32_t e, uint32_t f);

struct Obj_141359260 {
    void* unk00;
    void* unk08;
    uint16_t unk10;
};

extern "C" void GameScript_LogFormError_3(Obj_141359260* self, void* a, void* b, uint32_t c, uint32_t d)
{
    void* p = self->unk00;
    if (p != nullptr) {
        GameScript_LogFormError(p, a, b, c, d);
        return;
    }
    GameScript_LogFormError_2(self->unk08, self->unk10, a, b, c, d);
}
}   // namespace f4m_141359260

// @f4 0x1413592a0
// GameScript::LogFormError   bgsgamescriptutils.cpp:491
namespace f4m_1413592b0 {
class TESForm;
class TESObjectREFR;

namespace BSScript {
class IVirtualMachine;
namespace ErrorLogger {
enum Severity { kInfo, kWarning, kError, kFatal };
}
}

namespace GameScript {

class FormOrInventoryObj
{
public:
    TESForm* GetForm() const;
    TESObjectREFR* GetContainer() const;
    uint16_t GetUniqueID() const;

    TESForm* pFormOrContainer;
    uint16_t usUniqueID;
};

void LogFormError(const TESForm* aForm, const char* asError, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);
void LogFormError(const TESForm* aForm, uint16_t aUniqueID, const char* asError, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);

// src: PC_PDB_2019 0x1413592b0
void LogFormError(const FormOrInventoryObj& aObj, const char* asError, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity)
{
    TESForm* form = aObj.GetForm();
    if (form)
        LogFormError(form, asError, apVM, auiStackID, aeSeverity);
    else
        LogFormError((const TESForm*)aObj.GetContainer(), aObj.GetUniqueID(), asError, apVM, auiStackID, aeSeverity);
}

}
}   // namespace f4m_1413592b0

// @f4 0x141359460
// GameScript::WriteFormIDToSave   bgsgamescriptutils.cpp:547
namespace f4m_141359470 {
struct Result
{
    uint8_t unknown000;
    uint8_t unknown001;
    uint8_t unknown002;
};

class Object
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual int unknown028(int kind, Result* result);
};

void BGSNumericIDIndex_SetNumericID(Result* result);

bool GameScript_WriteFormIDToSave(Object* object)
{
    Result result = {0, 0, 0};
    BGSNumericIDIndex_SetNumericID(&result);
    return object->unknown028(3, &result) == 0;
}
}   // namespace f4m_141359470
