#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <memory>
#include <new>
#include "MemoryManager.h"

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
