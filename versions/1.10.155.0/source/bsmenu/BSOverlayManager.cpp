#include "bsmenu/bsguioverlay.h"
#include "bsmenu/bsoverlaymanager.h"

void BSOverlayManager::SetRenderOverlays(bool abRender) {
    RenderInfo.SetRendering(abRender);
}

void BSOverlayManager::ClearOverlayFocus() {
    if (spFocusedOverlay)
        SetFocusedOverlay(0);
}
