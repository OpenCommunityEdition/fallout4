#include "bsmenu/bsmenuenums.h"
#include "bsmenu/uimessage.h"
#include "bssystem/bsfixedstring.h"

UIMessage::UIMessage() : eType(UIMT_COUNT) {}

UIMessage::UIMessage(const BSFixedString &arMenu, UI_MESSAGE_TYPE aeType) : Menu(arMenu), eType(aeType) {}

UIMessage::~UIMessage() {}

void UIMessage::SetMenuAndType(const BSFixedString &arMenu, UI_MESSAGE_TYPE aeType) {
    Menu = arMenu;
    eType = aeType;
}
