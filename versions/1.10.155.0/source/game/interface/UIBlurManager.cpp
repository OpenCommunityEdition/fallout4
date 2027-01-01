#include "bscore/bstevent.h"
#include "bsmenu/ui.h"
#include "game/interface/uiblurmanager.h"
#include "shared/tesforms/world/imagespacemodifierinstance.h"

BSEventNotifyControl UIBlurManager::ProcessEvent(const BlurEvent &arEvent, BSTEventSource<BlurEvent> *) {
    switch (arEvent.eEventType) {
    case BlurEvent::Increment:
        if (!uiBlurCount)
            ImageSpaceModifierInstanceForm::Trigger(pBlurEffect, 1.0f, 0);
        ++uiBlurCount;
        break;
    case BlurEvent::Decrement:
        if (uiBlurCount && !--uiBlurCount)
            ImageSpaceModifierInstanceForm::Stop(pBlurEffect);
        break;
    }
    return Continue;
}

void UIBlurManager::IncrementBlurCount() {
    if (uiBlurCount == 0)
        ImageSpaceModifierInstanceForm::Trigger(pBlurEffect, 1.0f, 0);
    ++uiBlurCount;
}

void UIBlurManager::DecrementBlurCount() {
    if (uiBlurCount) {
        uiBlurCount--;
        if (!uiBlurCount)
            ImageSpaceModifierInstanceForm::Stop(pBlurEffect);
    }
}

void UIBlurManager::StartSaveGame() {
    ImageSpaceModifierInstanceForm::Stop(pBlurEffect);
}

void UIBlurManager::EndSaveGame() {
    if (uiBlurCount > 0)
        ImageSpaceModifierInstanceForm::Trigger(pBlurEffect, 1.0f, 0);
}
