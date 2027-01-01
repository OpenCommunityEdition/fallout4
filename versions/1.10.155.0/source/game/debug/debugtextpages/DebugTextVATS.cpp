#include "bsmenu/idebugtext.h"
#include "game/debug/debugtextpages/debugtextvats.h"
#include "game/debug/debugtextpages/debugtextvats.local.h"
#include "shared/tesforms/world/tesobjectrefr.h"

IMPLEMENT_DEBUG_TEXT_PAGE(DebugTextVATS, "VATS")

namespace {

DebugCommands::DebugCommands(IDebugText *apDebugText) : pDebugText(apDebugText) {}

}  // namespace

DebugTextVATS::DebugTextVATS(TESObjectREFR *apSelectedReference) {
    pSelectedReference = apSelectedReference;
}
