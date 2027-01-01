#include "bscore/bsstring.h"
#include "bscore/bstevent.h"
#include "bscore/bstpoint2.h"
#include "bscore/memorycontexttracker.h"
#include "bsmain/bsproceduralgeometry.h"
#include "bsmain/bstexturearray.h"
#include "bsmenu/bsguioverlay.h"
#include "bsmenu/bsguiwidget.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/bsoverlaymanager.h"
#include "bsmenu/debugtext.h"
#include "bsmenu/ibsbuttonbar.h"
#include "bsmenu/ibsgraphwidget.h"
#include "bsmenu/ibstextwidget.h"
#include "bsmenu/idebugtext.h"
#include "bsmenu/idebugtextdefs.h"
#include "bsmenu/interfacestrings.h"
#include "bsmenu/ui.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatdebugmanager.h"
#include "game/ai/combat/combatdebugtext.h"
#include "game/ai/combat/combatgroup.h"
#include "game/ai/combat/combatinventory.h"
#include "game/ai/combat/combatmanager.h"
#include "game/ai/combat/combatpathingrequest.h"
#include "game/ai/playercharacter.h"
#include "game/debug/debugtextpages/debugtextcombat.h"
#include "game/debug/debugtextpages/debugtextcombat.local.h"
#include "game/debug/overlay/basicoverlay.h"
#include "shared/tesforms/world/tesobjectrefr.h"

unsigned __int64 BSGetTickCount();
unsigned int DebugTextCombat::iLastColumnHeights[DTL_COUNT] = {0, 0, 0};

IMPLEMENT_DEBUG_TEXT_PAGE(DebugTextCombat, "Combat")

namespace {

OverlayData CombatOverlayDataArray[] = {
    {"CombatPathing", "CombatPathing0", 4},
    {"CombatCoverSearch", "CombatCoverSearch0", 4},
    {"CombatCoveredPath", "CombatCoveredPath0", 4},
    {"CombatMelee", "CombatMelee0", 5},
    {"CombatProjectile", "CombatProjectile0", 5},
    {"CombatAcquireSearch", "CombatAcquireSearch0", 5},
};

}  // namespace

BSEventNotifyControl CombatOverlayManager::ProcessEvent(const DebugOverlayUpdateEvent &, BSTEventSource<DebugOverlayUpdateEvent> *) {
    Update();
    return Continue;
}

DebugTextCombat::DebugTextCombat(TESObjectREFR *apSelectedReference) {
    if (apSelectedReference)
        hSelectedRefHandle = apSelectedReference->GetHandle();
}

int DebugTextCombat::GetNumSubPages() {
    return 11;
}

PlayerCombatantFunctor::PlayerCombatantFunctor() : uiSearchingCombatantCount(0), uiTotalCombatantCount(0) {
}

bool PlayerCombatantFunctor::operator()(CombatGroup *apCombatGroup) {
    if (apCombatGroup->IsTarget(pPlayer)) {
        uiTotalCombatantCount += apCombatGroup->GetMemberCount();
        if (apCombatGroup->IsSearching())
            uiSearchingCombatantCount += apCombatGroup->GetMemberCount();
    }
    return false;
}

void PlayerCombatantFunctor::operator()(Actor *) {
}

CombatOverlayManager::CombatOverlayManager() : uiOverlayPage(UINT_MAX) {
    UI::QInstance().QOverlayUpdateSink().RegisterSink(this);
}

void CombatOverlayManager::ShowOverlays(unsigned int auiOverlayPage) {
    if (uiOverlayPage != auiOverlayPage) {
        RemoveOverlays();

        BSTSmartPointer<BSGUIOverlay> spoverlay;
        for (unsigned int i = 0; i < ARRAYSIZE(CombatOverlayDataArray); ++i) {
            if (CombatOverlayDataArray[i].uiOverlayPage == auiOverlayPage)
                BSOverlayManager::QInstance().AddOverlay(CombatOverlayDataArray[i].OverlayName, spoverlay);
        }
        uiOverlayPage = auiOverlayPage;
    }
}

void CombatOverlayManager::RemoveOverlays() {
    if (uiOverlayPage != UINT_MAX) {
        for (unsigned int i = 0; i < ARRAYSIZE(CombatOverlayDataArray); ++i)
            BSOverlayManager::QInstance().RemoveOverlay(CombatOverlayDataArray[i].pOverlaySearchName);
        uiOverlayPage = UINT_MAX;
    }
}

// The overlays are removed when another page is shown.
void CombatOverlayManager::Update() {
    if (uiOverlayPage != UINT_MAX) {
        if (!DebugText::QDebugPagesShown() || BSstricmp(DebugTextManager::Instance()->GetScreenDebugPage(), "Combat") != 0 ||
            (DebugTextManager::Instance()->QScreenSubPage() != 4 && DebugTextManager::Instance()->QScreenSubPage() != 5))
            RemoveOverlays();
    }
}

static AutoRegisterCreator<CombatPathingOverlay, BSTCreateFactoryManager<BSFixedString, BSGUIOverlay, 64> > registerCombatPathingOverlay(CombatOverlayDataArray[0].OverlayName);

CombatPathingOverlay::CombatPathingOverlay()
    : BasicOverlay(CInfo(CombatOverlayDataArray[0].OverlayName, BSTPoint2<unsigned int>(10, 60), BSTPoint2<unsigned int>(150, 20))), pButtons(nullptr) {
    AutoMemContext tempMemContext39(MC_DEBUG_DATA, true, "Debug\\DebugTextPages\\DebugTextCombat.cpp", 347);

    pText = static_cast<IBSTextWidget *>(
        AddWidget(InterfaceStrings::QTextWidget(), BSGUIWidget::Info(BSTPoint2<unsigned int>(0, 0), BSTPoint2<unsigned int>(100, 20))));
    pText->SetText("Combat Paths", false);

    pButtons = static_cast<IBSButtonBar *>(
        AddWidget(InterfaceStrings::QButtonBarWidget(), BSGUIWidget::Info(BSTPoint2<unsigned int>(0, 20), BSTPoint2<unsigned int>(250, 420))));
    pButtons->SetDirection(IBSButtonBar::DIRECTION_VERTICAL);
    pButtons->SetButtonWidth(250);
    pButtons->SetPressCallback(&ButtonCallback);

    pSecondaryButtons = static_cast<IBSButtonBar *>(
        AddWidget(InterfaceStrings::QButtonBarWidget(), BSGUIWidget::Info(BSTPoint2<unsigned int>(250, 20), BSTPoint2<unsigned int>(200, 100))));
    pSecondaryButtons->SetDirection(IBSButtonBar::DIRECTION_VERTICAL);
    pSecondaryButtons->SetButtonWidth(250);
    pSecondaryButtons->SetPressCallback(&SecondaryButtonCallback);
}

void CombatPathingOverlay::ShowHide() {
    pButtons->SetVisible(!QMinimized());
    pSecondaryButtons->SetVisible(!QMinimized());
}

void CombatPathingOverlay::ButtonCallback(const IBSButtonBar::PressResult &arResult) {
    if (CombatDebugManager::QInitialized())
        CombatDebugManager::QInstance().QPathingDebugMap()->SetActiveIndex(arResult.uiCallbackValue);
}

static AutoRegisterCreator<CombatCoverSearchOverlay, BSTCreateFactoryManager<BSFixedString, BSGUIOverlay, 64> > registerCombatCoverSearchOverlay(CombatOverlayDataArray[1].OverlayName);

CombatCoverSearchOverlay::CombatCoverSearchOverlay()
    : BasicOverlay(CInfo(CombatOverlayDataArray[1].OverlayName, BSTPoint2<unsigned int>(10, 520), BSTPoint2<unsigned int>(200, 20))), pButtons(nullptr) {
    AutoMemContext tempMemContext41(MC_DEBUG_DATA, true, "Debug\\DebugTextPages\\DebugTextCombat.cpp", 505);

    pText = static_cast<IBSTextWidget *>(
        AddWidget(InterfaceStrings::QTextWidget(), BSGUIWidget::Info(BSTPoint2<unsigned int>(0, 0), BSTPoint2<unsigned int>(100, 20))));
    pText->SetText("Combat Cover Searches", false);

    pButtons = static_cast<IBSButtonBar *>(
        AddWidget(InterfaceStrings::QButtonBarWidget(), BSGUIWidget::Info(BSTPoint2<unsigned int>(0, 20), BSTPoint2<unsigned int>(250, 420))));
    pButtons->SetDirection(IBSButtonBar::DIRECTION_VERTICAL);
    pButtons->SetButtonWidth(250);
    pButtons->SetPressCallback(&ButtonCallback);

    pSecondaryButtons = static_cast<IBSButtonBar *>(
        AddWidget(InterfaceStrings::QButtonBarWidget(), BSGUIWidget::Info(BSTPoint2<unsigned int>(250, 20), BSTPoint2<unsigned int>(220, 420))));
    pSecondaryButtons->SetDirection(IBSButtonBar::DIRECTION_VERTICAL);
    pSecondaryButtons->SetButtonWidth(220);
    pSecondaryButtons->SetPressCallback(&SecondaryButtonCallback);
}

void CombatCoverSearchOverlay::ShowHide() {
    pButtons->SetVisible(!QMinimized());
    pSecondaryButtons->SetVisible(!QMinimized());
}

void CombatCoverSearchOverlay::ButtonCallback(const IBSButtonBar::PressResult &arResult) {
    if (CombatDebugManager::QInitialized())
        CombatDebugManager::QInstance().QCoverSearchDebugMap()->SetActiveIndex(arResult.uiCallbackValue);
}

void CombatCoverSearchOverlay::SecondaryButtonCallback(const IBSButtonBar::PressResult &arResult) {
    if (CombatDebugManager::QInitialized())
        CombatDebugManager::QInstance().QCoverSearchDebugMap()->SetActiveSecondaryIndex(arResult.uiCallbackValue);
}

static AutoRegisterCreator<CombatCoveredPathOverlay, BSTCreateFactoryManager<BSFixedString, BSGUIOverlay, 64> > registerCoveredPathOverlay(CombatOverlayDataArray[2].OverlayName);

CombatCoveredPathOverlay::CombatCoveredPathOverlay()
    : BasicOverlay(CInfo(CombatOverlayDataArray[2].OverlayName, BSTPoint2<unsigned int>(1400, 60), BSTPoint2<unsigned int>(200, 20))), pButtons(nullptr) {
    AutoMemContext tempMemContext43(MC_DEBUG_DATA, true, "Debug\\DebugTextPages\\DebugTextCombat.cpp", 646);

    pText = static_cast<IBSTextWidget *>(
        AddWidget(InterfaceStrings::QTextWidget(), BSGUIWidget::Info(BSTPoint2<unsigned int>(0, 0), BSTPoint2<unsigned int>(150, 20))));
    pText->SetText("Combat Covered Paths", false);

    pButtons = static_cast<IBSButtonBar *>(
        AddWidget(InterfaceStrings::QButtonBarWidget(), BSGUIWidget::Info(BSTPoint2<unsigned int>(0, 20), BSTPoint2<unsigned int>(300, 420))));
    pButtons->SetDirection(IBSButtonBar::DIRECTION_VERTICAL);
    pButtons->SetButtonWidth(300);
    pButtons->SetPressCallback(&ButtonCallback);

    pSecondaryButtons = static_cast<IBSButtonBar *>(
        AddWidget(InterfaceStrings::QButtonBarWidget(), BSGUIWidget::Info(BSTPoint2<unsigned int>(300, 20), BSTPoint2<unsigned int>(75, 420))));
    pSecondaryButtons->SetDirection(IBSButtonBar::DIRECTION_VERTICAL);
    pSecondaryButtons->SetButtonWidth(75);
    pSecondaryButtons->SetPressCallback(&SecondaryButtonCallback);

    pTertiaryButtons = static_cast<IBSButtonBar *>(
        AddWidget(InterfaceStrings::QButtonBarWidget(), BSGUIWidget::Info(BSTPoint2<unsigned int>(375, 20), BSTPoint2<unsigned int>(150, 420))));
    pTertiaryButtons->SetDirection(IBSButtonBar::DIRECTION_VERTICAL);
    pTertiaryButtons->SetButtonWidth(150);
    pTertiaryButtons->SetPressCallback(&TertiaryButtonCallback);
}

void CombatCoveredPathOverlay::ShowHide() {
    pButtons->SetVisible(!QMinimized());
    pSecondaryButtons->SetVisible(!QMinimized());
    pTertiaryButtons->SetVisible(!QMinimized());
}

void CombatCoveredPathOverlay::ButtonCallback(const IBSButtonBar::PressResult &arResult) {
    if (CombatDebugManager::QInitialized())
        CombatDebugManager::QInstance().QCoveredPathDebugMap()->SetActiveIndex(arResult.uiCallbackValue);
}

void CombatCoveredPathOverlay::SecondaryButtonCallback(const IBSButtonBar::PressResult &arResult) {
    if (CombatDebugManager::QInitialized())
        CombatDebugManager::QInstance().QCoveredPathDebugMap()->SetActiveSecondaryIndex(arResult.uiCallbackValue);
}

void CombatCoveredPathOverlay::TertiaryButtonCallback(const IBSButtonBar::PressResult &arResult) {
    if (CombatDebugManager::QInitialized())
        CombatDebugManager::QInstance().QCoveredPathDebugMap()->SetActiveTertiaryIndex(arResult.uiCallbackValue);
}

static AutoRegisterCreator<CombatMeleeOverlay, BSTCreateFactoryManager<BSFixedString, BSGUIOverlay, 64> > registerCombatMeleeOverlay(CombatOverlayDataArray[3].OverlayName);

CombatMeleeOverlay::CombatMeleeOverlay()
    : BasicOverlay(CInfo(CombatOverlayDataArray[3].OverlayName, BSTPoint2<unsigned int>(1500, 60), BSTPoint2<unsigned int>(150, 20))), pButtons(nullptr) {
    AutoMemContext tempMemContext45(MC_DEBUG_DATA, true, "Debug\\DebugTextPages\\DebugTextCombat.cpp", 823);

    pText = static_cast<IBSTextWidget *>(
        AddWidget(InterfaceStrings::QTextWidget(), BSGUIWidget::Info(BSTPoint2<unsigned int>(0, 0), BSTPoint2<unsigned int>(100, 20))));
    pText->SetText("Combat Melee Attacks", false);

    pButtons = static_cast<IBSButtonBar *>(
        AddWidget(InterfaceStrings::QButtonBarWidget(), BSGUIWidget::Info(BSTPoint2<unsigned int>(0, 20), BSTPoint2<unsigned int>(150, 420))));
    pButtons->SetDirection(IBSButtonBar::DIRECTION_VERTICAL);
    pButtons->SetButtonWidth(150);
    pButtons->SetPressCallback(&ButtonCallback);

    pSecondaryButtons = static_cast<IBSButtonBar *>(
        AddWidget(InterfaceStrings::QButtonBarWidget(), BSGUIWidget::Info(BSTPoint2<unsigned int>(150, 20), BSTPoint2<unsigned int>(250, 420))));
    pSecondaryButtons->SetDirection(IBSButtonBar::DIRECTION_VERTICAL);
    pSecondaryButtons->SetButtonWidth(250);
    pSecondaryButtons->SetPressCallback(&SecondaryButtonCallback);
}

void CombatMeleeOverlay::ShowHide() {
    pButtons->SetVisible(!QMinimized());
    pSecondaryButtons->SetVisible(!QMinimized());
}

void CombatMeleeOverlay::ButtonCallback(const IBSButtonBar::PressResult &arResult) {
    if (CombatDebugManager::QInitialized())
        CombatDebugManager::QInstance().QMeleeDebugMap()->SetActiveIndex(arResult.uiCallbackValue);
}

void CombatMeleeOverlay::SecondaryButtonCallback(const IBSButtonBar::PressResult &arResult) {
    if (CombatDebugManager::QInitialized())
        CombatDebugManager::QInstance().QMeleeDebugMap()->SetActiveSecondaryIndex(arResult.uiCallbackValue);
}

static AutoRegisterCreator<CombatProjectileOverlay, BSTCreateFactoryManager<BSFixedString, BSGUIOverlay, 64> > registerCombatProjectileOverlay(CombatOverlayDataArray[4].OverlayName);

CombatProjectileOverlay::CombatProjectileOverlay()
    : BasicOverlay(CInfo(CombatOverlayDataArray[4].OverlayName, BSTPoint2<unsigned int>(10, 60), BSTPoint2<unsigned int>(150, 20))), pButtons(nullptr) {
    AutoMemContext tempMemContext47(MC_DEBUG_DATA, true, "Debug\\DebugTextPages\\DebugTextCombat.cpp", 963);

    pText = static_cast<IBSTextWidget *>(
        AddWidget(InterfaceStrings::QTextWidget(), BSGUIWidget::Info(BSTPoint2<unsigned int>(0, 0), BSTPoint2<unsigned int>(100, 20))));
    pText->SetText("Combat Projectiles", false);

    pButtons = static_cast<IBSButtonBar *>(
        AddWidget(InterfaceStrings::QButtonBarWidget(), BSGUIWidget::Info(BSTPoint2<unsigned int>(0, 70), BSTPoint2<unsigned int>(200, 420))));
    pButtons->SetDirection(IBSButtonBar::DIRECTION_VERTICAL);
    pButtons->SetButtonWidth(200);
    pButtons->SetPressCallback(&ButtonCallback);

    pSecondaryButtons = static_cast<IBSButtonBar *>(
        AddWidget(InterfaceStrings::QButtonBarWidget(), BSGUIWidget::Info(BSTPoint2<unsigned int>(200, 70), BSTPoint2<unsigned int>(100, 420))));
    pSecondaryButtons->SetDirection(IBSButtonBar::DIRECTION_VERTICAL);
    pSecondaryButtons->SetButtonWidth(100);
    pSecondaryButtons->SetPressCallback(&SecondaryButtonCallback);

    pGraph = static_cast<IBSGraphWidget *>(
        AddWidget(InterfaceStrings::QGraphWidget(), BSGUIWidget::Info(BSTPoint2<unsigned int>(0, 20), BSTPoint2<unsigned int>(300, 50))));
    pGraph->SetExtents(100.0f, 0.0f, 100.0f, 1.0f, 0.0f, 0.25f);
    pGraph->SetDrawBackground(true, true, true);
    pGraph->SetShowLabels(false, false);

    pAccuracyText = static_cast<IBSTextWidget *>(
        AddWidget(InterfaceStrings::QTextWidget(), BSGUIWidget::Info(BSTPoint2<unsigned int>(150, 0), BSTPoint2<unsigned int>(150, 20))));
    pAccuracyText->SetColor(0);
    pAccuracyText->SetAlignment(IBSTextWidget::ALIGNMENT_RIGHT);
}

void CombatProjectileOverlay::ShowHide() {
    pButtons->SetVisible(!QMinimized());
    pSecondaryButtons->SetVisible(!QMinimized());
    pGraph->SetVisible(!QMinimized());
}

void CombatProjectileOverlay::ButtonCallback(const IBSButtonBar::PressResult &arResult) {
    if (CombatDebugManager::QInitialized())
        CombatDebugManager::QInstance().QProjectileDebugMap()->SetActiveIndex(arResult.uiCallbackValue);
}

void CombatProjectileOverlay::SecondaryButtonCallback(const IBSButtonBar::PressResult &arResult) {
    if (CombatDebugManager::QInitialized())
        CombatDebugManager::QInstance().QProjectileDebugMap()->SetActiveSecondaryIndex(arResult.uiCallbackValue);
}

static AutoRegisterCreator<CombatAcquireSearchOverlay, BSTCreateFactoryManager<BSFixedString, BSGUIOverlay, 64> > registerCombatAcquireSearchOverlay(CombatOverlayDataArray[5].OverlayName);

CombatAcquireSearchOverlay::CombatAcquireSearchOverlay()
    : BasicOverlay(CInfo(CombatOverlayDataArray[5].OverlayName, BSTPoint2<unsigned int>(10, 660), BSTPoint2<unsigned int>(150, 20))), pButtons(nullptr) {
    AutoMemContext tempMemContext49(MC_DEBUG_DATA, true, "Debug\\DebugTextPages\\DebugTextCombat.cpp", 1152);

    pText = static_cast<IBSTextWidget *>(
        AddWidget(InterfaceStrings::QTextWidget(), BSGUIWidget::Info(BSTPoint2<unsigned int>(0, 0), BSTPoint2<unsigned int>(150, 20))));
    pText->SetText("Combat Acquire Searches", false);

    pButtons = static_cast<IBSButtonBar *>(
        AddWidget(InterfaceStrings::QButtonBarWidget(), BSGUIWidget::Info(BSTPoint2<unsigned int>(0, 20), BSTPoint2<unsigned int>(150, 220))));
    pButtons->SetDirection(IBSButtonBar::DIRECTION_VERTICAL);
    pButtons->SetButtonWidth(150);
    pButtons->SetPressCallback(&ButtonCallback);

    pSecondaryButtons = static_cast<IBSButtonBar *>(
        AddWidget(InterfaceStrings::QButtonBarWidget(), BSGUIWidget::Info(BSTPoint2<unsigned int>(150, 20), BSTPoint2<unsigned int>(450, 220))));
    pSecondaryButtons->SetDirection(IBSButtonBar::DIRECTION_VERTICAL);
    pSecondaryButtons->SetButtonWidth(450);
    pSecondaryButtons->SetPressCallback(&SecondaryButtonCallback);
}

void CombatAcquireSearchOverlay::ShowHide() {
    pButtons->SetVisible(!QMinimized());
    pSecondaryButtons->SetVisible(!QMinimized());
}

void CombatAcquireSearchOverlay::ButtonCallback(const IBSButtonBar::PressResult &arResult) {
    if (CombatDebugManager::QInitialized())
        CombatDebugManager::QInstance().QAcquireSearchDebugMap()->SetActiveIndex(arResult.uiCallbackValue);
}

void CombatAcquireSearchOverlay::SecondaryButtonCallback(const IBSButtonBar::PressResult &arResult) {
    if (CombatDebugManager::QInitialized())
        CombatDebugManager::QInstance().QAcquireSearchDebugMap()->SetActiveSecondaryIndex(arResult.uiCallbackValue);
}
