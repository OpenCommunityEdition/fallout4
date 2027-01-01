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
    HUDActiveEffectsDisplay(const Scaleform::GFx::Value & arFlashObject, const char * apMemberName);
private:
    virtual void UpdateDisplayObject();
    virtual void SetColor();
    void SetIconColor(BSGFxShaderFXTarget & arClip, EffectIconColor eColor);
    BSTValueEventSink<PlayerActiveEffectIconsEvent> CurrentActiveEffectIcons;  // 0xf8
    BSGFxShaderFXTarget ClipHolderInternal_mc;  // 0x138
    BSTArray<std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> >, BSTArrayHeapAllocator> ActiveEffectClipsA;  // 0x1e8
    const BSFixedStringCS ClipFlashClass;  // 0x200
    const unsigned int MaxNumClips;  // 0x208
    const float ClipHeight;  // 0x20c
    const float ClipSpacer;  // 0x210
    bool bInPowerArmorMode;  // 0x214
};
