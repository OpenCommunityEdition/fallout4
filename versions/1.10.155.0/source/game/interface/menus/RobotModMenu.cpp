#include "game/interface/menus/examineconfirmmenu.h"
#include "game/interface/menus/examinemenu.h"
#include "game/interface/menus/robotmodmenu.h"
#include "game/interface/menus/robotmodmenu.local.h"

namespace {

BaseBotConfirmCallback::BaseBotConfirmCallback(RobotModMenu *apThisMenu) : ExamineConfirmMenu::ICallback(apThisMenu) {}

}  // namespace
