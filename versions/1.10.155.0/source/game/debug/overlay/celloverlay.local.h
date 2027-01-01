#pragma once
#include "bscore/bstarray.h"
#include "bscore/bstpoint2.h"
#include "bsmain/setting.h"
#include "bsmenu/bsguiwidget.h"
#include "bsmenu/ibsbuttonbar.h"
#include "bssystem/bsfixedstring.h"
#include "game/debug/overlay/basicoverlay.h"
#include "game/debug/overlay/xdpagesetting.h"

class BSGUIOverlay;
class IBSGraphWidget;
class IBSTextWidget;
class TESObjectCELL;

namespace {

class ActorRadar {
public:
    ActorRadar(BSGUIOverlay &arOverlay, const BSGUIWidget::Info &arInfo);
    void SetPosition(const BSTPoint2<float> &arPos);
    void Update(const BSTPoint2<float> &);
    void ShowHide(bool abShow);
protected:
    IBSGraphWidget *pRadar;
    BSTArray<BSTPoint2<float> > ActorPointA;
    BSTPoint2<float> RadarDims;
    BSTPoint2<float> Position;
};

class IntCellData {
public:
    IntCellData(BSGUIOverlay &, const BSGUIWidget::Info &);
    void Update(TESObjectCELL *);
    void ShowHide(bool abShow);
protected:
    IBSTextWidget *pCellName;
    IBSTextWidget *pObjs;
};

class ExtCellData {
public:
    ExtCellData(BSGUIOverlay &, const BSGUIWidget::Info &);
    void Update(TESObjectCELL *);
    void ShowHide(bool abShow);
protected:
    IBSTextWidget *pObjs;
};

}  // namespace

class CellOverlay : public BasicOverlay {
public:
    CellOverlay();
    virtual ~CellOverlay();
    virtual void Update();
    virtual void ShowHide();
    static const BSFixedString NameS;
    static SettingT<DPageSettingCollection> iStartPosX;
    static SettingT<DPageSettingCollection> iStartPosY;
    static SettingT<DPageSettingCollection> bMinimizedINI;
protected:
    static BasicOverlay::CInfo CreateInfo;
    static const unsigned int uiREGWIDTH;
    static const unsigned int uiREGHEIGHT;
    static const unsigned int uiLEFTX;
    static const unsigned int uiRADARHEIGHT;
    static const unsigned int uiNUMINTCELLS;
    static const unsigned int uiNUMEXTCELLS;
    static SettingT<DPageSettingCollection> fUpdateRate;
    virtual void DoSetPosition();
    void SetCellCount(unsigned int, unsigned int);
    void ForceUpdate();
    void ToggleRadar();
    static bool InRange(int aiX, int aiY);
    static void BarButtonCallback(const IBSButtonBar::PressResult &arResult);
    void RedoGridIfChanged(int, int);
    bool AdvanceTimer();
    IBSTextWidget *pExtCells;
    IBSTextWidget *pIntCells;
    IBSTextWidget *pCells;
    ExtCellData *pExtCellA[49];
    IntCellData *pIntCellA[7];
    ActorRadar *pRadar;
    IBSTextWidget *XCoordA[7];
    IBSTextWidget *YCoordA[7];
    BSTArray<IBSButtonBar::ButtonDefinition> BarButtonA;
    IBSButtonBar *pButtonBar;
    float fUpdateTimer;
    int iCenterX;
    int iCenterY;
    bool bRadarOn;
};
