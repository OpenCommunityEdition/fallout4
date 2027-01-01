#pragma once
#include "bsmenu/iuimessagedata.h"
#include "scaleform/kernel/sf_refcount.h"

class BSGUIOverlay;
class BSOverlayMenu;
class BSOverlayRenderInfo;
namespace Scaleform { namespace GFx { class Movie; }}

class BSOverlayRenderInfo {
public:
    BSOverlayRenderInfo();
    ~BSOverlayRenderInfo();
    void SetMenu(const Scaleform::Ptr<BSOverlayMenu> & aspMenu);
    bool GetMenu(Scaleform::Ptr<BSOverlayMenu> & aspMenu) const;
    bool GetMovie(Scaleform::Ptr<Scaleform::GFx::Movie> & aspMovie) const;
    void SetRendering(bool abRender);
    bool QRendering() const;
    void SetOverlaysShown(bool abOverlaysShown);
    bool ShowOverlay(BSGUIOverlay & arOverlay);
    bool HideOverlay(BSGUIOverlay & arOverlay);
    void SetOverlayFocus(BSGUIOverlay & arOverlay, bool abHasFocus);
private:
    Scaleform::Ptr<BSOverlayMenu> spMenu;  // 0x0
    bool bRendering;  // 0x8
};

class BSOverlayMenuData : public IUIMessageData {
public:
    BSOverlayMenuData(BSOverlayRenderInfo * apRenderInfo) : pRenderInfo(apRenderInfo) {}
    BSOverlayRenderInfo * GetRenderInfo() const;
private:
    BSOverlayRenderInfo * pRenderInfo;  // 0x18
};
