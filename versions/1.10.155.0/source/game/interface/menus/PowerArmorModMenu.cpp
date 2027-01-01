#include "game/interface/menus/examineconfirmmenu.h"
#include "game/interface/menus/examinemenu.h"
#include "game/interface/menus/powerarmormodmenu.h"
#include "game/interface/menus/powerarmormodmenu.local.h"

namespace {

RepairFailureCallback::RepairFailureCallback(ExamineMenu *apThisMenu) : ExamineConfirmMenu::ICallback(apThisMenu) {}

void RepairFailureCallback::OnAccept() {}

}  // namespace

void PowerArmorModMenu::AttachPreviewedPiece() {
    bQueuedPreviewedPieceAttach = true;
}

void PowerArmorModMenu::RemovePreviewedPiece() {}
