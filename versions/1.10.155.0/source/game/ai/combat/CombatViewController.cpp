#include "game/ai/actor.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatevents.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatviewcontroller.h"
#include "game/ai/combat/projectile.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#ifdef BETAVERSION
#include "game/ai/combat/combatdebugtext.h"
#endif

namespace {

AutoRegisterCombatObject<CombatViewControllerStandard> registerCombatViewControllerStandard;
AutoRegisterCombatObject<CombatViewControllerGlance> registerCombatViewControllerGlance;
AutoRegisterCombatObject<CombatViewControllerPath> registerCombatViewControllerPath;

}  // namespace

void CombatViewController::Update() {
}

void CombatViewController::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveData(&ViewLocation, sizeof(ViewLocation), 0);
    apSaveGameBuffer->SaveDataEndian(&ePriority, sizeof(ePriority), sizeof(ePriority), 0);
    Flags.SaveGame(apSaveGameBuffer);
}

void CombatViewController::FinishLoadGame(BGSLoadGameBuffer *) {
}

#ifdef BETAVERSION
void CombatViewController::DisplayDebugText(const CombatDebugText &arDebugText) const {
    arDebugText.Print("ViewController: ");
    DisplayDebugTextInternal(arDebugText);
    arDebugText.FlushLine();
}

void CombatViewControllerStandard::DisplayDebugText(const CombatDebugText &arDebugText) const {
    arDebugText.Print("StandardViewController: ");
    DisplayDebugTextInternal(arDebugText);
    arDebugText.FlushLine();
}
#endif

void CombatViewControllerGlance::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    CombatViewController::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveFormID(hRef, 0);
    Timer.SaveGame(apSaveGameBuffer);
}

void CombatViewControllerPath::ProcessEvent(const CombatPathStateChangeEvent &arEvent) {
    if (arEvent.QNewState() == 2)
        Flags.Set(2, false);
    else if (arEvent.QOldState() >= 1 && arEvent.QOldState() <= 4 && arEvent.QNewState() >= 5) {
        Timer.Clear();
        Flags.Set(2, true);
    }
}

void CombatViewControllerPath::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    CombatViewController::SaveGame(apSaveGameBuffer);
    Timer.SaveGame(apSaveGameBuffer);
}
