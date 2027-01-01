#include "bscore/bscoremath.inl"
#include "bscore/bscoretypes.h"
#include "bscore/bsprecisiontimer.h"
#include "bscore/bstpoint2.h"
#include "bsgraphics/bsgraphicsstate.h"
#include "bsmain/bstexturearray.h"
#include "bsmain/setting.h"
#include "bsmenu/bsguioverlay.h"
#include "bsmenu/bsguiwidget.h"
#include "bsmenu/bsoverlaymanager.h"
#include "bsmenu/bstinterpolator.h"
#include "bsmenu/ibsbuttonbar.h"
#include "bsmenu/ibstextwidget.h"
#include "bsmenu/interfacestrings.h"
#include "bsmenu/menucursor.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstsmartpointer.h"
#include "game/debug/overlay/basicoverlay.h"
#include "game/debug/overlay/questoverlay.local.h"
#include "game/debug/overlay/widgettabgroup.h"
#include "game/debug/overlay/xdpagesetting.h"
#include "scaleform/gfx/as3/obj/as3_obj_qname.h"
#include "shared/events/bgsstoryevent.h"
#include "shared/events/bgsstoryeventmanager.h"
#include "shared/radiant_story/bgsstoryteller.h"
#include "shared/tesforms/character/tesquest.h"

namespace BSOverlayInput { const BSFixedString &Down(); }
namespace BSOverlayInput { const BSFixedString &F1(); }
namespace BSOverlayInput { const BSFixedString &F2(); }
namespace BSOverlayInput { const BSFixedString &LTrigger(); }
namespace BSOverlayInput { const BSFixedString &RTrigger(); }
namespace BSOverlayInput { const BSFixedString &Up(); }
namespace BSOverlayInput { const BSFixedString &X(); }
namespace UserEvents { const BSFixedString &QClick(); }
extern SettingT<DPageSettingCollection> iStartPosX;
extern SettingT<DPageSettingCollection> iStartPosY;
namespace BSOverlayInput { const BSFixedString &Down(); }
namespace BSOverlayInput { const BSFixedString &LTrigger(); }
namespace BSOverlayInput { const BSFixedString &RTrigger(); }
namespace BSOverlayInput { const BSFixedString &Up(); }
namespace UserEvents { const BSFixedString &QClick(); }
QuestRow::ColumnData QuestRow::ColumnA[] = {
    {30, ""},
    {180, "Name"},
    {60, "Frames"},
    {30, "Time"},
};
const int QuestTab::iQUESTSPERPAGE = 20;
const int QuestTab::iMINFRAMEOFFSET = 0;
const unsigned int QuestTab::uiHEADERCOLOR = 0xFF00FFFF;
const unsigned int QueuedQuestTab::uiMESSAGEMAXSIZE = 100;
const unsigned int QueuedQuestTab::uiMESSAGEWIDGETS = 4;
const unsigned int CompletedQuestTab::uiTEXTMAXSIZE = 128;
const int CompletedQuestTab::iQUESTSPERPAGE = 30;
const unsigned int QuestOverlay::uiREGWIDTH = 300;
const unsigned int QuestOverlay::uiREGHEIGHT = 400;
const unsigned int QuestOverlay::uiLEFTX = 2;
enum QUESTTAB_BUTTONS {
    QTB_PAGEUP,
    QTB_PAGEDOWN,
    QTB_UP,
    QTB_DOWN,
    QTB_SELECT,
};
const char *QuestOverlay::pTabNameA[] = {"Queued", "Running", "Completed"};

unsigned int iSelectedQuestData::AddTextWidget(BSGUIOverlay &arOverlay, WidgetTabGroup::Tab &arTab, BSGUIWidget::Info &arInfo) {
    IBSTextWidget *pwid = static_cast<IBSTextWidget *>(arOverlay.AddWidget(InterfaceStrings::QTextWidget(), arInfo));
    pwid->SetFontSize(BasicOverlay::uiFONTSIZE);
    arTab.Add(pwid);
    return pWidgetA.Add(pwid);
}

GenericData::GenericData() : iSelectedQuestData(LD_COUNT), pOld(nullptr), bDirty(false) {
}

void GenericData::AddToTab(BSGUIOverlay &arOverlay, WidgetTabGroup::Tab &arTab, BSGUIWidget::Info &arInfo) {
    BSGUIWidget::Info widgetInfo(arInfo);
    unsigned int h = BasicOverlay::uiFONTSIZE;
    unsigned int y = arInfo.Position.y;
    unsigned int x = arInfo.Position.x;

    y += 5;
    widgetInfo.Position = BSTPoint2<unsigned int>(x, y);
    widgetInfo.Dimensions = BSTPoint2<unsigned int>(300, h);
    AddTextWidget(arOverlay, arTab, widgetInfo);

    y += h;
    widgetInfo.Position = BSTPoint2<unsigned int>(x, y);
    AddTextWidget(arOverlay, arTab, widgetInfo);

    y += h;
    widgetInfo.Position = BSTPoint2<unsigned int>(x, y);
    AddTextWidget(arOverlay, arTab, widgetInfo);

    y += h;
    widgetInfo.Position = BSTPoint2<unsigned int>(x, y);
    AddTextWidget(arOverlay, arTab, widgetInfo);

    y += h;
    arInfo.Position = BSTPoint2<unsigned int>(x, y);
}

void GenericData::ClearAll() {
    for (unsigned int I = 0; I < LD_COUNT; ++I)
        QWidget(I)->SetText("", false);
    bDirty = true;
}

void GenericData::CheckNew(const void *apObject) {
    if (apObject != pOld) {
        ClearAll();
        pOld = apObject;
    }
}

void GenericData::Update(const TESQuest *apQuest) {
    CheckNew(apQuest);
    if (apQuest) {
        char tempStrA[100];
        BSsprintf(tempStrA, sizeof(tempStrA), "Quest: %s", "None");
        QWidget(LD_DISPLAY1)->SetText(tempStrA, false);
        bDirty = false;
    }
}

void GenericData::Update(const BGSStoryEvent *apEvent) {
    CheckNew(apEvent);
    if (apEvent) {
        char memberBuffer[6][260];
        BGSStoryEventManager::QInstance().BuildDisplayStringsForEvent(memberBuffer, *apEvent);
        for (unsigned int I = 0; I < LD_COUNT; ++I)
            QWidget(I)->SetText(memberBuffer[I], false);
    }
}

QuestRow::QuestRow(BSGUIOverlay &arOverlay, WidgetTabGroup::Tab &arTab, BSGUIWidget::Info &arInfo) {
    BSGUIWidget::Info widgetInfo(arInfo);
    unsigned int h = BasicOverlay::uiFONTSIZE;
    unsigned int x = arInfo.Position.x;
    unsigned int y = arInfo.Position.y;
    for (unsigned int I = 0; I < QC_COUNT; ++I) {
        unsigned int w = ColumnA[I].uiWidth;
        widgetInfo.Position = BSTPoint2<unsigned int>(x, y);
        widgetInfo.Dimensions = BSTPoint2<unsigned int>(w, h);
        IBSTextWidget *pwid = static_cast<IBSTextWidget *>(arOverlay.AddWidget(InterfaceStrings::QTextWidget(), widgetInfo));
        pwid->SetText("", false);
        pwid->SetFontSize(BasicOverlay::uiFONTSIZE);
        arTab.Add(pwid);
        pWidgetA[I] = pwid;
        x += w;
    }
    arInfo.Position.y = y + h;
}

void QuestRow::Update(bool abSelected, const TESQuest *apQuest, int aiIndex, unsigned int auiColor) {
    ShowHide(true);
    SetIndex(aiIndex, abSelected);

    const char *pname = apQuest->GetFormEditorID();
    if (!pname)
        pname = apQuest->GetFullName();
    pWidgetA[QC_NAME]->SetText(pname, false);
    pWidgetA[QC_NAME]->SetColor(auiColor);
    SetState(apQuest);
}

void QuestRow::Update(bool abSelected, const BGSStoryEvent *apEvent, int aiIndex, unsigned int auiColor) {
    ShowHide(true);
    SetIndex(aiIndex, abSelected);

    const BGSRegisteredStoryEvent *pre = BGSStoryEventManager::QInstance().GetEventData(apEvent->QEventIndex());
    if (pre) {
        pWidgetA[QC_NAME]->SetText(pre->QName(), false);
        pWidgetA[QC_NAME]->SetColor(auiColor);
    }

    char ptime[16];
    BSsprintf(ptime, sizeof(ptime), "%.2f", apEvent->uiLifeTime * BSPrecisionTimer::GetFrequencyRecip() * 0.001f);
    pWidgetA[QC_TIME]->SetText(ptime, false);
    pWidgetA[QC_TIME]->SetColor(auiColor);

    BSsprintf(ptime, sizeof(ptime), "%u", apEvent->uiFrames);
    pWidgetA[QC_STATE]->SetText(ptime, false);
    pWidgetA[QC_STATE]->SetColor(auiColor);
}

void QuestRow::ShowHide(bool abTF) {
    for (unsigned int I = 0; I < QC_COUNT; ++I)
        pWidgetA[I]->SetVisible(abTF);
}

void QuestRow::SetIndex(int aiIndex, bool abSelected) {
    char indexA[8];
    BSsprintf(indexA, sizeof(indexA), abSelected ? "%d*" : "%d", aiIndex + 1);
    pWidgetA[QC_INDEX]->SetText(indexA, false);
}

void QuestRow::SetState(const TESQuest *apQuest) {
    pWidgetA[QC_STATE]->SetText("Alive", false);
}

QuestTab::~QuestTab() {
    for (unsigned int I = 0; I < QuestRowA.QSize(); ++I)
        delete QuestRowA[I];
}

bool QuestTab::ProcessInput(BasicOverlay *apOverlay, const BSFixedString &arEvent) {
    bool bhandled = false;
    if (BSOverlayInput::Up() == arEvent) {
        AdjustSelection(*apOverlay, -1);
        bhandled = true;
    } else if (BSOverlayInput::Down() == arEvent) {
        AdjustSelection(*apOverlay, 1);
        bhandled = true;
    } else if (UserEvents::QClick() == arEvent) {
        bhandled = TryQuestClick(apOverlay);
    } else if (BSOverlayInput::X() == arEvent) {
        bhandled = true;
    }
    return bhandled;
}

BSContainer::ForEachResult QuestTab::QuestDataUpdater::operator()(iSelectedQuestData *apData) {
    apData->Update(pQuest);
    return BSContainer::Continue;
}

BSContainer::ForEachResult QuestTab::StoryDataUpdater::operator()(iSelectedQuestData *apData) {
    apData->Update(pEvent);
    return BSContainer::Continue;
}

void QuestTab::UpdateSelected(const TESQuest *apQuest) {
    QuestDataUpdater updater(apQuest);
    SelectedQuestDataA.ForEach(updater);
}

void QuestTab::UpdateSelected(const BGSStoryEvent *apEvent) {
    StoryDataUpdater updater(apEvent);
    SelectedQuestDataA.ForEach(updater);
}

unsigned int QuestTab::Add(BSGUIOverlay &arOverlay, iSelectedQuestData *apData, BSGUIWidget::Info &arInfo) {
    apData->AddToTab(arOverlay, *this, arInfo);
    return SelectedQuestDataA.Add(apData);
}

bool QuestTab::AdjustSelection(BSGUIOverlay &arOverlay, int aiAdjust) {
    int iold = iSelection;
    iSelection += aiAdjust;
    ClampSelection();

    bool bnew = iold != iSelection;
    if (bnew)
        CalcStartIndex();
    return bnew;
}

bool QuestTab::TryQuestClick(BasicOverlay *apOverlay) {
    bool bhandled = false;
    const MenuCursor &rcursor = MenuCursor::QInstance();
    BSTPoint2<unsigned int> cursorPos(rcursor.QCursorX(), rcursor.QCursorY());
    cursorPos -= apOverlay->QInfo().Position;
    cursorPos -= ListPos;
    if (cursorPos.x < ListSize.x && cursorPos.y < ListSize.y) {
        // The first line has the names of the columns.
        unsigned int uiindex = cursorPos.y / BasicOverlay::uiFONTSIZE;
        int iold = iSelection;
        iSelection = iStartIndex - 1 + uiindex;
        ClampSelection();

        bhandled = iold != iSelection;
        if (bhandled)
            CalcStartIndex();
    }
    return bhandled;
}

void QuestTab::CalcStartIndex() {
    int idif = iSelection - iStartIndex;
    if (idif < 0 && iSelection >= 0)
        iStartIndex = iSelection;
    else if (idif >= iQUESTSPERPAGE)
        iStartIndex = BSMAX(iSelection - iQUESTSPERPAGE + 1, 0);
}

void QuestTab::ClampSelection() {
    if (iSelection < 0)
        iSelection = 0;
    else if (iSelection >= iTotal)
        iSelection = iTotal - 1;
}

void QueuedQuestTab::SendMessageA(const char *apMessage) {
    BSstrncpy(pMessages[uiCurrentMessage], apMessage, uiMESSAGEMAXSIZE);
    ++uiCurrentMessage;
    if (uiCurrentMessage >= uiMESSAGEWIDGETS)
        uiCurrentMessage = 0;
}

void QueuedQuestTab::ClearMessages() {
    for (unsigned int I = 0; I < uiMESSAGEWIDGETS; ++I)
        pMessages[I][0] = '\0';
    uiCurrentMessage = 0;
    bDirty = true;
}

void QueuedQuestTab::SetQuestCounts(unsigned int auiImm, unsigned int auiStory, unsigned int auiStart, unsigned int auiStop) {
    char tempStringA[256];
    BSsprintf(tempStringA, sizeof(tempStringA), "Immed/Story: %u/%u", auiImm, auiStory);
    pTotalQuests->SetText(tempStringA, false);

    BSsprintf(tempStringA, sizeof(tempStringA), "Start/Stop: %u/%u", auiStart, auiStop);
    pStartStopQuest->SetText(tempStringA, false);
}

RunningQuestTab::RunningQuestTab(BSGUIOverlay &arOverlay, BSGUIWidget::Info &arInfo) : QuestTab(arOverlay, arInfo, "Running") {
    BSGUIWidget::Info widgetInfo(arInfo);
    unsigned int x = pTotalQuests->QPosX() + 100;
    unsigned int y = pTotalQuests->QPosY();

    widgetInfo.Position = BSTPoint2<unsigned int>(x, y);
    widgetInfo.Dimensions = BSTPoint2<unsigned int>(100, BasicOverlay::uiBUTTONH);
    pLiveQuest = static_cast<IBSTextWidget *>(arOverlay.AddWidget(InterfaceStrings::QTextWidget(), widgetInfo));
    WidgetTabGroup::Tab::Add(pLiveQuest);

    x += 100;
    widgetInfo.Position = BSTPoint2<unsigned int>(x, y);
    pVisibleQuest = static_cast<IBSTextWidget *>(arOverlay.AddWidget(InterfaceStrings::QTextWidget(), widgetInfo));
    WidgetTabGroup::Tab::Add(pVisibleQuest);

    QuestTab::Add(arOverlay, &Generic, arInfo);
}

void RunningQuestTab::SetQuestCount() {
    char tempStringA[32];
    BSsprintf(tempStringA, sizeof(tempStringA), "%s: %u", pName, BGSStoryTeller::QInstance().QRunningQuests().QSize());
    pTotalQuests->SetText(tempStringA, false);
}

void CompletedQuestTab::Update(bool abCurrent) {
    if (abCurrent) {
        if (bDirty) {
            SetRowWidgetText();
            bDirty = false;
        }
    }
}

void CompletedQuestTab::Clear() {
    for (unsigned int I = 0; I < CompletedQuestRowA.QSize(); ++I)
        RowTextA[I][0] = '\0';
    iCurrentIndex = 0;
    SetDirty();
}

void CompletedQuestTab::SendMessageA(const char *apEvent) {
    BSstrncpy(RowTextA[iCurrentIndex], apEvent, uiTEXTMAXSIZE);
    RowTextA[iCurrentIndex][uiTEXTMAXSIZE - 1] = '\0';

    ++iCurrentIndex;
    if (iCurrentIndex >= iQUESTSPERPAGE)
        iCurrentIndex -= iQUESTSPERPAGE;
    SetDirty();
}

// The newest message stands at the top.
void CompletedQuestTab::SetRowWidgetText() {
    if (!CompletedQuestRowA.QEmpty()) {
        int iindex = iCurrentIndex;
        unsigned int uiwIndex = 0;
        do {
            --iindex;
            if (iindex < 0)
                iindex += iQUESTSPERPAGE;
            CompletedQuestRowA[uiwIndex++]->SetText(RowTextA[iindex], false);
        } while (iindex != iCurrentIndex && uiwIndex < CompletedQuestRowA.QSize());
    }
}

QuestOverlay::~QuestOverlay() {
    delete pTabGroup;
}

void QuestOverlay::Update() {
    BasicOverlay::Update();
    if (QShown()) {
        if (AdvanceTimer()) {
            SetQuestCount();
            if (!QMinimized())
                pTabGroup->Update();
        }
    }
}

void QuestOverlay::SendMessageA(unsigned int auiTab, const char *apMessage) {
    if (apMessage && auiTab < T_COUNT) {
        switch (auiTab) {
        case T_QUEUED:
        case T_RUNNING: {
            QuestTab *ptab = static_cast<QuestTab *>(pTabGroup->QTab(auiTab));
            ptab->SendMessageA(apMessage);
            break;
        }
        case T_COMPLETED: {
            CompletedQuestTab *ptab = static_cast<CompletedQuestTab *>(pTabGroup->QTab(auiTab));
            ptab->SendMessageA(apMessage);
            break;
        }
        }
    }
    ForceUpdate();
}

void QuestOverlay::DoSetPosition() {
    iStartPosX.IntR() = QInfo().Position.x;
    iStartPosY.IntR() = QInfo().Position.y;
}

void QuestOverlay::ShowHide() {
    bool bmin = QMinimized();
    bMinimizedINI.BoolR() = bmin;
    pTabGroup->ShowHide(!bmin);
}

void QuestOverlay::SetCurrentTab(unsigned int auiIndex) {
    uiCurrentTab.UIntR() = auiIndex;
    pTabGroup->SetCurrentTabIndex(auiIndex);
    SetSize();
}

void QuestOverlay::SetQuestCount() {
    char tempStringA[16];
    BSsprintf(tempStringA, sizeof(tempStringA), "Quest: %u", BGSStoryTeller::QInstance().QRunningQuests().QSize());
    pAllQuests->SetText(tempStringA, false);
}

bool QuestOverlay::AdvanceTimer() {
    fUpdateTimer -= appTimer.QDeltaSeconds();
    bool bupdate = fUpdateTimer <= 0.0f;
    if (bupdate)
        fUpdateTimer = fUpdateRate.Float();
    return bupdate;
}

const BSFixedString QuestOverlay::NameS("Quest");

SettingT<DPageSettingCollection> QuestOverlay::uiCurrentTab("uCurrentTab:Quest", 0u);

SettingT<DPageSettingCollection> QuestOverlay::uiMaxQuest("uMaxQuest:Quest", 20u);

SettingT<DPageSettingCollection> QuestOverlay::fUpdateRate("fUpdateRate:Quest", 0.5f);

SettingT<DPageSettingCollection> QuestOverlay::iStartPosX("iX:Quest", 30);

SettingT<DPageSettingCollection> QuestOverlay::iStartPosY("iY:Quest", 30);

SettingT<DPageSettingCollection> QuestOverlay::bMinimizedINI("bMinimized:Quest", true);

BasicOverlay::CInfo QuestOverlay::CreateInfo(QuestOverlay::NameS, BSTPoint2<unsigned int>(0, 0), BSTPoint2<unsigned int>(uiREGWIDTH, uiREGHEIGHT));

AutoRegisterCreator<QuestOverlay, BSTCreateFactoryManager<BSFixedString, BSGUIOverlay, 64> > registerQuestOverlay(QuestOverlay::NameS);

void QuestTab::BarButtonCallback(const IBSButtonBar::PressResult &arResult) {
    QuestOverlay *poverlay = static_cast<QuestOverlay *>(arResult.pOverlay);
    QuestTab *ptab = static_cast<QuestTab *>(poverlay->QCurrentTab());
    switch (arResult.uiButtonIndex) {
    case QTB_PAGEUP:
        ptab->AdjustSelection(*poverlay, -iQUESTSPERPAGE);
        break;
    case QTB_PAGEDOWN:
        ptab->AdjustSelection(*poverlay, iQUESTSPERPAGE);
        break;
    case QTB_UP:
        ptab->AdjustSelection(*poverlay, -1);
        break;
    case QTB_DOWN:
        ptab->AdjustSelection(*poverlay, 1);
        break;
    }
}

void CompletedQuestTab::BarButtonCallback(const IBSButtonBar::PressResult &arResult) {
    QuestOverlay *poverlay = static_cast<QuestOverlay *>(arResult.pOverlay);
    CompletedQuestTab *ptab = static_cast<CompletedQuestTab *>(poverlay->QCurrentTab());
    switch (arResult.uiButtonIndex) {
    case 0:
        ptab->Clear();
        break;
    }
}

namespace QuestOverlayI {

void SendMessageA(unsigned int auiTab, const char *apMessage) {
    BSTSmartPointer<BSGUIOverlay> spoverlay;
    char tempNameA[260];
    BSstrcpy(tempNameA, sizeof(tempNameA), QuestOverlay::NameS);
    BSstrcat(tempNameA, sizeof(tempNameA), "0");
    BSOverlayManager::QInstance().GetOverlay(tempNameA, spoverlay);
    if (spoverlay)
        static_cast<QuestOverlay *>(spoverlay.GetPtr())->SendMessageA(auiTab, apMessage);
}

}  // namespace QuestOverlayI
