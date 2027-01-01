#include <memory>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmain/bspointerhandle.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/ui.h"
#include "bsmenu/uimessagequeue.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/menus/workshopmenu.h"
#include "game/interface/uimessagedata.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/world/tesobjectrefr.h"

#undef BS_FILE
#define BS_FILE "Interface\\UIMessageData.cpp"
namespace InterfaceStrings { const BSFixedString &QDialogueMenu(); }
namespace InterfaceStrings { const BSFixedString &QDialogueShowButtons(); }
namespace InterfaceStrings { const BSFixedString &QDialogueHideButtons(); }
extern MEM_CONTEXT etMemContextS;
namespace InterfaceStrings { const BSFixedString &QWorkshopMenu(); }

namespace DialogueMenuUtils {

void OpenMenu() {
    AutoMemContext memContext(MC_UI_SYSTEM, true, BS_FILE, 135);
    if (UI::QInstance().GetMenuOpen(InterfaceStrings::QWorkshopMenu()))
        WorkshopMenu::CloseWorkshop(false);
    UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QDialogueMenu(), UIMT_SHOW);
}

void CloseMenu() {
    AutoMemContext memContext(MC_UI_SYSTEM, true, BS_FILE, 145);
    UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QDialogueMenu(), UIMT_HIDE);
}

void ShowButtons() {
    AutoMemContext tempMemContext(MC_UI_SYSTEM, true, BS_FILE, 195);
    std::unique_ptr<DialogueMessageData,
        std::default_delete<DialogueMessageData> > pdata(new DialogueMessageData);
    pdata->strAction = InterfaceStrings::QDialogueShowButtons();
    UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QDialogueMenu(), UIMT_USER_EVENT, pdata);
}

void HideButtons() {
    AutoMemContext tempMemContext(MC_UI_SYSTEM, true, BS_FILE, 205);
    std::unique_ptr<DialogueMessageData,
        std::default_delete<DialogueMessageData> > pdata(new DialogueMessageData);
    pdata->strAction = InterfaceStrings::QDialogueHideButtons();
    UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QDialogueMenu(), UIMT_USER_EVENT, pdata);
}

}  // namespace DialogueMenuUtils

void SendUIRefHandleMessage(const BSFixedString &arMenuName, UI_MESSAGE_TYPE aeType, BSPointerHandle<TESObjectREFR> ahRef) {
    AutoMemContext tempMemContext(MC_UI_SYSTEM, true, BS_FILE, 228);
    if (&UIMessageQueue::QInstance()) {
        RefHandleUIData *pRaw = new RefHandleUIData;
        pRaw->hRef = ahRef;
        std::unique_ptr<RefHandleUIData, std::default_delete<RefHandleUIData> > pdata(pRaw);
        UIMessageQueue::QInstance().AddMessage(arMenuName, aeType, pdata);
    }
}

void SendUITESFormMessage(const BSFixedString &arMenuName, UI_MESSAGE_TYPE aeType, TESForm *apForm) {
    AutoMemContext tempMemContext(MC_UI_SYSTEM, true, BS_FILE, 241);
    if (&UIMessageQueue::QInstance()) {
        TESFormUIData *pdata = new TESFormUIData;
        pdata->pForm = apForm;
        std::unique_ptr<TESFormUIData, std::default_delete<TESFormUIData> > ptr(pdata);
        UIMessageQueue::QInstance().AddMessage(arMenuName, aeType, ptr);
    }
}
