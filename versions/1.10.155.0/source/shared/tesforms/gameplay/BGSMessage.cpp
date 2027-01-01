#include "bssystem/bsfixedstring.h"
#include "shared/misc/bgslocalizedstring.h"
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

void BGSMessage::ClearData() {
    SetIcon(0);
    ClearButtonList();
    SWFFile = BSFixedStringCS::QEmptyString();
    ShortName.SetString("");
}

void BGSMessage::MoveButton(MESSAGEBOX_BUTTON *apItem, bool abUp) {
    if (apItem) {
        bool bdone = false;
        BSSimpleList<MESSAGEBOX_BUTTON *> *pprev = nullptr;
        for (BSSimpleList<MESSAGEBOX_BUTTON *> *pnode = &ButtonList; pnode && !pnode->IsEmpty() && !bdone; pnode = pnode->GetNext()) {
            if (pnode->GetItem() == apItem) {
                if (abUp) {
                    if (pprev) {
                        pnode->SetItem(pprev->GetItem());
                        pprev->SetItem(apItem);
                    }
                } else {
                    BSSimpleList<MESSAGEBOX_BUTTON *> *pnext = pnode->GetNext();
                    if (pnext) {
                        pnode->SetItem(pnext->GetItem());
                        pnext->SetItem(apItem);
                    }
                }
                bdone = true;
            }
            pprev = pnode;
        }
    }
}
