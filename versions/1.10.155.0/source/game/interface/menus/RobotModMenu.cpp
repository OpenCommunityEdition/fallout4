#include "bsmenu/imenu.h"
#include "bsmenu/swftocodefunctionhandler.h"
#include "game/interface/buildabot.h"
#include "game/interface/menus/examineconfirmmenu.h"
#include "game/interface/menus/examinemenu.h"
#include "game/interface/menus/gamemenubase.h"
#include "game/interface/menus/robotmodmenu.h"
#include "game/interface/menus/robotmodmenu.local.h"
#include "game/interface/menus/workbenchmenubase.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/kernel/sf_refcount.h"
#include "shared/extradata/bgsobjectinstanceextra.h"
#include "shared/tesforms/character/bgskeyword.h"

namespace BuildABot { bool QModPreviewQueued(); }
namespace BuildABot { extern bool bModSlotListDirty; }
namespace BuildABot { void RevertMod(); }
namespace BuildABot { extern InputHandler inputHandler; }
namespace UIUtils { void SetText(Scaleform::GFx::Value &, const char *, bool, bool); }

bool RobotModMenu::ShouldShowModSlot(const BGSKeyword *apKeyword) {
    return ShouldShowModSlot(apKeyword, 0);
}

void RobotModMenu::HighlightWeaponPart() {}

void RobotModMenu::UpdateModChoiceList() {
    bool bModPreviewQueued = BuildABot::QModPreviewQueued();
    if (!bModPreviewQueued) {
        if (BuildABot::bModSlotListDirty != bModPreviewQueued) {
            UpdateModSlotList();
            BuildABot::bModSlotListDirty = false;
        }
        SetCurrentModTreeNode();
        ExamineMenu::UpdateModChoiceList();
    }
}

BGSObjectInstanceExtra *RobotModMenu::GetInitialObjectInstanceExtra() {
    return 0;
}

void RobotModMenu::PreDisplay() {}

void RobotModMenu::RevertToInventoryItem() {
    BuildABot::RevertMod();
    SetCurrentModTreeNode();
}

void RobotModMenu::NextItemPart() {
    ExamineMenu::NextItemPart();
    SetCurrentModTreeNode();
}

void RobotModMenu::PreviousItemPart() {
    ExamineMenu::PreviousItemPart();
    SetCurrentModTreeNode();
}

namespace {

BaseBotConfirmCallback::BaseBotConfirmCallback(RobotModMenu *apThisMenu) : ExamineConfirmMenu::ICallback(apThisMenu) {}

void BaseBotConfirmCallback::OnAccept() {
    static_cast<RobotModMenu *>(pThisMenu)->BaseBotBuildConfirmed();
}

}  // namespace

void RobotModMenu::UpdateItemCard(bool abValue) {}

void RobotModMenu::SetMouseRotation(bool aRotation) {
    BuildABot::inputHandler.bMouseRotation = aRotation;
}

void RobotModMenu::ShowCurrent3D() {
    UIUtils::SetText(ItemNameTextField, GetCurrentName(), false, false);
    bQueueItemHighlight = true;
}
