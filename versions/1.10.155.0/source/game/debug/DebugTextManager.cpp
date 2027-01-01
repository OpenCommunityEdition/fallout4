#include "bscore/bsautolock.h"
#include "bscore/bsspinlock.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/bsproceduralgeometry.h"
#include "bsmain/bsutilities.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/bsscaleformmanager.h"
#include "bsmenu/debugtext.h"
#include "bsmenu/idebugtext.h"
#include "bsmenu/idebugtextdefs.h"
#include "game/debug/debugtextmanager.h"
#include "game/debug/debugtextpages/idebugtextpage.h"
#include "game/interface/menus/consolelog.h"
#include "game/misc/main.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern const char *pAppCustomININame;
DebugTextManager *DebugTextManager::s_pInstance = nullptr;
const int DebugTextManager::MAX_PAGES = 64;
const int DebugTextManager::MAX_PAGE_NAME = 64;

DebugTextManager::DebugTextManager()
    : iCurrentGlobalId(1), TrackedDebugPages(37), uiNumPages(0), uiScreenPage(0), iScreenSubPage(0), uiOldestLogEntry(0), uiFirstReusableLogEntry(0),
      bIsEventLogShown(false) {
}

DebugTextManager::~DebugTextManager() {
    TrackedDebugPages.RemoveAll();
}

void DebugTextManager::RegisterDebugPage(const char *apPageName, IDebugTextPage *(*afCreate)(TESObjectREFR *)) {
    BSstrcpy(RegisteredPages[uiNumPages].pName, sizeof(RegisteredPages[uiNumPages].pName), apPageName);
    RegisteredPages[uiNumPages].pfCreateFunction = afCreate;
    ++uiNumPages;
}

// Five names in a line
void DebugTextManager::OutputDebugPageNames() {
    char pstring[512] = {0};
    for (unsigned int i = 0; i < uiNumPages; i += 5) {
        pstring[0] = '\0';
        for (unsigned int x = 0; x < 5 && x + i < uiNumPages; ++x) {
            BSstrcat(pstring, sizeof(pstring), RegisteredPages[x + i].pName);
            if (i + 1 + x < uiNumPages)
                BSstrcat(pstring, sizeof(pstring), ", ");
        }
        ConsoleLog::QInstance().PrintLine(pstring);
    }
}

void DebugTextManager::NextScreenPage() {
    SetScreenDebugPage((uiScreenPage + 1) % uiNumPages, iScreenSubPage);
}

void DebugTextManager::PreviousScreenPage() {
    SetScreenDebugPage(uiScreenPage == 0 ? uiNumPages - 1 : uiScreenPage - 1, iScreenSubPage);
}

void DebugTextManager::NextScreenSubPage() {
    SetScreenDebugPage(uiScreenPage, iScreenSubPage + 1);
}

void DebugTextManager::PreviousScreenSubPage() {
    SetScreenDebugPage(uiScreenPage, iScreenSubPage - 1);
}

bool DebugTextManager::SetScreenDebugPage(const char *apScreen, unsigned int auiSubPage) {
    int ipageIndex = FindPageIndex(apScreen);
    if (ipageIndex >= 0)
        SetScreenDebugPage(static_cast<unsigned int>(ipageIndex), static_cast<int>(auiSubPage));
    return ipageIndex != -1;
}

// The page is shown again at the next start of the game.
void DebugTextManager::SetScreenDebugPage(unsigned int auiPage, int aiSubPage) {
    uiScreenPage = auiPage;
    iScreenSubPage = aiSubPage;
    if (DebugText::Instance(false))
        DebugText::Instance(false)->DeleteAllDebugText();

    char piniPath[260];
    BSstrcpy(piniPath, sizeof(piniPath), BSUtilities::GetPersonalPath());
    BSstrcat(piniPath, sizeof(piniPath), pAppCustomININame);
    WritePrivateProfileStringA("Display", "sDebugText", RegisteredPages[uiScreenPage].pName, piniPath);

    char pmessage[260];
    BSsprintf(pmessage, sizeof(pmessage), "%d", iScreenSubPage);
    WritePrivateProfileStringA("Display", "iDebugTextSubPage", pmessage, piniPath);
}

void DebugTextManager::RenderScreenDebugPage(IDebugText *apDebugText) {
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spdebugREFR(Main::hDebugTextReference);

    BSScaleformManager::QInstance().SetTextManagerToThisThread();

    if (RegisteredPages[uiScreenPage].pfCreateFunction) {
        IDebugTextPage *ppage = RegisteredPages[uiScreenPage].pfCreateFunction(spdebugREFR);
        if (ppage) {
            int isubPageMax = ppage->GetNumSubPages() > 0 ? ppage->GetNumSubPages() : 0;
            BSWrap(iScreenSubPage, 0, isubPageMax);
            ppage->RenderPage(apDebugText, iScreenSubPage);
            IDebugTextPage::ClearRemainingLines(*apDebugText);
            delete ppage;
        }
    }

    if (spdebugREFR && IsEventLogShown()) {
        apDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, "Debug log for %s (%x):", spdebugREFR->GetFormEditorID(), spdebugREFR->GetFormID());
        BSAutoLock<BSSpinLock> lock(LogLock);
        unsigned int uientry = uiOldestLogEntry;
        unsigned int uinumShown = 0;
        while (uientry != uiFirstReusableLogEntry && uinumShown < 16) {
            const EventLogEntry &rentry = EventLog[uientry];
            if (rentry.uiFormID == spdebugREFR->GetFormID()) {
                apDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, rentry.pString);
                ++uinumShown;
            }
            IncrementLogEntryIndex(uientry);
        }
    }
}

// Writes empty lines over what the last page has left.
void IDebugTextPage::ClearRemainingLines(IDebugText &arDebugText) {
    static int iLastHeightA[DTL_COUNT] = {0};
    for (unsigned int ui = 0; ui < DTL_COUNT; ++ui) {
        int icurHeight = arDebugText.GetCurrentLine(static_cast<DEBUGTEXT_LOCATION>(ui));
        while (arDebugText.GetCurrentLine(static_cast<DEBUGTEXT_LOCATION>(ui)) < iLastHeightA[ui]) {
            int icurrentLine = arDebugText.GetCurrentLine(static_cast<DEBUGTEXT_LOCATION>(ui));
            for (unsigned int uijustify = 1; uijustify < 4; ++uijustify) {
                arDebugText.SetCurrentLine(static_cast<DEBUGTEXT_LOCATION>(ui), icurrentLine);
                arDebugText.PrintLine(static_cast<DEBUGTEXT_LOCATION>(ui), static_cast<DEBUGTEXT_JUSTIFY>(uijustify), "");
            }
        }
        iLastHeightA[ui] = icurHeight;
    }
}

unsigned int DebugTextManager::AddTrackedDebugPage(const char *apScreen, TESObjectREFR *apReference) {
    int iret = 0;
    int ipageIndex = FindPageIndex(apScreen);
    if (ipageIndex != -1) {
        IDebugTextPage *ppage = RegisteredPages[ipageIndex].pfCreateFunction(apReference);
        if (ppage) {
            TrackedDebugPages.SetAt(iCurrentGlobalId, ppage);
            iret = iCurrentGlobalId++;
            if (iCurrentGlobalId == 0)
                iCurrentGlobalId = 1;
        }
    }
    return iret;
}

bool DebugTextManager::RemoveTrackedDebugPage(unsigned int aiPageId) {
    IDebugTextPage *ppage = nullptr;
    TrackedDebugPages.GetAt(aiPageId, ppage);
    if (ppage)
        delete ppage;
    return TrackedDebugPages.RemoveAt(aiPageId);
}

IDebugTextPage *DebugTextManager::GetTrackedDebugPage(unsigned int aiPageId) {
    IDebugTextPage *ppage = nullptr;
    TrackedDebugPages.GetAt(aiPageId, ppage);
    return ppage;
}

unsigned int DebugTextManager::GetTrackedDebugPageCount() {
    return TrackedDebugPages.GetCount();
}

void DebugTextManager::FillTrackedPageList(unsigned int *apList) {
    void *itr = TrackedDebugPages.GetFirstPos();
    while (itr) {
        unsigned int ikey;
        IDebugTextPage *ppage;
        TrackedDebugPages.GetNext(itr, ikey, ppage);
        *apList++ = ikey;
    }
}

int DebugTextManager::FindPageIndex(const char *apPage) {
    int ipageIndex = -1;
    for (unsigned int i = 0; i < uiNumPages && ipageIndex == -1; ++i) {
        if (BSstrnicmp(apPage, RegisteredPages[i].pName, MAX_PAGE_NAME) == 0)
            ipageIndex = i;
    }
    return ipageIndex;
}

void DebugTextManager::Initialize() {
    if (!s_pInstance)
        s_pInstance = new DebugTextManager;
}

void DebugTextManager::Shutdown() {
    if (s_pInstance) {
        delete s_pInstance;
        s_pInstance = nullptr;
    }
}

void DebugTextManager::AddLogEntry(unsigned int auiFormID, const char *apString) {
    BSAutoLock<BSSpinLock> lock(LogLock);
    EventLogEntry &rentry = EventLog[uiFirstReusableLogEntry];
    rentry.uiFormID = auiFormID;
    rentry.pString = apString;
    IncrementLogEntryIndex(uiFirstReusableLogEntry);
    if (uiFirstReusableLogEntry == uiOldestLogEntry)
        IncrementLogEntryIndex(uiOldestLogEntry);
}

void DebugTextManager::IncrementLogEntryIndex(unsigned int &auiIndexInOut) {
    auiIndexInOut = auiIndexInOut < ARRAYSIZE(EventLog) - 1 ? auiIndexInOut + 1 : 0;
}
