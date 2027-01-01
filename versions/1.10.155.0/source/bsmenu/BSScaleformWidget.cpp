#include "bsmenu/bsguioverlay.h"
#include "bsmenu/bsguiwidget.h"
#include "bsmenu/bsoverlayrenderinfo.h"
#include "bsmenu/bsscaleformwidget.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/kernel/sf_refcount.h"

BSScaleformWidget::BSScaleformWidget(BSGUIWidget *apWidget) : pWidget(apWidget) {}

bool BSScaleformWidget::GetOverlayMovie(Scaleform::Ptr<Scaleform::GFx::Movie> &aspMovie) const {
    aspMovie = 0;
    if (pWidget->QOverlay() && pWidget->QOverlay()->QRenderInfo())
        pWidget->QOverlay()->QRenderInfo()->GetMovie(aspMovie);
    return aspMovie != 0;
}
