#include "bscore/bstevent.h"
#include "bsmenu/ui.h"
#include "game/interface/hudscreenmodel.h"
#include "game/interface/interface3drenderer.h"

Interface3D::Renderer *HUDScreenModel::GetRenderer() {
    return Interface3D::Renderer::GetByName(CustomRendererName);
}

BSEventNotifyControl HUDScreenModel::ProcessEvent(const UIAdvanceMenusFunctionCompleteEvent &arUIAdvanceMenusFunctionCompleteEvent,
                                                  BSTEventSource<UIAdvanceMenusFunctionCompleteEvent> *apTEventSource) {
    Interface3D::Renderer *pByName = Interface3D::Renderer::GetByName(CustomRendererName);
    if (pByName) {
        bool bCustomRendererHasQuads = UI::QInstance().CustomRendererHasQuads(CustomRendererName);
        if (bCustomRendererHasQuads != pByName->QEnabled()) {
            if (bCustomRendererHasQuads)
                pByName->Enable(false);
            else
                pByName->Disable();
        }
    }
    return Continue;
}
