#include "bsaudio/bsaudiomanager.h"
#include "bsaudio/bssoundhandle.h"
#include "game/interface/menus/pipboystatsmenu.h"
#include "game/interface/menus/pipboysubmenu.h"
#include "scaleform/gfx/gfx_player.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/bgsperk.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"

PipboyStatsMenu::PipboyStatsMenu(Scaleform::GFx::Value &arDataObj, Scaleform::GFx::Value &arMenuObj) : PipboySubMenu(arDataObj,
                                 arMenuObj) {}

void PipboyStatsMenu::PlayPerkSound(unsigned int aPerkID) {
    BGSSoundDescriptorForm *psndDesc = 0;
    TESForm *pform = TESForm::GetFormByNumericID(aPerkID);
    bool bResult = pform && pform->GetFormTypeAsChar() == PERK_ID;
    if (bResult)
        psndDesc = static_cast<BGSPerk *>(pform)->QSound();
    hPerkSound.Stop();
    if (psndDesc) {
        BSAudioManager::QInstance().GetSoundHandle(hPerkSound, *psndDesc, 0.0f, 16, 0);
        hPerkSound.Play();
    }
}

void PipboyStatsMenu::StopPerkSound() {
    hPerkSound.Stop();
}
