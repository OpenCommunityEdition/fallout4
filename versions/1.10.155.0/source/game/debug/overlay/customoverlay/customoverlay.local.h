#pragma once
#include <functional>
#include <memory>
#include "bscore/bsprecisiontimer.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstpoint2.h"
#include "bscore/bstsingleton.h"
#include "bsmenu/ibsbuttonbar.h"
#include "bssystem/bsfixedstring.h"
#include "game/debug/overlay/basicoverlay.h"
#include "game/debug/overlay/customoverlay/customoverlay.h"
#include "game/debug/overlay/customoverlay/customoverlaycontrols.h"
#include "sdk/jsoncpp/include/json/json.h"

class IBSTextWidget;
class TESForm;

namespace CustomOverlay { namespace {

class CustomOverlayImpl : public ICustomOverlay {
    CustomOverlayImpl(const CustomOverlayImpl &);
public:
    CustomOverlayImpl();
    virtual ~CustomOverlayImpl();
    void Initialize(const char *, std::function<TESForm * __cdecl(void)>, const Json::Value &, std::function<void __cdecl(char const *)>);
    virtual unsigned int GetOverlayID() const;
    TESForm *GetCurrentContext() const;
    TESForm *GetRootContext() const;
    void SetContext(std::function<TESForm * __cdecl(void)>);
    void SetOverlayID(unsigned int auiNewID);
    void CloseAndDelete();
    const BSFixedString &QValidationString() const;
    void OutputError(const char *asError);
    static const BSFixedString sOverlayTypeC;
protected:
    virtual void Update();
    virtual void ShowHide();
    virtual void DoClose();
    virtual void DoSetDimensions();
private:
    CustomOverlayImpl &operator=(const CustomOverlayImpl &);
    unsigned int GetTitleBarWidth() const;
    unsigned int GetDesiredMinimumWidth() const;
    void ReloadLayout();
    void LoadLayout(const Json::Value &);
    void UpdateTitle();
    void RefreshSizeFromChild(bool);
    TESForm *GetCurrentContextImpl();
    static void CustomTitleBarButtonCallback(const IBSButtonBar::PressResult &arResult);
    static const float fDefaultRefreshRateSeconds;
    static const unsigned int uiWindowTopC;
    static const unsigned int uiWindowLeftC;
    static const BSTPoint2<unsigned int> WindowPosC;
    static const unsigned int uiWindowHeightC;
    static const unsigned int uiWindowWidthC;
    static const BSTPoint2<unsigned int> WindowSizeC;
    static const BasicOverlay::CInfo DefaultOverlayInfoC;
    static const unsigned int uiFontSizeC;
    static const unsigned int uiTitleTopC;
    static const unsigned int uiTitleHeightC;
    static const unsigned int uiReloadBtnIDC;
    static const unsigned int uiReloadButtonTopC;
    static const unsigned int uiReloadButtonLeftC;
    static const BSTPoint2<unsigned int> ReloadButtonPosC;
    static const unsigned int uiReloadButtonHeightC;
    static const unsigned int uiReloadButtonWidthC;
    static const BSTPoint2<unsigned int> ReloadButtonSizeC;
    BSFixedString sLayoutFile;
    TESForm *pContextCache;
    std::function<void __cdecl(char const *)> OutputErrorImpl;
    unsigned int uiOverlayID;
    unsigned int uiTitleTextWidth;
    BSPrecisionTimer RefreshTimer;
    bool bForceRefresh;
    mutable BSSpinLock ContextFuncLock;
    std::function<TESForm * __cdecl(void)> GetRootContextImpl;
    BSFixedString sContextString;
    BSFixedString sValidationString;
    BSFixedStringCS sTitleText;
    unsigned int uiJsonWidth;
    unsigned int uiJsonHeight;
    float fRefreshRateMS;
    IBSTextWidget *pTitle;
    BSTArray<IBSButtonBar::ButtonDefinition> CustomTitleButtonsA;
    IBSButtonBar *pCustomTitleButtonBar;
    std::unique_ptr<BaseControl, std::default_delete<BaseControl> > pChildControl;
};

class OverlayMap : public BSTSingletonImplicit<OverlayMap> {
public:
    OverlayMap();
    unsigned int AddOverlay(CustomOverlayImpl *);
    void RemoveOverlay(CustomOverlayImpl *);

    template <class T>
    void RunOnOverlay(unsigned int auiOverlayID, const T &aFunction);

private:
    unsigned int CalculateNextID();
    BSSpinLock DataLock;
    BSTHashMap<unsigned int, CustomOverlayImpl *> OpenOverlaysMap;
    unsigned int uiNextID;
};

}}  // namespace CustomOverlay
