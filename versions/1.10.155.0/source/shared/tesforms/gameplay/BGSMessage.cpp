#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/gameplay/bgsmessage.h"

SettingT<GameSettingCollection> iMessageBoxMaxItems("iMessageBoxMaxItems", 10);

BGSMessage::~BGSMessage() {
    BGSMessage::ClearData();
}

void BGSMessage::InitializeData() {
    DisplayTime = 2;
    pIcon = 0;
    Flags = 0;
    pOwnerQuest = 0;
}
