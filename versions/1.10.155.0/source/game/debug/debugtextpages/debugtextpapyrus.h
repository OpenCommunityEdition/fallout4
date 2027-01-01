#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bspointerhandle.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bssystem/bsfixedstring.h"
#include "game/debug/debugtextpages/idebugtextpage.h"
#include "shared/tesforms/world/tesobjectrefr.h"

class IDebugText;

class DebugTextPapyrus : public IDebugTextPage {
public:
    DECLARE_DEBUG_TEXT_PAGE()

    enum Pages {
        PAGE_LOG,
        PAGE_ATTACHED_SCRIPTS,
        PAGE_COUNT,
    };
    DebugTextPapyrus(TESObjectREFR *apSelectedReference);
    virtual int GetNumSubPages() { return PAGE_COUNT; }
    virtual void RenderPage(IDebugText *apDebugText, int aiSubPage);
private:
    void RenderHeader(IDebugText *apDebugText, int aiSubPage);
    void RenderLogPage(IDebugText *apDebugText);
    void RenderAttachedScriptsPage(IDebugText *apDebugText);
    BSPointerHandle<TESObjectREFR> hSelectedRefHandle;
};

class DebugTextPapyrusEventReceiver : public BSTEventSink<BSScript::LogEvent>, public BSTSingletonSDM<DebugTextPapyrusEventReceiver, BSTSingletonSDMOpStaticBuffer> {
public:
    struct LogLine {
        char sLine[80];
        BSScript::ErrorLogger::Severity eSeverity;
    };
private:
    DebugTextPapyrusEventReceiver(const DebugTextPapyrusEventReceiver &);
public:
    DebugTextPapyrusEventReceiver();
    virtual ~DebugTextPapyrusEventReceiver();
    void GetRecentLogLines(BSTArray<BSFixedString> &arkRecentLines, BSTArray<BSScript::ErrorLogger::Severity> &arkLineSeverity);
    virtual BSEventNotifyControl ProcessEvent(const BSScript::LogEvent &, BSTEventSource<BSScript::LogEvent> *);
private:
    DebugTextPapyrusEventReceiver &operator=(const DebugTextPapyrusEventReceiver &);
    void AddLine(const char *asLine, BSScript::ErrorLogger::Severity aeSeverity);
    static const unsigned int uiLogLineWidthC;
    static const unsigned int uiLogLineCountC;
    BSSpinLock kLogLinesLock;
    LogLine kLogLines[20];
    unsigned int uiCurrentLogTop;
    unsigned int uiCurLogLineCount;
};
