#pragma once
#include <memory>
#include "bscore/bstarray.h"
#include "bscore/bstvalueevent.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/hud/hudactiveeffectsmodel.h"
#include "game/interface/hud/hudcomponentbase.h"

class BSTArrayHeapAllocator;
struct PlayerActiveEffectIconsEvent;
namespace Scaleform { namespace GFx { class Value; }}

class HUDActiveEffectsDisplay : public HUDComponentBase {
public:
    HUDActiveEffectsDisplay(const Scaleform::GFx::Value &arFlashObject, const char *apMemberName);
private:
    virtual void UpdateDisplayObject();
    virtual void SetColor();
    void SetIconColor(BSGFxShaderFXTarget &arClip, EffectIconColor eColor);
    BSTValueEventSink<PlayerActiveEffectIconsEvent> CurrentActiveEffectIcons;
    BSGFxShaderFXTarget ClipHolderInternal_mc;
    BSTArray<std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> >, BSTArrayHeapAllocator> ActiveEffectClipsA;
    const BSFixedStringCS ClipFlashClass;
    const unsigned int MaxNumClips;
    const float ClipHeight;
    const float ClipSpacer;
    bool bInPowerArmorMode;
};
