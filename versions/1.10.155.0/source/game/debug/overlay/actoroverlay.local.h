#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstpoint2.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/setting.h"
#include "bsmenu/bsguiwidget.h"
#include "bsmenu/ibsbuttonbar.h"
#include "bsresource/bsresourcelocation.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/debug/overlay/basicoverlay.h"
#include "game/debug/overlay/widgettabgroup.h"
#include "game/debug/overlay/xdpagesetting.h"
#include "havok/physics/internal/dynamics/solver/contact/stream/hknpstreamcontactsolverhelper.h"

class BSGUIOverlay;
class BShkbAnimationGraph;
class IBSTextWidget;

namespace {

class ActorCounter {
public:
    ActorCounter();
    BSContainer::ForEachResult operator()(const BSPointerHandle<Actor> &);
    unsigned int QVisible();
    unsigned int QDead();
    unsigned int QSleeping();
    unsigned int QAmbush();
    unsigned int QFullyEnabled();
protected:
    unsigned int Vis;
    unsigned int Dead;
    unsigned int Sleeping;
    unsigned int Ambush;
    unsigned int FullyEnabled;
};

}  // namespace

class iSelectedActorData {
public:
    iSelectedActorData(unsigned int auiWidgets);
    virtual ~iSelectedActorData();
    virtual void AddToTab(BSGUIOverlay &, WidgetTabGroup::Tab &, BSGUIWidget::Info &) = 0;
    virtual void Update(Actor *) = 0;
    IBSTextWidget *QWidget(unsigned int auiIndex);
protected:
    unsigned int AddTextWidget(BSGUIOverlay &arOverlay, WidgetTabGroup::Tab &arTab, BSGUIWidget::Info &arInfo);
    BSTArray<IBSTextWidget *> pWidgetA;
};

class LocationData : public iSelectedActorData {
public:
    enum LOCATIONDATA_WIDGETS {
        LD_WORLD,
        LD_CELL,
        LD_LOC,
        LD_FORMID,
        LD_COUNT,
    };
    LocationData();
    virtual void AddToTab(BSGUIOverlay &, WidgetTabGroup::Tab &, BSGUIWidget::Info &);
    virtual void Update(Actor *);
};

class StatsData : public iSelectedActorData {
public:
    enum STATSDATA_WIDGETS {
        SD_HEALTH,
        SD_STAMINA,
        SD_MAGICKA,
        SD_COUNT,
    };
    StatsData();
    virtual void AddToTab(BSGUIOverlay &, WidgetTabGroup::Tab &, BSGUIWidget::Info &);
    virtual void Update(Actor *);
};

class LifeStateData : public iSelectedActorData {
public:
    enum LIFESTATEDATA_WIDGETS {
        LSD_LIFESTATE,
        LSD_COUNT,
    };
    LifeStateData();
    virtual void AddToTab(BSGUIOverlay &, WidgetTabGroup::Tab &, BSGUIWidget::Info &);
    virtual void Update(Actor *);
};

namespace {

struct AnimMemoryChecker {
    AnimMemoryChecker();
    BSContainer::ForEachResult operator()(BShkbAnimationGraph &arhkbGraph);
    unsigned int uiProjectMemory;
};

}  // namespace

class ActorRow {
public:
    enum ACTOR_COLUMN {
        AC_INDEX,
        AC_NAME,
        AC_SEXRACE,
        AC_STATE,
        AC_VIS,
        AC_ANIMMEM,
        AC_COUNT,
    };
    struct ColumnData {
        unsigned int uiWidth;
        const char *pName;
    };
    static ColumnData ColumnA[6];
    static const unsigned int uiVISIBLECOLOR;
    static const unsigned int uiCULLEDCOLOR;
    ActorRow(BSGUIOverlay &, WidgetTabGroup::Tab &, BSGUIWidget::Info &);
    void Update(bool abSelected, Actor *apActor, int aiIndex);
    void ShowHide(bool abTF);
    IBSTextWidget *GetWidget(ACTOR_COLUMN);
protected:
    void SetIndex(int, bool);
    void SetName(Actor *apActor);
    void SetRaceSex(Actor *);
    void SetState(Actor *apActor);
    void SetVis(Actor *);
    void SetAnimMem(Actor *);
    void RemoveAll(BSGUIOverlay &, WidgetTabGroup::Tab &);
    IBSTextWidget *pWidgetA[6];
};

class ActorsTab : public WidgetTabGroup::Tab {
public:
    class DataUpdater {
        DataUpdater(const DataUpdater &);
        DataUpdater();
    public:
        DataUpdater(Actor *apActor);
        BSContainer::ForEachResult operator()(iSelectedActorData *apData);
    protected:
        Actor *pActor;
    };
    static const unsigned int uiHEADERCOLOR;
    static const unsigned int uiBUTTONCOUNT;
    static const int iACTORSPERPAGE;
    static const int iMINFRAMEOFFSET;
    ActorsTab(BSGUIOverlay &, BSGUIWidget::Info &, const BSTArray<BSPointerHandle<Actor> > *, const char *);
    virtual ~ActorsTab();
    virtual void Update(bool);
    virtual bool ProcessInput(BasicOverlay *apOverlay, const BSFixedString &arEvent);
protected:
    void UpdateSelected(Actor *apActor);
    unsigned int Add(BSGUIOverlay &arOverlay, iSelectedActorData *apData, BSGUIWidget::Info &arInfo);
    void SendToConsole();
    bool AdjustSelection(BSGUIOverlay &arOverlay, int aiAdjust);
    void SetActorCount();
    static void BarButtonCallback(const IBSButtonBar::PressResult &arResult);
    bool TryActorClick(BasicOverlay *apOverlay);
private:
    static const char *pButtonNameA[5];
    void CalcStartIndex();
    void ClampSelection();
protected:
    const char *pName;
    IBSTextWidget *pTotalActors;
    BSTArray<ActorRow *> ActorRowA;
    BSTArray<iSelectedActorData *> SelectedActorDataA;
    BSTArray<IBSButtonBar::ButtonDefinition> BarButtonA;
    const BSTArray<BSPointerHandle<Actor> > *pActorArray;
    IBSButtonBar *pButtonBar;
    unsigned int uiActorSpecY;
    int iStartIndex;
    int iSelection;
    BSTPoint2<unsigned int> ListPos;
    BSTPoint2<unsigned int> ListSize;
};

class HighActorsTab : public ActorsTab {
public:
    HighActorsTab(BSGUIOverlay &, BSGUIWidget::Info &, const BSTArray<BSPointerHandle<Actor> > *);
    virtual void Update(bool);
protected:
    IBSTextWidget *pDeadActors;
    IBSTextWidget *pSleepingActors;
    IBSTextWidget *pAmbushActors;
    IBSTextWidget *pVisibleActors;
    IBSTextWidget *pFullyEnabledActors;
    LocationData Location;
    StatsData Stats;
    LifeStateData LifeState;
};

class MiddleHighActorsTab : public ActorsTab {
public:
    MiddleHighActorsTab(BSGUIOverlay &arOverlay, BSGUIWidget::Info &arInfo, const BSTArray<BSPointerHandle<Actor> > *apActorArray);
protected:
    LocationData Location;
    StatsData Stats;
    LifeStateData LifeState;
};

class MiddleLowActorsTab : public ActorsTab {
public:
    MiddleLowActorsTab(BSGUIOverlay &arOverlay, BSGUIWidget::Info &arInfo, const BSTArray<BSPointerHandle<Actor> > *apActorArray);
protected:
    LocationData Location;
};

class LowActorsTab : public ActorsTab {
public:
    LowActorsTab(BSGUIOverlay &arOverlay, BSGUIWidget::Info &arInfo, const BSTArray<BSPointerHandle<Actor> > *apActorArray);
protected:
    LocationData Location;
};

class CombatActorsTab : public ActorsTab {
public:
    CombatActorsTab(BSGUIOverlay &arOverlay, BSGUIWidget::Info &arInfo, const BSTArray<BSPointerHandle<Actor> > *apActorArray);
};

class ActorsOverlay : public BasicOverlay {
public:
    enum TABID {
        T_HIGH,
        T_MIDDLEHIGH,
        T_MIDDLELOW,
        T_LOW,
        T_COMBAT,
        T_COUNT,
    };
    ActorsOverlay();
    virtual ~ActorsOverlay();
    virtual void Update();
    static const BSFixedString NameS;
    static SettingT<DPageSettingCollection> iStartPosX;
    static SettingT<DPageSettingCollection> iStartPosY;
    static SettingT<DPageSettingCollection> bMinimizedINI;
    WidgetTabGroup::Tab *QCurrentTab() const;
    TABID QCurrentTabIndex() const;
protected:
    static BasicOverlay::CInfo CreateInfo;
    static const unsigned int uiREGWIDTH;
    static const unsigned int uiREGHEIGHT;
    static const unsigned int uiLEFTX;
    static SettingT<DPageSettingCollection> fUpdateRate;
    static SettingT<DPageSettingCollection> uiCurrentTab;
    static SettingT<DPageSettingCollection> uiMaxActors;
    virtual void DoSetPosition();
    virtual void ProcessInput(const BSFixedString &arEvent);
    virtual void ShowHide();
    virtual void CalcDimensions(BSTPoint2<unsigned int> &arSize);
    virtual void SetCurrentTab(unsigned int auiIndex);
    void SetActorCount(unsigned int, unsigned int);
    void ForceUpdate();
private:
    static const char *pTabNameA[5];
    bool AdvanceTimer();
    static unsigned int CalcLiveActors();
protected:
    IBSTextWidget *pHighActors;
    WidgetTabGroup *pTabGroup;
    float fUpdateTimer;
};
