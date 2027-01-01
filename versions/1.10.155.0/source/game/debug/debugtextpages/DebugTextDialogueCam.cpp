#include "game/debug/debugtextpages/debugtextdialoguecam.h"
#include "shared/tesforms/world/tesobjectrefr.h"

IMPLEMENT_DEBUG_TEXT_PAGE(DebugTextDialogueCam, "DialogueCam")

DebugTextDialogueCam::DebugTextDialogueCam(TESObjectREFR *apSelectedReference) {
    pSelectedReference = apSelectedReference;
}
