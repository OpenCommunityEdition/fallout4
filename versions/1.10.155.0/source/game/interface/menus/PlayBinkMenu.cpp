#include <memory>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/iuimessagedata.h"
#include "bsmenu/uimessage.h"
#include "bsmenu/uimessagequeue.h"
#include "bssystemutilities/bssysinfosystemutility.h"
#include "game/interface/menus/playbinkmenu.h"
#include "game/interface/menus/playbinkmenu.local.h"

#undef BS_FILE
#define BS_FILE "Interface\\Menus\\PlayBinkMenu.cpp"
namespace InterfaceStrings { const BSFixedString &QPlayBinkMenu(); }

namespace {

unsigned int GetAudioTrackForLanguage(BSSysInfoSystemUtility::LANGUAGE aLanguage) {
    return aLanguage;
}

}  // namespace

nsPlayBinkMenu::InitDataMessage::InitDataMessage(const nsPlayBinkMenu::InitData &arInitData) : MenuInitData(arInitData) {
}

namespace nsPlayBinkMenu {

void PlayBink(const InitData &arInitData) {
    AutoMemContext tempMemContext(MC_UI_SYSTEM, true, BS_FILE, 87);
    std::unique_ptr<InitDataMessage,
        std::default_delete<InitDataMessage> > spdata(new InitDataMessage(arInitData));
    UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QPlayBinkMenu(), UIMT_SHOW, spdata);
}

const InitData &GetInitDataFromMessage(const UIMessage &arMessage) {
    return static_cast<const InitDataMessage *>(arMessage.QData())->MenuInitData;
}

}  // namespace nsPlayBinkMenu

SettingT<INISettingCollection> uPlayBinkMenuSkipWindow("uPlayBinkMenuSkipWindow:Interface", 3000u);

PlayBinkMenu::~PlayBinkMenu() {}
