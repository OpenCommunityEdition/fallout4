#include <memory>
#include <stdio.h>
#include <string.h>
#include "bscore/bsautolock.h"
#include "bscore/bsspinlock.h"
#include "bscore/bsstring.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmenu/iuimessagedata.h"
#include "bsmenu/uimessagequeue.h"
#include "game/interface/menus/consolelog.h"
#include "game/interface/uimessagedata.h"
#ifdef BETAVERSION
#include "bscore/bstarray.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/menus/consolelog.local.h"
#endif

#undef BS_FILE
#define BS_FILE "Interface\\Menus\\ConsoleLog.cpp"
extern BSSpinLock AddStringLock;
namespace InterfaceStrings { const BSFixedString &QConsole(); }

#ifdef BETAVERSION
namespace { extern SettingT<INISettingCollection> iConsoleOverlayLineCount; }
#endif

namespace {

#ifdef BETAVERSION
SettingT<INISettingCollection> iConsoleOverlayLineCount("iConsoleOverlayLineCount:Menu", 10);

SettingT<INISettingCollection> iConsoleOverlayTimeLimit("iConsoleOverlayTimeLimit:Menu", 5);

SettingT<INISettingCollection> iConsoleOverlayFontSize("iConsoleOverlayFontSize:Menu", 12);

SettingT<INISettingCollection> iConsoleOverlayColor("iConsoleOverlayColor:Menu", 16777215);

SettingT<INISettingCollection> iConsoleOverlayPositionX("iConsoleOverlayPositionX:Menu", 10);

SettingT<INISettingCollection> iConsoleOverlayPositionY("iConsoleOverlayPositionY:Menu", 10);

BSFixedString ConsoleOverlayName("ConsoleOverlay");

void ConsoleOverlay::AddLine(const char *apLine) {
    if (TextArray.QSize() >= iConsoleOverlayLineCount.Int())
        TextArray.Remove(0, 1);
    TextArray.Add(apLine);
    uiLastUpdateTime = 0xFFFFFFFFFFFFFFFF;
}
#endif

}  // namespace

void ConsoleLog::Print(const char *apFormat, char *aArgList) {
    AutoMemContext tempMemContext(MC_UI_SYSTEM, true, BS_FILE, 125);
    char formattedStringA[4096];
    int istrLen = BSvsprintf(formattedStringA, apFormat, aArgList);
    if (istrLen > 0) {
        formattedStringA[istrLen] = '\n';
        formattedStringA[istrLen + 1] = '\0';
        AddString(formattedStringA);
    }
}

BSSpinLock AddStringLock;

void ConsoleLog::AddString(const char *apString) {
    BSAutoLock<BSSpinLock> lock(AddStringLock);
    AutoMemContext tempMemContext(MC_UI_SYSTEM, true, BS_FILE, 144);
    if (apString && *apString) {
        if (Buffer.IsEmpty()) {
            std::unique_ptr<ConsoleData, std::default_delete<ConsoleData> > pdata = UIMessageDataFactory::CreateT<ConsoleData>();
            pdata->Type = ConsoleData::HistoryLine;
            UIMessageQueue *pQueue = &UIMessageQueue::QInstance();
            pQueue->AddMessage(InterfaceStrings::QConsole(), UIMT_UPDATE, pdata);
        }
        unsigned int uinewLen = BSstrlen(apString);
        if (uinewLen) {
            unsigned int uiTotal = Buffer.QLength() + uinewLen;
            if (uiTotal < 65534) {
                if (uiTotal >= Buffer.QMaxLength())
                    Buffer.Set(Buffer.QString(), uiTotal * 2);
                Buffer += apString;
            }
        }
    }
}
