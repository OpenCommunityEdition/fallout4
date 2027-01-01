#include "f4_common.h"
#include <DirectXMath.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <stddef.h>
#include <intrin.h>

// @f4 0x14013f3e0
// BGSEquipType::InitComponent   bgsequiptype.cpp:71
namespace f4m_14013f3f0 {
extern "C" void* TESForm_GetFile(void* self, int index);
extern "C" void TESForm_AddCompileIndex(uint32_t* index, void* file);
extern "C" void* TESForm_GetFormByNumericID(uint32_t index);

struct Cls_14013f3f0 {
    uint8_t unk00[8];
    void* unk08;
};

extern "C" void BGSEquipType_InitComponent(Cls_14013f3f0* self, void* arg)
{
    if (self->unk08 == nullptr || arg == nullptr) {
        return;
    }
    uint32_t index = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 8);
    void* file = TESForm_GetFile(arg, -1);
    TESForm_AddCompileIndex(&index, file);
    void* result = TESForm_GetFormByNumericID(index);
    if (result != nullptr && *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(result) + 0x1a) == 0x7c) {
        self->unk08 = result;
        return;
    }
    self->unk08 = nullptr;
}
}   // namespace f4m_14013f3f0

// @f4 0x14013f4b0
// BGSEquipType::GetFormAsEquipType   bgsequiptype.cpp:131
namespace f4m_14013f4c0 {
struct Form_14013f4c0 {
    char unk00[0x1a];
    unsigned char formType;
};

extern "C" {
    bool TESFormUtils_IsSpellForm(Form_14013f4c0* f);
}

// src: PC_PDB_2019 0x14013f4c0
void* fn_14013f4c0(Form_14013f4c0* f) {
    void* res = 0;
    if (f) {
        switch (f->formType) {
        case 0x30:
            res = (char*)f + 0x148;
            break;
        case 0x21:
            res = (char*)f + 0x130;
            break;
        case 0x2b:
            res = (char*)f + 0xf0;
            break;
        case 0x1d:
            res = (char*)f + 0x1d0;
            break;
        case 0x22:
            res = (char*)f + 0x100;
            break;
        case 0x7b:
            res = (char*)f + 0x40;
            break;
        default:
            if (TESFormUtils_IsSpellForm(f)) {
                res = (char*)f + 0xd0;
            }
            break;
        }
    }
    return res;
}
}   // namespace f4m_14013f4c0

// @f4 0x14013f700
// BGSEquipType::GetEquipSlotIndex   bgsequiptype.cpp:237
namespace f4m_14013f710 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint64_t BGSEquipType_GetFormAsEquipType(uint64_t);
extern uint64_t BGSEquipSlot_GetBaseSlotIndex(uint64_t, uint64_t);

uint64_t BGSEquipType_GetEquipSlotIndex(uint64_t *argument1,int64_t argument2)
{
  int64_t *value1;
  int64_t value2;
  uint64_t value3;

  value3 = argument1[1];
  value1 = (int64_t *)BGSEquipType_GetFormAsEquipType((uint64_t)(*argument1));
  if (value1 != (int64_t *)0x0) {
    value2 = ((Callback2R)(*(uint64_t *)(*value1 + 0x38)))((uint64_t)(value1), (uint64_t)(value3));
    if ((value2 != 0) && (value2 != argument2)) {
      value3 = BGSEquipSlot_GetBaseSlotIndex((uint64_t)(value2), (uint64_t)(argument2));
      return value3;
    }
  }
  return 0;
}
}   // namespace f4m_14013f710

// @f4 0x14013f760
// BGSEquipType::GetEquipTypeID   bgsequiptype.cpp:246
namespace f4m_14013f770 {
class BaseFormComponent_13f770
{
public:
    virtual ~BaseFormComponent_13f770();
};

enum ENUM_FORM_ID
{
    FORM_ID_ARMO = 0x1D,
    FORM_ID_LIGH = 0x22,
    FORM_ID_WEAP = 0x2B
};

class TESForm : public BaseFormComponent_13f770
{
public:
    ENUM_FORM_ID GetFormType() const { return (ENUM_FORM_ID)cFormType; }

    uint64_t sourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class TESObjectWEAP : public TESForm
{
public:
    uint8_t pad20[0x2cf - 0x20];
    int8_t eWeaponType;
};

class BGSEquipSlot;

class BGSEquipType : public BaseFormComponent_13f770
{
public:
    static BGSEquipType* GetFormAsEquipType(TESForm* apForm);
    static short GetEquipTypeID(TESForm* apForm);

    BGSEquipSlot* pEquipSlot;
};

namespace TESFormUtils
{
    bool IsSpellForm(TESForm* apForm);
}

// src: PC_PDB_2019 0x14013f770
short BGSEquipType::GetEquipTypeID(TESForm* apForm)
{
    short result = 0;
    BGSEquipType* equipType = GetFormAsEquipType(apForm);
    if (apForm && equipType)
    {
        switch (apForm->GetFormType())
        {
        case FORM_ID_WEAP:
            result = ((TESObjectWEAP*)apForm)->eWeaponType;
            break;
        case FORM_ID_ARMO:
            result = 25;
            break;
        case FORM_ID_LIGH:
            result = 26;
            break;
        default:
            if (TESFormUtils::IsSpellForm(apForm))
            {
                result = 24;
            }
            break;
        }
    }
    return result;
}
}   // namespace f4m_14013f770
