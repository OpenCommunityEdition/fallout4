#include "bsmenu/bsoverlaymenu.h"
#include "bsmenu/bsoverlayrenderinfo.h"

BSOverlayRenderInfo::BSOverlayRenderInfo() : bRendering(true) {}

BSOverlayRenderInfo::~BSOverlayRenderInfo() {}

void BSOverlayRenderInfo::SetRendering(bool abRender) {
    bRendering = abRender;
    if (spMenu)
        spMenu->SetVisible(abRender);
}

BSOverlayRenderInfo *BSOverlayMenuData::GetRenderInfo() const {
    return pRenderInfo;
}
