#pragma once
#include "bscore/bstarray.h"
#include "bscore/bstpoint2.h"
#include "bsmenu/bsguioverlay.h"
#include "bsmenu/ibsbuttonbar.h"
#include "bssystem/bsfixedstring.h"

// A debug overlay with a title and buttons to move, minimize and close it. Only the beta has it.
#ifdef BETAVERSION
class BasicOverlay : public BSGUIOverlay {
public:
    struct CInfo : public BSGUIOverlay::Info {
        CInfo(const BSFixedString &arName, const BSTPoint2<unsigned int> &arPos, const BSTPoint2<unsigned int> &arSize)
            : BSGUIOverlay::Info(arPos, arSize), Name(arName), bMinimized(false), bShowName(true) {}

        BSFixedString Name;
        bool bMinimized;
        bool bShowName;
    };

    BasicOverlay(const BasicOverlay::CInfo &arInfo);
    virtual ~BasicOverlay();
    virtual void Update();
    virtual void SetCurrentTab(unsigned int) {}
    bool QMinimized() const { return bMinimized; }
    const BSTPoint2<unsigned int> &QSize() const { return Size; }
protected:
    void DoMove();
    bool ToggleMinimize();
    void SetMinimized(bool abTF) { bMinimized = abTF; }
    virtual void ToggleMove();
    virtual void ProcessInput(const BSFixedString &arEvent);
    virtual void ShowHide() {}
    virtual void CalcDimensions(BSTPoint2<unsigned int> &arSize);
    virtual void DoClose();
    void SetSize();

    void NewSize(const BSTPoint2<unsigned int> &auiNew) {
        Size = auiNew;
        SetSize();
    }

    void SetControlButtonCallback(IBSButtonBar::PressCallback &arpCallback);
    static void ControlButtonCallback(const IBSButtonBar::PressResult &arResult);
    static BSTPoint2<unsigned int> GetCursorPos();
    virtual void DoSetDimensions();
public:
    static const unsigned int uiBUTTONH = 20;
    static const unsigned int uiTITLEBARBUTTONW = 20;
    static const unsigned int uiMINHEIGHT = 20;
    static const unsigned int uiFONTSIZE = 10;
protected:
    BSTArray<IBSButtonBar::ButtonDefinition> ControlButtons;
    BSTPoint2<unsigned int> OldPos;
    IBSButtonBar *pControlBar;
    unsigned int uiIndex;
private:
    BSTPoint2<unsigned int> Size;
    bool bMinimized;
    bool bMove;
};
#endif
