#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <memory>
#include <new>
#include "MemoryManager.h"

// @f4 0x140a03570
// HUDActionPointMeter::~HUDActionPointMeter   hudactionpointmeter.cpp:47
namespace f4m_140a03580 {
extern uint8_t DAT_142d13688[];
extern uint8_t DAT_142d136a0[];
extern uint8_t DAT_142d136b8[];
extern uint8_t DAT_142d136d8[];
extern uint8_t DAT_142d13760[];
extern uint8_t DAT_142d13778[];
extern uint64_t DAT_145a601b8;
extern uint64_t DAT_145a601c0;
extern void HUDMeterBase_dtor(uint64_t);
extern void BSTEventSource_UnregisterSink(uint64_t, uint64_t);
extern void BSTEventSource_UnregisterSink_2(uint64_t, uint64_t);
extern void BSFixedString_dtor(uint64_t);
extern void BSGFxShaderFXTarget_dtor(uint64_t);

void HUDActionPointMeter_dtor(uint64_t *argument1)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142d136d8);
  argument1[10] = reinterpret_cast<uint64_t>(DAT_142d13760);
  argument1[0x81] = reinterpret_cast<uint64_t>(DAT_142d13778);
  if (DAT_145a601b8 != 0) {
    BSTEventSource_UnregisterSink((uint64_t)(DAT_145a601b8 + 0x10), (uint64_t)(argument1 + 0x81));
  }
  BSGFxShaderFXTarget_dtor((uint64_t)(argument1 + 0x85));
  argument1[0x82] = reinterpret_cast<uint64_t>(DAT_142d136b8);
  if (DAT_145a601c0 != 0) {
    BSTEventSource_UnregisterSink_2((uint64_t)(DAT_145a601c0 + 0x10), (uint64_t)(argument1 + 0x82));
  }
  if (*(char *)((int64_t)argument1 + 0x419) != '\0') {
    *(uint8_t *)((int64_t)argument1 + 0x419) = 0;
  }
  argument1[0x82] = reinterpret_cast<uint64_t>(DAT_142d136a0);
  argument1[0x81] = reinterpret_cast<uint64_t>(DAT_142d13688);
  BSFixedString_dtor((uint64_t)(argument1 + 0x7e));
  BSFixedString_dtor((uint64_t)(argument1 + 0x7d));
  BSFixedString_dtor((uint64_t)(argument1 + 0x7c));
  BSGFxShaderFXTarget_dtor((uint64_t)(argument1 + 0x66));
  HUDMeterBase_dtor((uint64_t)(argument1));
  return;
}
}   // namespace f4m_140a03580

// @f4 0x140a03670
// HUDActionPointMeter::UpdateDisplayObject   hudactionpointmeter.cpp:95
namespace f4m_140a03680 {
class ActorValueInfo;

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
};

class PlayerCharacter
{
public:
    uint8_t uiFormHeader[0x58];
    ActorValueOwner kActorValueOwner;
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    uint8_t uiEarlierValues[0x1E0];
    ActorValueInfo* pActionPoints;
};

extern PlayerCharacter* pPlayer_f;
extern float DAT_14372c528;

class HUDMeterBase
{
public:
    virtual ~HUDMeterBase();

protected:
    void SetBackgroundPercent(float afPercent);
};

class HUDMeter : public HUDMeterBase
{
protected:
    virtual void UpdateDisplayObject();
};

class HUDActorValueMeterBase : public HUDMeter
{
};

class HUDActionPointMeter : public HUDActorValueMeterBase
{
private:
    virtual void UpdateDisplayObject();
};

// src: PC_PDB_2019 0x140a03680
// Shows the player's current action points as a percentage of the maximum.
void HUDActionPointMeter::UpdateDisplayObject()
{
    PlayerCharacter* pPlayer = pPlayer_f;
    const float fMaxActionPoints = DAT_14372c528;
    const ActorValueInfo& rActionPoints = *ActorValue::QInstance().pActionPoints;
    const float fFraction = pPlayer->kActorValueOwner.GetActorValue(rActionPoints) / fMaxActionPoints;
    const float fClamped = fFraction > 1.0f ? 1.0f : (fFraction >= 0.0f ? fFraction : 0.0f);
    SetBackgroundPercent(fClamped * 100.0f);
    HUDMeter::UpdateDisplayObject();
}
}   // namespace f4m_140a03680

// @f4 0x140a03700
// HUDActionPointMeter::CanBeVisible   hudactionpointmeter.cpp:105
namespace f4m_140a03710 {
// addr: 0x140a03710
// src: public symbol name, PC_PDB_2019 0x140a03710
// HUDActionPointMeter::CanBeVisible; the base visibility test is HUDComponentBase::Impl_IsVisible.

class HUDActionPointMeter_140a03710
{
public:
    bool HUDActionPointMeter_CanBeVisible();

    char base[0x418];
    bool showingWideSubtitles;
    bool subtitlesActive;
    char pad[2];
    BSSpinLock dataLock;
};

bool HUDComponentBase_CanBeVisible(HUDActionPointMeter_140a03710* self);

// Reads the subtitle state under the data lock; expanded in place in the caller.
static inline bool IsHiddenByWideSubtitles(HUDActionPointMeter_140a03710* self)
{
    BSAutoLock<BSSpinLock> locker(self->dataLock);
    bool hidden = false;
    if (self->subtitlesActive)
    {
        hidden = self->showingWideSubtitles == true;
    }
    return hidden;
}

bool HUDActionPointMeter_140a03710::HUDActionPointMeter_CanBeVisible()
{
    return HUDComponentBase_CanBeVisible(this) && !IsHiddenByWideSubtitles(this);
}
}   // namespace f4m_140a03710

// @f4 0x140a038f0
// HUDActionPointMeter::SetColor   hudactionpointmeter.cpp:140
namespace f4m_140a03900 {
extern float DAT_142c48d60;

class AnimationGraph;
void BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(void* channel, int32_t channels, float value);

struct FaceAnimation {
    void HUDActionPointMeter_SetColor();

    uint8_t unk00[0xf8];
    uint8_t eyes[0xb0];
    uint8_t brows[0xb0];
    uint8_t mouth[0xb0];
    void* jaw;
    uint8_t unk310[0x118];
    uint8_t phonemes[8];
};

// Resets every face channel to the default value.
void FaceAnimation::HUDActionPointMeter_SetColor() {
    float value = DAT_142c48d60;
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(eyes, 2, value);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(brows, 2, value);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(mouth, 2, value);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(phonemes, 5, value);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(jaw, 5, value);
}
}   // namespace f4m_140a03900

// @f4 0x140a03a10
// HUDActionPointMeter::SetPercent   hudactionpointmeter.cpp:79
namespace f4m_140a03a20 {
struct ActionPointMeter;
struct ActionPointSource {
    void* owner;
    void* values;
};

extern ActionPointSource* BSTSingletonImplicit_QInstance(ActionPointMeter*);
extern float HUDMenuUtils_CalculatePercentRelativeToAdjustedMaximumValue(void* values);
extern void HUDMeter_SetPercent(ActionPointMeter*, bool);
extern const float DAT_142c4b7a8;

void HUDActionPointMeter_SetPercent(ActionPointMeter* meter, bool forceVisible)
{
    bool visible = forceVisible || !(HUDMenuUtils_CalculatePercentRelativeToAdjustedMaximumValue(BSTSingletonImplicit_QInstance(meter)->values) >= DAT_142c4b7a8);
    HUDMeter_SetPercent(meter, visible);
}
}   // namespace f4m_140a03a20

// @f4 0x140a04f40
// HUDActorValueMeterBase::~HUDActorValueMeterBase
namespace f4m_140a04f50 {
// src: reasoned name. The object being torn down, seen as the members its destructor visits.
struct MemberChain_140a04f50 {
    char unk0[0x330];  // 0
    char part330[8];    // 330
    char unk338[0xa8];  // 338
    char part3e0[8];    // 3e0
    char part3e8[8];    // 3e8
    char part3f0[8];    // 3f0
};

void BSFixedString_dtor(void* part);  // destroys one member
void BSGFxShaderFXTarget_dtor(void* part);  // destroys one member
void HUDMeterBase_dtor(MemberChain_140a04f50* object);  // the rest of the teardown (base part)

// src: reasoned name (a destructor body, written out as a free function). Destroys the members in reverse order
// of declaration, then runs the base part's teardown.
void HUDActorValueMeterBase_dtor(MemberChain_140a04f50* object)
{
    BSFixedString_dtor(object->part3f0);
    BSFixedString_dtor(object->part3e8);
    BSFixedString_dtor(object->part3e0);
    BSGFxShaderFXTarget_dtor(object->part330);
    HUDMeterBase_dtor(object);
}
}   // namespace f4m_140a04f50

// @f4 0x140a054b0
// HUDActionPointMeter::`scalar deleting destructor'
namespace f4m_140a054c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void HUDActionPointMeter_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDActionPointMeter_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    HUDActionPointMeter_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140a054c0
