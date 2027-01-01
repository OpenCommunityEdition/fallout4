#pragma once
#include "bscore/bscoretypes.h"

class TESForm;
namespace Scaleform { namespace GFx { class Movie; class Value; }}
namespace nsStartMenu_Settings { struct MarkAsShownFunctor; }

namespace nsStartMenu_Settings {

enum SETTINGS_OPTION {
    SGO_DIFFICULTY,
    SGO_INVERT_Y,
    SGO_LOOK_SENSITIVITY,
    SGO_VIBRATION_ENABLE,
    SGO_CONTROLLER_ENABLE,
    SGO_SAVE_ON_REST,
    SGO_SAVE_ON_WAIT,
    SGO_SAVE_ON_TRAVEL,
    SGO_SAVE_ON_PAUSE,
    SGO_COMPANION_APP_ENABLE,
    SDO_ACTOR_FADE,
    SDO_ITEM_FADE,
    SDO_OBJECT_FADE,
    SDO_GRASS_FADE,
    SDO_ENABLE_CROSSHAIR,
    SDO_ENABLE_DIALOGUE_CAMERA,
    SDO_DIALOGUE_SUBTITLES,
    SDO_GENERAL_SUBTITLES,
    SGO_SHOW_FLOATING_QUEST_MARKERS,
    SGO_HUD_ACTIVE_EFFECTS_WIDGET,
    SDO_HUD_OPACITY,
    SDO_HUD_R,
    SDO_HUD_G,
    SDO_HUD_B,
    SDO_PIPBOY_R,
    SDO_PIPBOY_G,
    SDO_PIPBOY_B,
    SAO_MASTER_VOLUME,
};

struct MarkAsShownFunctor {
    MarkAsShownFunctor(const nsStartMenu_Settings::MarkAsShownFunctor &);
    MarkAsShownFunctor(Scaleform::GFx::Movie & arUIMovie, Scaleform::GFx::Value & arEntryList);
    BSContainer::ForEachResult operator()(TESForm * apForm);
    nsStartMenu_Settings::MarkAsShownFunctor & operator=(const nsStartMenu_Settings::MarkAsShownFunctor &);
    Scaleform::GFx::Movie & rUIMovie;  // 0x0
    Scaleform::GFx::Value & rEntryList;  // 0x8
};

}  // namespace nsStartMenu_Settings
