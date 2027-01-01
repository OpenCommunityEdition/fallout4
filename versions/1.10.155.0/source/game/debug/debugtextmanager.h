#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/memorycontexttracker.h"
#include "gamebryo/corelibs/nimain/nitmap.h"

#undef BS_FILE
#ifdef BS_ALT_DEBUGTEXTMANAGER   // the debug pages found this header by another path
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\debug\\debugtextpages\\../DebugTextManager.h"
#else
#define BS_FILE "g:\\_F4\\Code\\GameSln\\Game/Debug/DebugTextManager.h"
#endif

class DebugTextManager;
class IDebugText;
class IDebugTextPage;
class TESObjectREFR;

class DebugTextManager {
public:
    struct DTPEntry {
        DTPEntry() : pfCreateFunction(nullptr) {}
        char pName[64];
        IDebugTextPage *(*pfCreateFunction)(TESObjectREFR *);
    };
    struct EventLogEntry {
        unsigned int uiFormID;
        const char *pString;
    };
    typedef IDebugTextPage *(*DTPCreationFunction)(TESObjectREFR *);
    typedef void (*PrintLineFunction)(const char *, ...);
    static void Initialize();
    static void Shutdown();

    static DebugTextManager *Instance() {
        AutoMemContext context(MC_DEBUG_SYSTEM, true, BS_FILE, 39);
        if (!s_pInstance)
            Initialize();
        return s_pInstance;
    }

    void RegisterDebugPage(const char *apPageName, IDebugTextPage *(*afCreate)(TESObjectREFR *));
    void OutputDebugPageNames();
    void NextScreenPage();
    void PreviousScreenPage();
    void NextScreenSubPage();
    void PreviousScreenSubPage();
    int QScreenSubPage() { return iScreenSubPage; }
    void SetScreenSubPage(int);
    const char *GetScreenDebugPage() { return RegisteredPages[uiScreenPage].pName; }
protected:
    void SetScreenDebugPage(unsigned int apScreen, int auiSubPage);
public:
    bool SetScreenDebugPage(const char *apScreen, unsigned int auiSubPage);
    const int GetScreenDebugSubPage() { return iScreenSubPage; }
    void SetScreenDebugSubPage(const int aiSubPage) { iScreenSubPage = aiSubPage; }
    void RenderScreenDebugPage(IDebugText *apDebugText);
    unsigned int AddTrackedDebugPage(const char *apScreen, TESObjectREFR *apReference);
    bool RemoveTrackedDebugPage(unsigned int aiPageId);
    IDebugTextPage *GetTrackedDebugPage(unsigned int aiPageId);
    unsigned int GetTrackedDebugPageCount();
    void FillTrackedPageList(unsigned int *apList);
    void AddLogEntry(unsigned int auiFormID, const char *apString);
    bool IsEventLogShown() const { return bIsEventLogShown; }
    void ToggleEventLogShown() { bIsEventLogShown = !bIsEventLogShown; }
protected:
    DebugTextManager();
    ~DebugTextManager();
    int FindPageIndex(const char *apPage);
    void IncrementLogEntryIndex(unsigned int &auiIndexInOut);
    static const int MAX_PAGES;
    static const int MAX_PAGE_NAME;
    static DebugTextManager *s_pInstance;
    unsigned int iCurrentGlobalId;
    NiTMap<unsigned int, IDebugTextPage *> TrackedDebugPages;
    unsigned int uiNumPages;
    unsigned int uiScreenPage;
    int iScreenSubPage;
    DebugTextManager::DTPEntry RegisteredPages[64];
    BSSpinLock LogLock;
    DebugTextManager::EventLogEntry EventLog[128];
    unsigned int uiOldestLogEntry;
    unsigned int uiFirstReusableLogEntry;
    bool bIsEventLogShown;
};
