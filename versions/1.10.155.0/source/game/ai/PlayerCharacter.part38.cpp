#include "f4_common.h"
#include "BSTArray.h"
#include <float.h>
#include <math.h>
#include <intrin.h>
#include <stdint.h>
#include "Setting.h"
#include "BSFixedString.h"
#include <xmmintrin.h>
#include "BSSpinLock.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <type_traits>
#include "Actor.h"
#include "NiPoint3A.h"

// @f4 0x140eb1cc0
// PlayerCharacter::ModStealWarning   playercharacter.cpp:10890
namespace f4m_140eb1cd0 {
extern float DAT_142c4b1f0;
extern float DAT_143719450;

void PlayerCharacter_ModStealWarning(void *object) {
  char *bytes = static_cast<char *>(object);
  float limit = DAT_142c4b1f0;
  ++*reinterpret_cast<uint32_t *>(bytes + 0xa08);
  if (limit == *reinterpret_cast<const float *>(bytes + 0xa0c)) {
    *reinterpret_cast<float *>(bytes + 0xa0c) = DAT_143719450;
  }
}
}   // namespace f4m_140eb1cd0

// @f4 0x140eb1cf0
// PlayerCharacter::ModPickPocketWarning   playercharacter.cpp:10898
namespace f4m_140eb1d00 {
extern float DAT_142c4b1f0;
extern float DAT_143719450;

float PlayerCharacter_ModPickPocketWarning(uint64_t arg1)
{
    const float value1 = DAT_142c4b1f0;
    *reinterpret_cast<uint32_t*>(arg1 + 0xa10) = (*reinterpret_cast<const uint32_t*>(arg1 + 0xa10) + 1);
    const float value141 = *reinterpret_cast<const float*>(arg1 + 0xa14);
    if (value1 != value141) {
        return value1;
    } else {
        const float value231 = DAT_143719450;
        *reinterpret_cast<float*>(arg1 + 0xa14) = value231;
        return value231;
    }
}
}   // namespace f4m_140eb1d00

// @f4 0x140eb1d20
// PlayerCharacter::QWarnToLeave   playercharacter.cpp:10905
namespace f4m_140eb1d30 {
extern "C" {
    extern float AITimer_fTimer;
}

struct Target_140eb1d30 {
    uint8_t unk00[0xa18];
    float value;
};

extern "C" bool PlayerCharacter_QWarnToLeave(Target_140eb1d30* self)
{
    float val = self->value;
    float sub = AITimer_fTimer;
    val -= sub;
    if (!(val <= 0.0f))
    {
        return false;
    }
    return true;
}
}   // namespace f4m_140eb1d30

// @f4 0x140eb33c0
// PlayerCharacter::GetTimerforAction   playercharacter.cpp:10701
namespace f4m_140eb33d0 {
extern float DAT_142c4b1f0;

struct FUN_140eb33d0_Entry
{
    float value;
    float unk04[2];
};

// Reasoned: the indexed value (12-byte entries at 0xa64), or the default when negative.
struct FUN_140eb33d0_Object
{
    float PlayerCharacter_GetTimerforAction(int32_t index) const;

    uint8_t             unk00[0xa64];
    FUN_140eb33d0_Entry entries[1]; // 0xa64
};

float FUN_140eb33d0_Object::PlayerCharacter_GetTimerforAction(int32_t index) const
{
    float v = entries[index].value;
    if (v < 0.0f)
        return DAT_142c4b1f0;
    return v;
}
}   // namespace f4m_140eb33d0

// @f4 0x140eb3840
// PlayerCharacter::UpdateLowHealthIMod   playercharacter.cpp:12034
namespace f4m_140eb3850 {
extern uint8_t DAT_143796168;
extern float DAT_14372a770;
extern bool DAT_145ac7bb7;
extern float DAT_142c4b1f0;
extern float DAT_143795a00;

bool PlayerCharacter_UpdateLowHealthIMod(void* object, float value)
{
    bool enabled = DAT_143796168 != 0 && value <= DAT_14372a770;
    if (enabled != DAT_145ac7bb7)
    {
        DAT_145ac7bb7 = enabled;
        if (enabled)
            DAT_143795a00 = DAT_142c4b1f0;
    }
    return enabled;
}
}   // namespace f4m_140eb3850

// @f4 0x140eb91d0
// PlayerCharacter::UpdateDialogueMenuFOV   playercharacter.cpp:15548
namespace f4m_140eb91e0 {
class BGSScene {
public:
  float GetMaxDialogueFOV(float &afChangeRate);
};

class PlayerCamera {
public:
  char pad0[0x168];
  float worldFOV;
  bool QFirstPerson() const { return QCameraEquals(0); }

private:
  bool QCameraEquals(unsigned int auiState) const;
};

class MenuTopicManager {
public:
  char pad0[0x51];
  bool bShutMenu;
};

class PlayerCharacter {
public:
  virtual void Slot00();
  virtual void Slot01();
  virtual void Slot02();
  virtual void Slot03();
  virtual void Slot04();
  virtual void Slot05();
  virtual void Slot06();
  virtual void Slot07();
  virtual void Slot08();
  virtual void Slot09();
  virtual void Slot0A();
  virtual void Slot0B();
  virtual void Slot0C();
  virtual void Slot0D();
  virtual void Slot0E();
  virtual void Slot0F();
  virtual void Slot10();
  virtual void Slot11();
  virtual void Slot12();
  virtual void Slot13();
  virtual void Slot14();
  virtual void Slot15();
  virtual void Slot16();
  virtual void Slot17();
  virtual void Slot18();
  virtual void Slot19();
  virtual void Slot1A();
  virtual void Slot1B();
  virtual void Slot1C();
  virtual void Slot1D();
  virtual void Slot1E();
  virtual void Slot1F();
  virtual void Slot20();
  virtual void Slot21();
  virtual void Slot22();
  virtual void Slot23();
  virtual void Slot24();
  virtual void Slot25();
  virtual void Slot26();
  virtual void Slot27();
  virtual void Slot28();
  virtual void Slot29();
  virtual void Slot2A();
  virtual void Slot2B();
  virtual void Slot2C();
  virtual void Slot2D();
  virtual void Slot2E();
  virtual void Slot2F();
  virtual void Slot30();
  virtual void Slot31();
  virtual void Slot32();
  virtual void Slot33();
  virtual void Slot34();
  virtual void Slot35();
  virtual void Slot36();
  virtual void Slot37();
  virtual void Slot38();
  virtual void Slot39();
  virtual void Slot3A();
  virtual void Slot3B();
  virtual void Slot3C();
  virtual void Slot3D();
  virtual void Slot3E();
  virtual void Slot3F();
  virtual void Slot40();
  virtual void Slot41();
  virtual void Slot42();
  virtual void Slot43();
  virtual void Slot44();
  virtual void Slot45();
  virtual void Slot46();
  virtual void Slot47();
  virtual void Slot48();
  virtual void Slot49();
  virtual void Slot4A();
  virtual void Slot4B();
  virtual void Slot4C();
  virtual void Slot4D();
  virtual void Slot4E();
  virtual void Slot4F();
  virtual void Slot50();
  virtual void Slot51();
  virtual void Slot52();
  virtual void Slot53();
  virtual void Slot54();
  virtual void Slot55();
  virtual void Slot56();
  virtual void Slot57();
  virtual void Slot58();
  virtual void Slot59();
  virtual void Slot5A();
  virtual void Slot5B();
  virtual BGSScene *GetCurrentScene();
  bool UpdateDialogueMenuFOV(bool abClose);
  char pad8[0xcdc - 8];
  float fDialogueFOVChangeRate;
};

extern PlayerCharacter *pPlayer;
extern PlayerCamera *DAT_1458ceb28;
extern MenuTopicManager *DAT_1458ceb30;
extern SettingT<GameSettingCollection> fDialogueMenuFOV;
extern SettingT<GameSettingCollection> fDialogueChangeRateFOV;
extern SettingT<INISettingCollection> BSSceneGraph_fDefaultWorldFOV, BSSceneGraph_fDefault1stPersonFOV;

// src: PC_PDB_2019 0x140eb91e0
bool PlayerCharacter::UpdateDialogueMenuFOV(bool abClose) {
  float frate = 0.0f;
  float targetFOV = fDialogueMenuFOV.uValue.f;
  float sceneFOV = pPlayer->GetCurrentScene()
                       ? pPlayer->GetCurrentScene()->GetMaxDialogueFOV(frate)
                       : 0.0f;
  float defaultFOV = BSSceneGraph_fDefaultWorldFOV.uValue.f;
  if (DAT_1458ceb28->QFirstPerson())
    defaultFOV = BSSceneGraph_fDefault1stPersonFOV.uValue.f;
  if (sceneFOV != 0.0f) {
    targetFOV = sceneFOV;
    if (frate > 0.0f)
      fDialogueFOVChangeRate = frate;
  }
  float fov = DAT_1458ceb28->worldFOV;
  if (!abClose) {
    if (fov != targetFOV) {
      if (fov < targetFOV) {
        fov += fDialogueFOVChangeRate;
        if (fov > targetFOV)
          fov = targetFOV;
      } else {
        fov -= fDialogueFOVChangeRate;
        if (fov < targetFOV)
          fov = targetFOV;
      }
      DAT_1458ceb28->worldFOV = fov;
      return false;
    }
  } else {
    if (fov != defaultFOV) {
      if (fov < defaultFOV) {
        fov += fDialogueFOVChangeRate;
        if (fov > defaultFOV)
          fov = defaultFOV;
      } else {
        fov -= fDialogueFOVChangeRate;
        if (fov < defaultFOV)
          fov = defaultFOV;
      }
      DAT_1458ceb28->worldFOV = fov;
      return false;
    }
    fDialogueFOVChangeRate = fDialogueChangeRateFOV.uValue.f;
    DAT_1458ceb30->bShutMenu = true;
  }
  return true;
}
}   // namespace f4m_140eb91e0

// @f4 0x140eba300
// PlayerCharacter::SetVATSCriticalCharge   playercharacter.cpp:16450
namespace f4m_140eba310 {
// src: PC_PDB_2019 0x140eba310

extern float DAT_14372fae8;

class PlayerCharacter
{
public:
	char pad[0xd48];
	float VATSCriticalCharge;

	void SetVATSCriticalCharge(float afCharge);
};

void PlayerCharacter::SetVATSCriticalCharge(float afCharge)
{
	float fMaxCharge = DAT_14372fae8;

	if (afCharge > fMaxCharge)
	{
		afCharge = fMaxCharge;
	}
	else if (afCharge < 0.0f)
	{
		afCharge = 0.0f;
	}

	VATSCriticalCharge = afCharge;
}
}   // namespace f4m_140eba310

// @f4 0x140eba420
// PlayerCharacter::LockOutOfTerminal   playercharacter.cpp:16620
namespace f4m_140eba430 {
extern "C" {
extern int DAT_143796258;
extern void* DAT_1458d0ac0;
extern float DAT_142d458b8;

void BGSEntryPoint_HandleEntryPoint(int index, void* entity, float* value);
float Calendar_GetTimeScale(void* global);
float Calendar_GetHoursPassedExact(void* global);
void BSTArray_Add(void* out, uint32_t* value, float amount);
}

struct Entity_140eba430
{
    uint8_t unk00[0xdb0];
    uint32_t unkdb0;
};

void PlayerCharacter_LockOutOfTerminal(Entity_140eba430* entity, uint32_t* input)
{
    float raw = (float)DAT_143796258;
    float limit = raw < 0.0f ? 0.0f : raw;

    BGSEntryPoint_HandleEntryPoint(0x7f, entity, &limit);

    void* global = DAT_1458d0ac0;
    uint32_t value = *input;
    float scaled = Calendar_GetTimeScale(global) * limit * DAT_142d458b8;
    float result = Calendar_GetHoursPassedExact(global) + scaled;
    BSTArray_Add(&entity->unkdb0, &value, result);
}
}   // namespace f4m_140eba430

// @f4 0x140ec71d0
// `anonymous namespace'::ChangeColorSaturation   playercharacter.cpp:15945
namespace f4m_140ec71e0 {
struct NiColor {
    float r, g, b;
};

extern "C" void ChangeColorSaturation_f(NiColor* self, float sat) {
    float g = self->g;
    float r = self->r;
    float b = self->b;
    float lum = sqrtf(g * g * 0.89f + r * r * 0.75f + b * b * 0.8f);
    self->r = (r - lum) * sat + lum;
    self->g = (g - lum) * sat + lum;
    self->b = (b - lum) * sat + lum;
}
}   // namespace f4m_140ec71e0
