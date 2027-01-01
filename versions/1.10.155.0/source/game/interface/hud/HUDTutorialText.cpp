#include "game/interface/hud/hudmodes.h"
#include "game/interface/hud/hudtutorialtext.h"

HUDTutorialText::HUDTutorialText(const Scaleform::GFx::Value &arFlashObject, const char *apMemberName)
    : HUDComponentBase(arFlashObject, apMemberName, nsHUDModes::QTutorialTextModesA()) {}
