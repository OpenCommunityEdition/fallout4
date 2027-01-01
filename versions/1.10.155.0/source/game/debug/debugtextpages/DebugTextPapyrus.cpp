#include "bsmenu/idebugtext.h"
#include "bsscript/bsscripterrorlogger.h"
#include "game/debug/debugtextpages/debugtextpapyrus.h"
#include "shared/tesforms/world/tesobjectrefr.h"

const unsigned int DebugTextPapyrusEventReceiver::uiLogLineWidthC = 80;
const unsigned int DebugTextPapyrusEventReceiver::uiLogLineCountC = 20;

IMPLEMENT_DEBUG_TEXT_PAGE(DebugTextPapyrus, "Papyrus")

DebugTextPapyrus::DebugTextPapyrus(TESObjectREFR *apSelectedReference) {
    if (apSelectedReference)
        hSelectedRefHandle = apSelectedReference->GetHandle();
}

void DebugTextPapyrus::RenderPage(IDebugText *apDebugText, int aiSubPage) {
    PrepareToRender(apDebugText, aiSubPage);
    RenderHeader(apDebugText, aiSubPage);
    switch (aiSubPage) {
    case 0:
        RenderLogPage(apDebugText);
        break;
    case 1:
        RenderAttachedScriptsPage(apDebugText);
        break;
    }
}

void DebugTextPapyrusEventReceiver::AddLine(const char *asLine, BSScript::ErrorLogger::Severity aeSeverity) {
    ++uiCurrentLogTop;
    if (uiCurrentLogTop >= uiLogLineCountC)
        uiCurrentLogTop = 0;
    if (uiCurLogLineCount < uiLogLineCountC)
        ++uiCurLogLineCount;

    BSstrncpy(kLogLines[uiCurrentLogTop].sLine, asLine, uiLogLineWidthC - 1);
    kLogLines[uiCurrentLogTop].sLine[uiLogLineWidthC - 1] = '\0';
    kLogLines[uiCurrentLogTop].eSeverity = aeSeverity;
}
