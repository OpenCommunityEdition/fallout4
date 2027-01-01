#include <functional>
#include "bscore/bsstring.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bssystem/bsfixedstring.h"
#include "game/debug/overlay/customoverlay/customoverlay.h"
#include "game/debug/overlay/customoverlay/customoverlayconsoleproviders.local.h"
#include "game/debug/overlay/customoverlay/customoverlayproviders.h"
#include "game/debug/overlay/customoverlay/customoverlayutils.h"
#include "game/interface/menus/console.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/world/tesobjectrefr.h"

typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > TESObjectREFRPtr;

namespace CustomOverlay { namespace {

const BSFixedString sFormTagC("Form");

const BSFixedString sSelectedTagC("Selected");

const BSFixedString sOverlayIDC("OverlayID");

ConsoleActionProvider::ConsoleActionProvider() {
}

AutoRegisterProvider<ConsoleActionProvider> autoRegisterConsoleAction("Console");

// The action is a command of the console. It can contain the number of the overlay, of its form or of the selected reference.
void ConsoleActionProvider::ExecuteAction(TESForm *apContext, const ICustomOverlay *apOverlay, const BSFixedString &asAction,
                                          const std::function<void(const char *)> &aOutputError) const {
    BSFixedStringCS sresolvedBuffer;
    const bool breplaced = ReplaceTags(asAction, sresolvedBuffer, [apContext, apOverlay](const BSFixedString &asTag, BSFixedStringCS &arsOutput) -> bool {
        if (apOverlay && asTag == sOverlayIDC) {
            BSStaticStringT<16> sbuffer;
            sbuffer.SPrintF("%u", apOverlay->GetOverlayID());
            arsOutput << sbuffer;
            return true;
        }

        TESForm *pformToPrint = nullptr;
        if (asTag == sFormTagC) {
            pformToPrint = apContext;
        } else if (asTag == sSelectedTagC) {
            TESObjectREFRPtr prefr(Console::GetTargetREFR());
            pformToPrint = prefr;
        } else {
            return false;
        }

        BSStaticStringT<16> sbuffer;
        sbuffer.SPrintF("%08X", pformToPrint ? pformToPrint->GetFormID() : 0);
        arsOutput << sbuffer;
        return true;
    });
    if (breplaced)
        Console::ExecuteCommand(sresolvedBuffer);
    else if (aOutputError)
        aOutputError(sresolvedBuffer);
}

ConsoleFormProvider::ConsoleFormProvider() {
}

AutoRegisterProvider<ConsoleFormProvider> autoRegisterConsoleForm("Console");

bool ConsoleFormProvider::GetForm(TESForm *, const ICustomOverlay *, const BSFixedString &asData, TESForm *&arpForm,
                                  const std::function<void(const char *)> &aOutputError) const {
    bool bretVal = false;
    arpForm = nullptr;
    if (asData == sSelectedTagC) {
        TESObjectREFRPtr prefr(Console::GetTargetREFR());
        arpForm = prefr;
        bretVal = true;
    } else if (aOutputError) {
        aOutputError("Unknown console form command");
    }
    return bretVal;
}

}}  // namespace CustomOverlay
