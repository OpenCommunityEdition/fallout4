#pragma once
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/kernel/sf_refcount.h"

class BSGUIWidget;
namespace Scaleform { namespace GFx { class Movie; }}

class BSScaleformWidget {
public:
    BSScaleformWidget(BSGUIWidget *apWidget);
    ~BSScaleformWidget();
    bool Show(const char *apSymbolName);
    bool Hide();
    bool GetOverlayObj(Scaleform::GFx::Value &arOverlayObj) const;
    Scaleform::GFx::Value &GetWidgetObj() { return WidgetObj; }
    bool GetWidgetObj(Scaleform::GFx::Value &arWidgetObj) const;
    bool GetOverlayMovie(Scaleform::Ptr<Scaleform::GFx::Movie> &aspMovie) const;
    bool IsValid() const;
private:
    BSGUIWidget *pWidget;
    Scaleform::GFx::Value WidgetObj;
};
