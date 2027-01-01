#include "f4_common.h"
#include "Setting.h"
#include "TESForm.h"
#include <intrin.h>
#include <math.h>

// @f4 0x14065c070
// AiFormulas::RandomHour   aiformulas.cpp:806
namespace f4m_14065c080 {
extern "C" float BSRandom_Float(float, float);
extern "C" float DAT_142cb8f90;

extern "C" float AiFormulas_RandomHour(float a, float b)
{
    if (a > b) {
        b += DAT_142cb8f90;
    }
    float r = BSRandom_Float(a, b);
    float orig = r;
    float t = r - DAT_142cb8f90;
    if (t < 0.0f) {
        t = orig;
    }
    return t;
}
}   // namespace f4m_14065c080

// @f4 0x14065c2f0
// AiFormulas::CalculateDetectionEventFormula   aiformulas.cpp:1094
namespace f4m_14065c300 {
extern "C" float powf(float, float);
extern SettingT<GameSettingCollection> fSneakPerceptionSkillMin;
extern SettingT<GameSettingCollection> fSneakPerceptionSkillMax;
extern SettingT<GameSettingCollection> fSneakAlertMod;
extern SettingT<GameSettingCollection> fSneakSleepMod;
extern SettingT<GameSettingCollection> fSneakCombatMod;
extern SettingT<GameSettingCollection> fSneakExteriorDistanceMult;
extern SettingT<GameSettingCollection> fDetectEventMaxDistanceMult;
extern SettingT<GameSettingCollection> fSneakMaxDistance;
extern SettingT<GameSettingCollection> fSneakDistanceAttenuationExponent;
extern SettingT<GameSettingCollection> fSneakSoundBaseValue;
extern SettingT<GameSettingCollection> fSneakActionMult;
extern SettingT<GameSettingCollection> fSneakSoundLosMult;
extern SettingT<GameSettingCollection> fSneakSoundsMult;
extern SettingT<GameSettingCollection> fSneakVisualBaseValue;
extern SettingT<GameSettingCollection> fSneakLightExteriorMult;
extern SettingT<GameSettingCollection> fSneakLightMult;
extern SettingT<GameSettingCollection> fDetectionSneakLightMod;
extern SettingT<GameSettingCollection> fSneakSkillMult;
struct DetectionFormulaData {
  int eLOSLocation;
  float fTimeStamp;
  int iAmbush;
  int iTargetRaceSize;
  int iTargetActionSound;
  float fLightLevel;
  float fModifiedLightLevel;
  float fVisualDetectionDistance;
  float fSoundDetectionDistance;
  float fPerception;
  float fBasePerception;
  float fBlindness;
  float fDeafness;
  float fTargetDistance;
  float fTargetAngle;
  float fTargetVerticalAngle;
  float fTargetAgility;
  float fTargetSneakSkill;
  float fTargetBaseStealth;
  float fTargetEquippedWeight;
  float fTargetMovementNoiseMult;
  float fTargetStealth;
  float fTargetVisibility;
  float fVisualDetectionLevel;
  float fSoundDetectionLevel;
  bool bLOS;
  bool b360LOS;
  bool bExterior;
  bool bAlert;
  bool bSleeping;
  bool bNightEye;
  bool bTargetMoving;
  bool bTargetRunning;
  bool bTargetSneaking;
  bool bTargetInvisible;
  bool bTargetInCover;
  bool bTargetObserved;
  bool bCombatTarget;
  bool bFlying;
};
class AiFormulas {
public:
  static void CalculateDetectionEventFormula(DetectionFormulaData &arDetectionData);
};
inline float attenuation(float limit, float distance) {
  float factor = (limit - distance) / limit;
  return powf(factor > 0 ? factor : 0,
              fSneakDistanceAttenuationExponent.uValue.f);
}
inline float interpolate(float minimum, float maximum, float fraction) {
  return minimum + (maximum - minimum) * fraction;
}
// src: PC_PDB_2019 0x14065c300
void AiFormulas::CalculateDetectionEventFormula(DetectionFormulaData &arDetectionData) {
  DetectionFormulaData &detection = arDetectionData;
  detection.fBasePerception = interpolate(fSneakPerceptionSkillMin.uValue.f,
                                          fSneakPerceptionSkillMax.uValue.f,
                                          detection.fPerception * 0.1f);
  float alert = detection.bAlert ? fSneakAlertMod.uValue.f : 0;
  float sleep = detection.bSleeping ? fSneakSleepMod.uValue.f : 0;
  float combat = detection.bAlert && !detection.bCombatTarget
                     ? fSneakCombatMod.uValue.f
                     : 0;
  float perception = (1.0f + alert + sleep + combat) * detection.fBasePerception;
  float exterior = detection.bExterior ? fSneakExteriorDistanceMult.uValue.f : 1.0f;
  float range = detection.fSoundDetectionDistance * fDetectEventMaxDistanceMult.uValue.f;
  range = range < fSneakMaxDistance.uValue.f ? range : fSneakMaxDistance.uValue.f;
  float distance = attenuation(range * exterior, detection.fTargetDistance);
  float action = detection.iTargetActionSound * fSneakActionMult.uValue.f;
  detection.fSoundDetectionLevel = fSneakSoundBaseValue.uValue.f;
  if (detection.fDeafness < 100.0f) {
    float hearing = (100.0f - detection.fDeafness) / 100.0f;
    float los = detection.b360LOS ? 1.0f : fSneakSoundLosMult.uValue.f;
    float sound = los * distance * fSneakSoundsMult.uValue.f * action * hearing;
    detection.fSoundDetectionLevel += sound > 0 ? sound : 0;
  }
  detection.fVisualDetectionLevel = fSneakVisualBaseValue.uValue.f;
  if (detection.bLOS && !detection.bSleeping) {
    float lightMult = detection.bExterior ? fSneakLightExteriorMult.uValue.f
                                          : fSneakLightMult.uValue.f;
    float visibility = detection.fModifiedLightLevel * lightMult + fDetectionSneakLightMod.uValue.f;
    float vision = (100.0f - detection.fBlindness) / 100.0f;
    detection.fVisualDetectionLevel +=
        distance * perception * fSneakSkillMult.uValue.f +
        distance * visibility * vision;
  }
}
}   // namespace f4m_14065c300

// @f4 0x14065c4f0
// AiFormulas::CalculateDetectionFormula   aiformulas.cpp:1134
namespace f4m_14065c500 {
extern "C" float powf(float, float);
extern SettingT<GameSettingCollection> fSneakAmbushTargetMod;
extern SettingT<GameSettingCollection> fSneakSkillMovementMult;
extern SettingT<GameSettingCollection> fSneakVisualMinDistanceMin;
extern SettingT<GameSettingCollection> fSneakVisualMinDistanceMax;
extern SettingT<GameSettingCollection> fSneakVisualMinAngle;
extern SettingT<GameSettingCollection> fSneakVisualMinValue;
extern SettingT<GameSettingCollection> fSneakAgilitySkillMin;
extern SettingT<GameSettingCollection> fSneakAgilitySkillMax;
extern SettingT<GameSettingCollection> fSneakVisualBaseValue;
extern SettingT<GameSettingCollection> fSneakSoundBaseValue;
extern SettingT<GameSettingCollection> fSneakEquippedWeightBase;
extern SettingT<GameSettingCollection> fSneakEquippedWeightMult;
extern SettingT<GameSettingCollection> fSneakSkillMult;
extern SettingT<GameSettingCollection> fSneakSoundLosMult;
extern SettingT<GameSettingCollection> fSneakRunningMult;
extern SettingT<GameSettingCollection> fSneakLightMult;
extern SettingT<GameSettingCollection> fSneakLightExteriorMult;
extern SettingT<GameSettingCollection> fSneakSoundsMult;
extern SettingT<GameSettingCollection> iLightLevelMax;
extern SettingT<GameSettingCollection> fSneakActionMult;
extern SettingT<GameSettingCollection> fDetectionSneakLightMod;
extern SettingT<GameSettingCollection> fSneakLightMoveMult;
extern SettingT<GameSettingCollection> fSneakLightRunMult;
extern SettingT<GameSettingCollection> fSneakSleepMod;
extern SettingT<GameSettingCollection> fSneakAlertMod;
extern SettingT<GameSettingCollection> fSneakPerceptionSkillMin;
extern SettingT<GameSettingCollection> fSneakPerceptionSkillMax;
extern SettingT<GameSettingCollection> fSneakDistanceAttenuationExponent;
extern SettingT<GameSettingCollection> fSneakStealthBoyMult;
extern SettingT<GameSettingCollection> fSneakSleepBonus;
extern SettingT<GameSettingCollection> fSneakLargeActorDistanceMult;
extern SettingT<GameSettingCollection> fSneakDetectionSizeSmall;
extern SettingT<GameSettingCollection> fSneakDetectionSizeNormal;
extern SettingT<GameSettingCollection> fSneakDetectionSizeLarge;
extern SettingT<GameSettingCollection> fSneakDetectionSizeVeryLarge;
extern SettingT<GameSettingCollection> fSneakCombatMod;
struct DetectionFormulaData {
  int eLOSLocation;
  float fTimeStamp;
  int iAmbush;
  int iTargetRaceSize;
  int iTargetActionSound;
  float fLightLevel;
  float fModifiedLightLevel;
  float fVisualDetectionDistance;
  float fSoundDetectionDistance;
  float fPerception;
  float fBasePerception;
  float fBlindness;
  float fDeafness;
  float fTargetDistance;
  float fTargetAngle;
  float fTargetVerticalAngle;
  float fTargetAgility;
  float fTargetSneakSkill;
  float fTargetBaseStealth;
  float fTargetEquippedWeight;
  float fTargetMovementNoiseMult;
  float fTargetStealth;
  float fTargetVisibility;
  float fVisualDetectionLevel;
  float fSoundDetectionLevel;
  bool bLOS;
  bool b360LOS;
  bool bExterior;
  bool bAlert;
  bool bSleeping;
  bool bNightEye;
  bool bTargetMoving;
  bool bTargetRunning;
  bool bTargetSneaking;
  bool bTargetInvisible;
  bool bTargetInCover;
  bool bTargetObserved;
  bool bCombatTarget;
  bool bFlying;
};
class Actor : public TESForm {};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
class BGSObjectInstance {
public:
  TESForm *object;
  TBO_InstanceData *instanceData;
  BGSObjectInstance(TESForm *, TBO_InstanceData *) throw();
  ~BGSObjectInstance() {
    TBO_InstanceData *p = instanceData;
    if (p && !_InterlockedDecrement(&p->refCount))
      delete p;
  }
};
class BGSEntryPoint {
public:
  enum ENTRY_POINT : int;
  static bool HandleEntryPoint(ENTRY_POINT, Actor *, ...) throw();
};
extern float DEG_1;
class AiFormulas {
public:
  static void CalculateDetectionFormula(Actor &, Actor &,
                                        DetectionFormulaData &);
};
inline float attenuation(float limit, float distance) {
  float factor = (limit - distance) / limit;
  return powf(factor > 0 ? factor : 0,
              fSneakDistanceAttenuationExponent.uValue.f);
}
inline float interpolate(float minimum, float maximum, float fraction) {
  return minimum + (maximum - minimum) * fraction;
}
// src: PC_PDB_2019 0x14065c500
void AiFormulas::CalculateDetectionFormula(
    Actor &arActor, Actor &arTarget, DetectionFormulaData &arDetectionData) {
  DetectionFormulaData &detection = arDetectionData;
  detection.fBasePerception = interpolate(fSneakPerceptionSkillMin.uValue.f,
                                          fSneakPerceptionSkillMax.uValue.f,
                                          detection.fPerception * 0.1f);
  float alert = detection.bAlert ? fSneakAlertMod.uValue.f : 0;
  float sleep = detection.bSleeping ? fSneakSleepMod.uValue.f : 0;
  float combat = detection.bAlert && !detection.bCombatTarget
                     ? fSneakCombatMod.uValue.f
                     : 0;
  float ambush = detection.iAmbush ? fSneakAmbushTargetMod.uValue.f : 0;
  float perception =
      (1.0f + alert + sleep + combat + ambush) * detection.fBasePerception;
  float stealth =
      detection.bTargetSneaking
          ? (fSneakAgilitySkillMax.uValue.f - fSneakAgilitySkillMin.uValue.f) *
                    detection.fTargetAgility * 0.1f +
                (fSneakAgilitySkillMin.uValue.f + detection.fTargetSneakSkill)
          : 0;
  detection.fTargetBaseStealth = stealth;
  detection.fSoundDetectionLevel = fSneakSoundBaseValue.uValue.f;
  if (detection.fDeafness < 100.0f) {
    float los = detection.b360LOS || detection.iAmbush == 1
                    ? 1.0f
                    : fSneakSoundLosMult.uValue.f;
    float distance = attenuation(detection.fSoundDetectionDistance,
                                 detection.fTargetDistance) *
                     los;
    float movement;
    if (detection.bTargetMoving) {
      float running = detection.bTargetRunning ? fSneakRunningMult.uValue.f : 1;
      float noise = detection.fTargetMovementNoiseMult < 0
                        ? 0
                        : detection.fTargetMovementNoiseMult;
      movement = (fSneakEquippedWeightBase.uValue.f +
                  fSneakEquippedWeightMult.uValue.f *
                      detection.fTargetEquippedWeight) *
                 noise * running;
    } else
      movement = 0;
    float action = detection.iTargetActionSound * fSneakActionMult.uValue.f;
    float hearing = (100.0f - detection.fDeafness) / 100.0f;
    float detected = distance * perception;
    float sound = ((1.0f + detection.iAmbush) * detected - stealth) *
                      fSneakSkillMovementMult.uValue.f +
                  movement;
    sound = sound > 0 ? sound : 0;
    float sleeping = detection.bSleeping ? fSneakSleepBonus.uValue.f : 0;
    float audible = sound + action;
    audible *= distance * fSneakSoundsMult.uValue.f;
    audible *= sleeping + 1;
    audible *= hearing;
    detection.fSoundDetectionLevel += audible;
  }
  detection.fVisualDetectionLevel = fSneakVisualBaseValue.uValue.f;
  if (detection.bLOS && !detection.bSleeping) {
    float distance = attenuation(detection.fVisualDetectionDistance,
                                 detection.fTargetDistance);
    float ftargetMovementOffset =
        (detection.bTargetMoving ? fSneakLightMoveMult.uValue.f : 0) +
        (detection.bTargetRunning ? fSneakLightRunMult.uValue.f : 0);
    BGSObjectInstance actorInstance(&arActor, 0);
    BGSEntryPoint::HandleEntryPoint(static_cast<BGSEntryPoint::ENTRY_POINT>(48),
                                    &arTarget, &actorInstance,
                                    &ftargetMovementOffset);
    float movement = 1.0f + ftargetMovementOffset;
    float lightMult = detection.bExterior ? fSneakLightExteriorMult.uValue.f
                                          : fSneakLightMult.uValue.f;
    float light = detection.fModifiedLightLevel;
    float visibility = light * lightMult + fDetectionSneakLightMod.uValue.f;
    float vision = (100.0f - detection.fBlindness) * 0.01f;
    float size = 1;
    switch (detection.iTargetRaceSize) {
    case 0:
      size = fSneakDetectionSizeSmall.uValue.f;
      break;
    case 1:
      size = fSneakDetectionSizeNormal.uValue.f;
      break;
    case 2:
      size = fSneakDetectionSizeLarge.uValue.f;
      break;
    case 3:
      size = fSneakDetectionSizeVeryLarge.uValue.f;
      break;
    }
    float sizeFactor = fSneakLargeActorDistanceMult.uValue.f * size;
    float invisible =
        detection.bTargetInvisible ? fSneakStealthBoyMult.uValue.f : 1;
    float sight =
        movement * distance * visibility * vision * invisible * sizeFactor;
    float maxLight = static_cast<float>(iLightLevelMax.uValue.i);
    float darkness = (maxLight - light) / maxLight;
    detection.fTargetStealth = (darkness > 0 ? darkness : 0) *
                               detection.fTargetBaseStealth *
                               fSneakSkillMult.uValue.f;
    detection.fVisualDetectionLevel +=
        (distance * perception * fSneakSkillMult.uValue.f -
         detection.fTargetStealth) +
        sight;
    if (!detection.bTargetInvisible &&
        detection.fVisualDetectionLevel < fSneakVisualMinValue.uValue.f &&
        detection.fTargetDistance > 0 &&
        detection.fTargetDistance < fSneakVisualMinDistanceMax.uValue.f &&
        detection.fTargetAngle <
            fSneakVisualMinAngle.uValue.f * DEG_1) {
      float amount =
          (detection.fTargetDistance - fSneakVisualMinDistanceMax.uValue.f) /
          (fSneakVisualMinDistanceMin.uValue.f -
           fSneakVisualMinDistanceMax.uValue.f);
      float positive = amount > 0 ? amount : 0;
      float clamped = positive < 1 ? positive : 1;
      detection.fVisualDetectionLevel +=
          (fSneakVisualMinValue.uValue.f - detection.fVisualDetectionLevel) *
          clamped;
    }
  }
}
}   // namespace f4m_14065c500

// @f4 0x14065ca00
// AiFormulas::CalculateDetectionRange   aiformulas.cpp:1204
namespace f4m_14065ca10 {
extern float DAT_1437195f0;
extern float DAT_142c48d60;
extern float DAT_1437198f0;
extern float DAT_142c4b1f4;

struct ValueRange {
    uint32_t pad00;
    uint32_t pad04;
    uint32_t pad08;
    uint32_t pad0c;
    uint32_t pad10;
    uint32_t pad14;
    uint32_t pad18;
    float maxValue;
    uint32_t pad20;
    uint32_t pad24;
    uint32_t pad28;
    uint32_t pad2c;
    uint32_t pad30;
    float minValue;
    uint32_t pad38;
    uint32_t pad3c;
    uint32_t pad40;
    uint32_t pad44;
    uint32_t pad48;
    uint32_t pad4c;
    uint32_t pad50;
    float rangeStart;
    uint32_t pad58;
    float rangeEnd;
};

float AiFormulas_CalculateDetectionRange(ValueRange* self, float value)
{
    float threshold = DAT_1437195f0;
    float rangeEnd = self->rangeEnd;
    if (rangeEnd > threshold) {
        float rangeStart = self->rangeStart;
        float adjusted = (value - threshold) + rangeStart;
        if (adjusted > 0.0f) {
            float maxValue = self->maxValue;
            float ratio = adjusted / ((rangeEnd - threshold) + rangeStart);
            float exponent = DAT_142c48d60 / DAT_1437198f0;
            float scaled = (float)powf(ratio, exponent);
            float result = maxValue - (scaled * (maxValue - self->minValue));
            if (result < maxValue) {
                return result;
            }
            return maxValue;
        }
        return self->maxValue;
    }
    return DAT_142c4b1f4;
}
}   // namespace f4m_14065ca10

// @f4 0x14065cab0
// AiFormulas::CalculateSoundDetectionRange   aiformulas.cpp:1232
namespace f4m_14065cac0 {
extern float DAT_143719608;
extern float DAT_142c48d60;
extern float DAT_1437198f0;
extern float DAT_142c4b1f4;

extern "C" float powf(float x, float y);

struct DetectionFormulaData {
    uint8_t unk00[0x20];
    float fSoundDetectionDistance;
    uint8_t unk24[0x10];
    float fSoundDetectionLevel;
    uint8_t unk38[0x28];
    float fDeafness;
};

class AiFormulas {
public:
    static float CalculateSoundDetectionRange(DetectionFormulaData const& arDetectionData, float afDesiredDetectionLevel);
};

// src: PC_PDB_2019 0x14065cac0
float AiFormulas::CalculateSoundDetectionRange(DetectionFormulaData const& arDetectionData, float afDesiredDetectionLevel)
{
    float soundLevel = arDetectionData.fDeafness;
    float threshold = DAT_143719608;

    if (soundLevel > threshold)
    {
        float desired = afDesiredDetectionLevel - threshold;

        if (desired > 0.0f)
        {
            float range = soundLevel - threshold;
            float exponent = DAT_142c48d60 / DAT_1437198f0;
            float base = arDetectionData.fSoundDetectionDistance;
            float ratio = desired / range;
            float factor = powf(ratio, exponent);
            float difference = base - arDetectionData.fSoundDetectionLevel;
            float result = base - factor * difference;

            if (result < base)
                return result;

            return base;
        }

        return arDetectionData.fSoundDetectionDistance;
    }

    return DAT_142c4b1f4;
}
}   // namespace f4m_14065cac0

// @f4 0x14065d540
// AiFormulas::ComputeTimeTillNextIdle   aiformulas.cpp:1334
namespace f4m_14065d550 {
// Maps an integer level to a 0..60 factor: scales and offsets it with three runtime settings, measures its
// distance from 100 in hundredths, and returns 60 - 40 * distance (0 when the distance is zero or the result is
// negative). Real name unknown.

extern float DAT_14371ac88;   // scale
extern float DAT_14371ac70;   // offset
extern float DAT_14371acd0;   // extra offset

float AiFormulas_ComputeTimeTillNextIdle(int level)
{
    float value = (float)level * DAT_14371ac88 + DAT_14371ac70 + DAT_14371acd0;
    float distance = fabsf((100.0f - value) * 0.01f);
    if (distance > 0.0f) {
        float result = 60.0f - distance * 40.0f;
        if (result >= 0.0f)
            return result;
    }
    return 0.0f;
}
}   // namespace f4m_14065d550

// @f4 0x14065d7f0
// AiFormulas::CalcBleedoutHealth   aiformulas.cpp:1627
namespace f4m_14065d800 {
struct Source_14065d800 {
    uint8_t unk00[0x70];
    uint32_t flags;             
    uint8_t unk74[0xc];
    int16_t value;              
};

struct Override_14065d800 {
    uint8_t unk00[0x6c];
    float scale;                
};

struct Object_14065d800 {
    virtual void unk00();
    virtual float unk08();
    virtual float unk10(void* arg);
};

extern float DAT_14371c9a0;

void* BSTSingletonImplicit_QInstance(Object_14065d800* object);

float AiFormulas_CalcBleedoutHealth(Object_14065d800* object, Source_14065d800* source, Override_14065d800* override)
{
    if (source != 0 && (uint8_t)(source->flags >> 0x12) & 1)
        return (float)source->value;

    float scale = DAT_14371c9a0;
    if (override != 0 && override->scale != 0.0f)
        scale = override->scale;

    void* data = BSTSingletonImplicit_QInstance(object);
    float value = object->unk10(*(void**)((uint8_t*)data + 0xd8));
    return value * scale;
}
}   // namespace f4m_14065d800

// @f4 0x14065d960
// AiFormulas::DetermineStimpakTarget   aiformulas.cpp:1707
namespace f4m_14065d970 {
struct ActorValueInfo;

struct ActorValue
{
    uint8_t pad0[0xd8];
    ActorValueInfo* pHEALTH;
};

struct AVStore
{
    uint8_t pad0[0x438];
    void* data;
    uint8_t pad440[0x8];
    uint32_t size;

    ActorValueInfo** begin()
    {
        return size == 0 ? 0 : (ActorValueInfo**)data;
    }

    ActorValueInfo** end()
    {
        return size == 0 ? 0 : (ActorValueInfo**)data + size;
    }
};
float Actor_GetActorValuePercentage(...);

struct Functor
{
    void* actor;
    float* flow;
    ActorValueInfo** result;

    void operator()(ActorValueInfo* info) const
    {
        float value = Actor_GetActorValuePercentage(actor, info);
        if (value < *flow)
        {
            *flow = value;
            *result = info;
        }
    }
};

extern void* DAT_1458cf080;
void* BSTSingletonImplicit_QInstance();
extern "C" float Actor_GetActorValuePercentage(void*, ActorValueInfo*);
extern "C" float Actor_GetHealthPercentage(void*);
extern "C" void TESDataHandler_ForEachFormOfType(void*, int, void*);

static inline void ForEachActorValue(Functor const& functor, int aeType)
{
    if (aeType == 5)
    {
        AVStore* av = (AVStore*)BSTSingletonImplicit_QInstance();
        for (ActorValueInfo* info : *av)
        {
            if (info != 0)
                functor(info);
        }
    }
    else
    {
        void* tmp[2];
        tmp[0] = &aeType;
        tmp[1] = (void*)&functor;
        TESDataHandler_ForEachFormOfType(DAT_1458cf080, 0x62, tmp);
    }
}

ActorValueInfo* AiFormulas_DetermineStimpakTarget(void* arTarget)
{
    ActorValueInfo* presult = ((ActorValue*)BSTSingletonImplicit_QInstance())->pHEALTH;
    float flowpct = Actor_GetHealthPercentage(arTarget);
    Functor functor = { arTarget, &flowpct, &presult };
    ForEachActorValue(functor, 5);
    return presult;
}
}   // namespace f4m_14065d970

// @f4 0x14065dcb0
// AiFormulas::AVDeriveRadHealthMax   aiformulas.cpp:1795
namespace f4m_14065dcc0 {
extern "C" void* BSTSingletonImplicit_QInstance();
extern "C" void BGSEntryPoint_HandleEntryPoint(int a, void* b, void* c);
extern "C" float powf_f(float base, float exp);
extern "C" float DAT_14372c510;
extern "C" float DAT_14371cad8;
extern "C" float DAT_14371caf0;

extern "C" float AiFormulas_AVDeriveRadHealthMax(void* self)
{
    void* mgr = BSTSingletonImplicit_QInstance();
    void** vtbl = *reinterpret_cast<void***>(self);
    float v7 = reinterpret_cast<float(*)(void*, void*)>(vtbl[2])(self, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(mgr) + 0xd8));

    mgr = BSTSingletonImplicit_QInstance();
    vtbl = *reinterpret_cast<void***>(self);
    float v = reinterpret_cast<float(*)(void*, void*)>(vtbl[1])(self, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(mgr) + 0x1d0));

    float local = v;
    BGSEntryPoint_HandleEntryPoint(0x6a, reinterpret_cast<uint8_t*>(self) - 0x58, &local);

    float hundred = DAT_14372c510;
    float t = (hundred - local) / hundred;
    float scaled = DAT_14371cad8 * v7;
    float p = powf_f(t, DAT_14371caf0);
    float result = p * (v7 - scaled) + scaled;
    if (result < 0.0f) {
        result = 0.0f;
    }
    return result;
}
}   // namespace f4m_14065dcc0

// @f4 0x14065e020
// <lambda_785c366e709c8a3133e14946abbf7b2b>::operator()   aiformulas.cpp:1712
namespace f4m_14065e030 {
extern "C" float Actor_GetActorValuePercentage(void* self);

struct FUN_14065e030_Struct {
    void* unk00;
    float* unk08;
    void** unk10;
};

extern "C" int lambda_785c366e_op_call(FUN_14065e030_Struct* self, void* value)
{
    float result = Actor_GetActorValuePercentage(self->unk00);
    float* threshold = self->unk08;
    if (result < *threshold) {
        *threshold = result;
        void** slot = self->unk10;
        *slot = value;
    }
    return 1;
}
}   // namespace f4m_14065e030

// @f4 0x14065e330
// <lambda_cebdbe9067da53288dd4147a5f462769>::operator()   actorvalue.h:345
namespace f4m_14065e340 {
struct SearchOrigin;

// Candidate considered by the search.
struct Candidate
{
    uint8_t pad000[0x16c];
    uint32_t flags;  // 0x16c (bit 1: excluded)
    uint32_t type;   // 0x170

    bool IsExcluded() const { return (flags >> 1) & 1; }
};

float Actor_GetActorValuePercentage(SearchOrigin* origin, Candidate* candidate);

// Running closest-candidate result.
struct ClosestResult
{
    SearchOrigin* origin;  // 0x00
    float* bestDistance;   // 0x08
    Candidate** best;      // 0x10
};

// Visitor that keeps the closest candidate of the wanted type (10 accepts any type).
struct ClosestVisitor
{
    const uint32_t* wantedType;  // 0x00
    ClosestResult* result;       // 0x08

    uint32_t lambda_cebdbe90_op_call(Candidate* candidate);
};

// Considers one candidate; always continues the walk.
uint32_t ClosestVisitor::lambda_cebdbe90_op_call(Candidate* candidate)
{
    if (candidate)
    {
        uint32_t type = *wantedType;
        if ((type == 10 || candidate->type == type) && !candidate->IsExcluded())
        {
            ClosestResult* closest = result;
            float distance = Actor_GetActorValuePercentage(closest->origin, candidate);
            if (distance < *closest->bestDistance)
            {
                *closest->bestDistance = distance;
                *closest->best = candidate;
            }
        }
    }
    return 1;
}
}   // namespace f4m_14065e340

// @f4 0x14065e3a0
// ArrayPartitionRecursive<FollowerDist,ArrayQuickSortFunctor<FollowerDist>,BSScrapArrayAllocator>   bstarrayalg.inl:49
namespace f4m_14065e3b0 {
struct FollowerEntry {
  void *follower;
  float distanceSquared, followDistance;
  float radius;
};

struct FollowerOrder {
  bool operator()(const FollowerEntry &value, const FollowerEntry &pivot) const {
    return value.followDistance == pivot.followDistance
               ? pivot.distanceSquared < value.distanceSquared
               : value.followDistance > pivot.followDistance;
  }
};

struct FollowerEntries {
  void *allocator;
  FollowerEntry *entries;
  FollowerEntry &operator[](unsigned index) const { return entries[index]; }
};

extern void BSTArrayInternal_SwapElements(void *left, void *right, void *temporary,
                          unsigned itemSize);

unsigned ArrayPartitionRecursive_f(FollowerEntries &array, const FollowerOrder &order,
                       unsigned first, unsigned end) {
  unsigned left = first;
  const FollowerEntry &pivot = array[first];
  FollowerEntry temporary;
  unsigned last = end;
  while (left < last) {
    while (left < last && order(array[last], pivot))
      --last;
    while (left < last && !order(array[left], pivot))
      ++left;
    if (left < last)
      BSTArrayInternal_SwapElements(&array[left], &array[last], &temporary,
                    sizeof(temporary));
  }
  BSTArrayInternal_SwapElements(&array[first], &array[last], &temporary,
                sizeof(temporary));
  return last;
}
}   // namespace f4m_14065e3b0

// @f4 0x14065e670
// ActorValue::ForEachActorValue<<lambda_785c366e709c8a3133e14946abbf7b2b> >   actorvalue.h:330
namespace f4m_14065e680 {
struct ActorValueInfo;

struct AVStore
{
    uint8_t pad0[0x438];
    void* m_data;
    uint8_t pad440[0x8];
    uint32_t m_count;

    ActorValueInfo** begin()
    {
        return m_count == 0 ? 0 : (ActorValueInfo**)m_data;
    }

    ActorValueInfo** end()
    {
        return m_count == 0 ? 0 : (ActorValueInfo**)m_data + m_count;
    }
};

struct GetMaxFunctor
{
    void* m_actor;
    float* m_max;
    ActorValueInfo** m_result;
};

struct LambdaTmp
{
    void* m0;
    void* m8;
};

extern void* DAT_1458cf080;
extern "C" void* BSTSingletonImplicit_QInstance();
extern "C" void TESDataHandler_ForEachFormOfType(void*, int, void*);
extern "C" float Actor_GetActorValuePercentage(void*, ActorValueInfo*);

void ActorValue_ForEachActorValue(GetMaxFunctor* arFunctor, int aeType)
{
    if (aeType == 5)
    {
        AVStore* av = (AVStore*)BSTSingletonImplicit_QInstance();
        for (ActorValueInfo* info : *av)
        {
            if (info != 0)
            {
                float value = Actor_GetActorValuePercentage(arFunctor->m_actor, info);
                if (value < *arFunctor->m_max)
                {
                    *arFunctor->m_max = value;
                    *arFunctor->m_result = info;
                }
            }
        }
        return;
    }

    LambdaTmp tmp;
    tmp.m8 = arFunctor;
    tmp.m0 = (void*)&aeType;
    TESDataHandler_ForEachFormOfType(DAT_1458cf080, 0x62, &tmp);
}
}   // namespace f4m_14065e680
