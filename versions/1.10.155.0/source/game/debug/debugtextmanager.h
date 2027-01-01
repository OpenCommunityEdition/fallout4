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
        char pName[64];  // 0x0
        IDebugTextPage * (*pfCreateFunction)(TESObjectREFR *);  // 0x40
    };
    struct EventLogEntry {
        unsigned int uiFormID;  // 0x0
        const char * pString;  // 0x8
    };
    typedef IDebugTextPage * (*DTPCreationFunction)(TESObjectREFR *);
    typedef void (*PrintLineFunction)(const char *, ...);
    static void Initialize();
    static void Shutdown();
    static DebugTextManager * Instance();
    void RegisterDebugPage(const char * apPageName, IDebugTextPage * (*afCreate)(TESObjectREFR *));
    void OutputDebugPageNames();
    void NextScreenPage();
    void PreviousScreenPage();
    void NextScreenSubPage();
    void PreviousScreenSubPage();
    int QScreenSubPage();
    void SetScreenSubPage(int);
    const char * GetScreenDebugPage();
protected:
    void SetScreenDebugPage(unsigned int apScreen, int auiSubPage);
public:
    bool SetScreenDebugPage(const char * apScreen, unsigned int auiSubPage);
    const int GetScreenDebugSubPage();
    void SetScreenDebugSubPage(const int aiSubPage);
    void RenderScreenDebugPage(IDebugText * apDebugText);
    unsigned int AddTrackedDebugPage(const char * apScreen, TESObjectREFR * apReference);
    bool RemoveTrackedDebugPage(unsigned int aiPageId);
    IDebugTextPage * GetTrackedDebugPage(unsigned int aiPageId);
    unsigned int GetTrackedDebugPageCount();
    void FillTrackedPageList(unsigned int * apList);
    void AddLogEntry(unsigned int auiFormID, const char * apString);
    bool IsEventLogShown() const;
    void ToggleEventLogShown();
protected:
    DebugTextManager();
    ~DebugTextManager();
    int FindPageIndex(const char * apPage);
    void IncrementLogEntryIndex(unsigned int & auiIndexInOut);
    static const int MAX_PAGES;
    static const int MAX_PAGE_NAME;
    static DebugTextManager * s_pInstance;
    unsigned int iCurrentGlobalId;  // 0x0
    NiTMap<unsigned int, IDebugTextPage *> TrackedDebugPages;  // 0x8
    unsigned int uiNumPages;  // 0x28
    unsigned int uiScreenPage;  // 0x2c
    int iScreenSubPage;  // 0x30
    DebugTextManager::DTPEntry RegisteredPages[64];  // 0x38
    BSSpinLock LogLock;  // 0x1238
    DebugTextManager::EventLogEntry EventLog[128];  // 0x1240
    unsigned int uiOldestLogEntry;  // 0x1a40
    unsigned int uiFirstReusableLogEntry;  // 0x1a44
    bool bIsEventLogShown;  // 0x1a48
};
