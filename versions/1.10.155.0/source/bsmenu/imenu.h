#pragma once
#include "bscore/bscoremath.h"
#include "bsdevices/bsinputevent.h"
#include "bsdevices/usereventdefines.h"
#include "bsmenu/swftocodefunctionhandler.h"
#include "bssystem/bsfixedstring.h"
#include "game/gameenums.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/kernel/sf_refcount.h"

class ButtonEvent;
class IUIMessageData;
class InputEvent;
class UIMessage;
template <class T> class NiRect;
namespace Scaleform { namespace GFx { class Movie; }}

class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage & arMessage);
    virtual void AdvanceMovie(float, unsigned __int64);
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual bool PassesRenderConditionText(MENU_RENDER_CONTEXT aeReason, const BSFixedString & arCustomRendererName) const;
    virtual void SetIsTopButtonBar(bool abIsTopButtonBar);
    virtual void OnMenuStackChanged(const BSFixedString & arTopMenuName, bool abPassesTopMenuTest);
    virtual void OnMenuDisplayStateChanged();
    virtual void OnAddedToMenuStack();
    virtual void OnRemovedFromMenuStack();
    virtual bool CanAdvanceMovie(bool abPauseMenuShowing) const;
    virtual bool CanHandleWhenDisabled(const ButtonEvent *);
    virtual bool OnButtonEventRelease(const BSFixedString &);
private:
    virtual bool CacheShaderFXQuadsForRenderer_Impl();
public:
    virtual void TransferCachedShaderFXQuadsForRenderer(const BSFixedString & arRendererName);
    virtual void SetViewportRect(const NiRect<float> & arViewportRect);
    IMenu();
    virtual ~IMenu();
    unsigned char QPriority() const;
    UserEvents::INPUT_CONTEXT_ID QInputContext() const;
    void DoAdvanceMovie(float afTimeDelta);
    void RefreshPlatform();
    void OnSetSafeRect();
    void SetMenuCodeObject(Scaleform::GFx::Movie & arMovie, const char * apMenuObjPath);
    void ReleaseMenuCodeObject();
    void SetCaptureThreadID();
    void DisplayMenu(bool abRenderMenu);
    void ShutdownRendering();
    bool IsShutdownRenderingComplete();
    bool CheckFlags(unsigned int auiFlags) const;
    void SetFlag(unsigned int auiFlag);
    void ClearFlag(unsigned int auiFlag);
    void UpdateFlag(unsigned int auiFlag, bool aOn);
    unsigned int QMenuFlags() const;
    void ReleaseMenu();
    void Set3DRendererName(const BSFixedString & arName);
    const BSFixedString & Get3DRendererName() const;
    void SetMenuName(const BSFixedString & arMenuName);
    const BSFixedString & QMenuName() const;
    void SetPassesTopMenuTest(bool abPassesTopMenuTest);
    bool QPassesTopMenuTest() const;
    bool IsMenuDisplayEnabled() const;
    void SetMenuCanBeVisible(bool abMenuCanBeVisible);
    bool QMenuCanBeVisible() const;
    virtual bool ShouldHandleEvent(const InputEvent * apEvent);
    virtual void HandleEvent(const ButtonEvent * apEvent);
    void CacheShaderFXQuadsForRenderer();
    bool QHasDoneFirstAdvanceMovie() const;
protected:
    UI_MESSAGE_RESULTS ProcessScaleformEvent(Scaleform::GFx::Movie * apMovie, const IUIMessageData * apData);
    Scaleform::GFx::Value MenuObj;  // 0x20
    Scaleform::Ptr<Scaleform::GFx::Movie> pUIMovie;  // 0x40
private:
    BSFixedString CustomRendererName;  // 0x48
    BSFixedString MenuName;  // 0x50
    unsigned int uiMenuFlags;  // 0x58
    BSTAtomicValue<unsigned int> AdvanceWithoutRenderCount;  // 0x5c
    bool bPassesTopMenuTest;  // 0x60
    bool bMenuCanBeVisible;  // 0x61
    bool bHasQuadsForCumstomRenderer;  // 0x62
    bool bHasDoneFirstAdvanceMovie;  // 0x63
protected:
    unsigned char ucDepthPriority;  // 0x64
    UserEvents::INPUT_CONTEXT_ID eInputContext;  // 0x68
};
