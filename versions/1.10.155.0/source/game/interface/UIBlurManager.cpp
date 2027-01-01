#include "game/interface/uiblurmanager.h"
#include "shared/tesforms/world/imagespacemodifierinstance.h"

void UIBlurManager::IncrementBlurCount() {
    if (uiBlurCount == 0)
        ImageSpaceModifierInstanceForm::Trigger(pBlurEffect, 1.0f, 0);
    ++uiBlurCount;
}

void UIBlurManager::StartSaveGame() {
    ImageSpaceModifierInstanceForm::Stop(pBlurEffect);
}

void UIBlurManager::EndSaveGame() {
    if (uiBlurCount > 0)
        ImageSpaceModifierInstanceForm::Trigger(pBlurEffect, 1.0f, 0);
}
