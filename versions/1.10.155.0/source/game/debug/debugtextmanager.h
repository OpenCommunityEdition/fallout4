#pragma once
#include "bscore/bsspinlock.h"
#include "gamebryo/corelibs/nimain/nitmap.h"

class DebugTextManager;
class IDebugText;
class IDebugTextPage;
class TESObjectREFR;

class DebugTextManager {
public:
    struct DTPEntry {
        DTPEntry();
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
    static DebugTextManager *Instance();
    void RegisterDebugPage(const char *apPageName, IDebugTextPage *(*afCreate)(TESObjectREFR *));
    void OutputDebugPageNames();
    void NextScreenPage();
    void PreviousScreenPage();
    void NextScreenSubPage();
    void PreviousScreenSubPage();
    int QScreenSubPage();
    void SetScreenSubPage(int);
    const char *GetScreenDebugPage();
protected:
    void SetScreenDebugPage(unsigned int apScreen, int auiSubPage);
public:
    bool SetScreenDebugPage(const char *apScreen, unsigned int auiSubPage);
    const int GetScreenDebugSubPage();
    void SetScreenDebugSubPage(const int aiSubPage);
    void RenderScreenDebugPage(IDebugText *apDebugText);
    unsigned int AddTrackedDebugPage(const char *apScreen, TESObjectREFR *apReference);
    bool RemoveTrackedDebugPage(unsigned int aiPageId);
    IDebugTextPage *GetTrackedDebugPage(unsigned int aiPageId);
    unsigned int GetTrackedDebugPageCount();
    void FillTrackedPageList(unsigned int *apList);
    void AddLogEntry(unsigned int auiFormID, const char *apString);
    bool IsEventLogShown() const;
    void ToggleEventLogShown();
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
