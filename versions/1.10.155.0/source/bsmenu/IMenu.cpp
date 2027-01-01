#include "bsdevices/bsinputevent.h"
#include "bsmenu/imenu.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/kernel/sf_memoryheap.h"

namespace Scaleform { void *GetCurrentThreadId(); }

void IMenu::OnAddedToMenuStack() {
    uiMenuFlags |= 0x40;
    OnMenuDisplayStateChanged();
}

void IMenu::OnRemovedFromMenuStack() {
    uiMenuFlags &= ~0x40;
    OnMenuDisplayStateChanged();
}

void IMenu::UpdateFlag(unsigned int auiFlag, bool aOn) {
    if (aOn)
        uiMenuFlags |= auiFlag;
    else
        uiMenuFlags &= ~auiFlag;
}

void IMenu::SetPassesTopMenuTest(bool abPassesTopMenuTest) {
    if (bPassesTopMenuTest != abPassesTopMenuTest) {
        bPassesTopMenuTest = abPassesTopMenuTest;
        OnMenuDisplayStateChanged();
    }
}

void IMenu::SetMenuCanBeVisible(bool abMenuCanBeVisible) {
    if (bMenuCanBeVisible != abMenuCanBeVisible) {
        bMenuCanBeVisible = abMenuCanBeVisible;
        OnMenuDisplayStateChanged();
    }
}

bool IMenu::IsMenuDisplayEnabled() const {
    return bPassesTopMenuTest && bMenuCanBeVisible;
}

bool IMenu::CanAdvanceMovie(bool abPauseMenuShowing) const {
    return !abPauseMenuShowing || ucDepthPriority >= 11 || (uiMenuFlags & 0x100000) > 0;
}

void IMenu::ShutdownRendering() {
    if (pUIMovie)
        pUIMovie->ShutdownRendering(false);
}

bool IMenu::IsShutdownRenderingComplete() {
    if (pUIMovie)
        return pUIMovie->IsShutdownRenderingComplete();
    return true;
}

bool IMenu::CanHandleWhenDisabled(const ButtonEvent *apButtonEvent) {
    return false;
}

void IMenu::SetCaptureThreadID() {
    if (pUIMovie) {
        pUIMovie->SetCaptureThread(Scaleform::GetCurrentThreadId());
        pUIMovie->GetHeap()->AssignToCurrentThread();
    }
}

void IMenu::CacheShaderFXQuadsForRenderer() {
    bHasQuadsForCumstomRenderer = CacheShaderFXQuadsForRenderer_Impl();
}

void IMenu::SetMenuCodeObject(Scaleform::GFx::Movie &arMovie, const char *apMenuObjPath) {
    arMovie.GetVariable(&MenuObj, apMenuObjPath);
    RegisterCodeObject(arMovie, MenuObj);
}
