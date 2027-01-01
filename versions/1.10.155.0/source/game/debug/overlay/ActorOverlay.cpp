#include "bscore/bscoretypes.h"
#include "bscore/bssimplelist.h"
#include "bscore/bstarray.h"
#include "bscore/bstpoint2.h"
#include "bsdevices/usereventdefines.h"
#include "bsgraphics/bsgraphicsstate.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/bstexturearray.h"
#include "bsmain/setting.h"
#include "bsmenu/bsguioverlay.h"
#include "bsmenu/bsguiwidget.h"
#include "bsmenu/bstinterpolator.h"
#include "bsmenu/ibsbuttonbar.h"
#include "bsmenu/ibstextwidget.h"
#include "bsmenu/interfacestrings.h"
#include "bsmenu/menucursor.h"
#include "bsresource/bsresourcelocation.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/processlists.h"
#include "game/debug/overlay/actoroverlay.local.h"
#include "game/debug/overlay/basicoverlay.h"
#include "game/debug/overlay/widgettabgroup.h"
#include "game/debug/overlay/xdpagesetting.h"
#include "game/interface/menus/console.h"
#include "havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.h"
#include "havok/physics/internal/dynamics/solver/contact/stream/hknpstreamcontactsolverhelper.h"
#include "shared/ai/actorvalue.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/character/tesnpcdef.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesworldspace.h"

namespace BSOverlayInput { const BSFixedString &Down(); }
namespace BSOverlayInput { const BSFixedString &F1(); }
namespace BSOverlayInput { const BSFixedString &F2(); }
namespace BSOverlayInput { const BSFixedString &F3(); }
namespace BSOverlayInput { const BSFixedString &LTrigger(); }
namespace BSOverlayInput { const BSFixedString &RTrigger(); }
namespace BSOverlayInput { const BSFixedString &Up(); }
namespace BSOverlayInput { const BSFixedString &X(); }
namespace UserEvents { const BSFixedString &QClick(); }
namespace BSOverlayInput { const BSFixedString &Down(); }
namespace BSOverlayInput { const BSFixedString &F1(); }
namespace BSOverlayInput { const BSFixedString &F2(); }
namespace BSOverlayInput { const BSFixedString &F3(); }
namespace BSOverlayInput { const BSFixedString &LTrigger(); }
namespace BSOverlayInput { const BSFixedString &RTrigger(); }
namespace BSOverlayInput { const BSFixedString &Up(); }
namespace BSOverlayInput { const BSFixedString &X(); }
extern BSPointerHandle<Actor> hPlayer;
extern SettingT<DPageSettingCollection> iStartPosX;
extern SettingT<DPageSettingCollection> iStartPosY;
extern const char *sexName[2];
namespace BSOverlayInput { const BSFixedString &Down(); }
namespace BSOverlayInput { const BSFixedString &F1(); }
namespace BSOverlayInput { const BSFixedString &F2(); }
namespace BSOverlayInput { const BSFixedString &F3(); }
namespace BSOverlayInput { const BSFixedString &LTrigger(); }
namespace BSOverlayInput { const BSFixedString &RTrigger(); }
namespace BSOverlayInput { const BSFixedString &Up(); }
namespace BSOverlayInput { const BSFixedString &X(); }
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > TESObjectREFRPtr;
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > ActorPtr;
ActorRow::ColumnData ActorRow::ColumnA[] = {
    {30, ""},
    {150, "Name"},
    {80, "Sex/Race"},
    {60, "State"},
    {30, "VOF"},
    {50, "Anim Mem"},
};
const unsigned int ActorRow::uiVISIBLECOLOR = 0xFFFFFFFF;
const unsigned int ActorRow::uiCULLEDCOLOR = 0xFF808080;
const unsigned int ActorsTab::uiHEADERCOLOR = 0xFF00FFFF;
const unsigned int ActorsTab::uiBUTTONCOUNT = 5;
const int ActorsTab::iACTORSPERPAGE = 20;
const int ActorsTab::iMINFRAMEOFFSET = 4;
const unsigned int ActorsOverlay::uiREGWIDTH = 420;
const unsigned int ActorsOverlay::uiREGHEIGHT = 370;
const unsigned int ActorsOverlay::uiLEFTX = 2;
const char *ActorsOverlay::pTabNameA[] = {"High", "MidHigh", "MidLow", "Low", "Combat"};

namespace {

ActorCounter::ActorCounter() : Vis(0), Dead(0), Sleeping(0), Ambush(0), FullyEnabled(0) {
}

unsigned int ActorCounter::QVisible() {
    return Vis;
}

unsigned int ActorCounter::QDead() {
    return Dead;
}

unsigned int ActorCounter::QSleeping() {
    return Sleeping;
}

unsigned int ActorCounter::QAmbush() {
    return Ambush;
}

unsigned int ActorCounter::QFullyEnabled() {
    return FullyEnabled;
}

}  // namespace

iSelectedActorData::iSelectedActorData(unsigned int auiWidgets) : pWidgetA(auiWidgets) {
}

iSelectedActorData::~iSelectedActorData() {
}

IBSTextWidget *iSelectedActorData::QWidget(unsigned int auiIndex) {
    return pWidgetA[auiIndex];
}

unsigned int iSelectedActorData::AddTextWidget(BSGUIOverlay &arOverlay, WidgetTabGroup::Tab &arTab, BSGUIWidget::Info &arInfo) {
    IBSTextWidget *pwid = static_cast<IBSTextWidget *>(arOverlay.AddWidget(InterfaceStrings::QTextWidget(), arInfo));
    pwid->SetFontSize(BasicOverlay::uiFONTSIZE);
    arTab.Add(pwid);
    return pWidgetA.Add(pwid);
}

LocationData::LocationData() : iSelectedActorData(LD_COUNT) {
}

void LocationData::AddToTab(BSGUIOverlay &arOverlay, WidgetTabGroup::Tab &arTab, BSGUIWidget::Info &arInfo) {
    BSGUIWidget::Info widgetInfo(arInfo);
    unsigned int h = BasicOverlay::uiFONTSIZE;
    unsigned int y = arInfo.Position.y;
    unsigned int x = arInfo.Position.x;

    y += 5;
    widgetInfo.Position = BSTPoint2<unsigned int>(x, y);
    widgetInfo.Dimensions = BSTPoint2<unsigned int>(150, h);
    AddTextWidget(arOverlay, arTab, widgetInfo);

    x += 150;
    widgetInfo.Position = BSTPoint2<unsigned int>(x, y);
    AddTextWidget(arOverlay, arTab, widgetInfo);

    x = arInfo.Position.x;
    y += h;
    widgetInfo.Position = BSTPoint2<unsigned int>(x, y);
    widgetInfo.Dimensions = BSTPoint2<unsigned int>(150, h);
    AddTextWidget(arOverlay, arTab, widgetInfo);

    x += 150;
    widgetInfo.Position = BSTPoint2<unsigned int>(x, y);
    AddTextWidget(arOverlay, arTab, widgetInfo);

    y += h;
    arInfo.Position.y = y;
}

void LocationData::Update(Actor *apActor) {
    char tempStrA[100];
    TESObjectCELL *pcell = apActor->GetParentCell();
    const char *pworldName = "None";
    const char *pcellName = "Noname";
    const char *pcellFormat = "Cell: %s";
    unsigned int x = 0;
    unsigned int y = 0;
    if (pcell) {
        if (!pcell->GetInterior()) {
            TESWorldSpace *pworld = pcell->GetWorldSpace();
            if (pworld)
                pworldName = pworld->GetFormEditorID();
        }
        pcellName = pcell->GetFormEditorID();
        if (!pcell->GetInterior()) {
            pcellFormat = "Cell: %s- %d, %d";
            x = pcell->GetDataX();
            y = pcell->GetDataY();
        }
    }

    BSsprintf(tempStrA, sizeof(tempStrA), "WorldSpace: %s", pworldName);
    QWidget(LD_WORLD)->SetText(tempStrA, false);

    BSsprintf(tempStrA, sizeof(tempStrA), pcellFormat, pcellName, x, y);
    QWidget(LD_CELL)->SetText(tempStrA, false);

    BSsprintf(tempStrA, sizeof(tempStrA), "Loc: %.0f, %.0f, %.0f", apActor->GetLocationOnReference().x, apActor->GetLocationOnReference().y,
              apActor->GetLocationOnReference().z);
    QWidget(LD_LOC)->SetText(tempStrA, false);

    BSsprintf(tempStrA, sizeof(tempStrA), "FormID: %08X", apActor->GetFormID());
    QWidget(LD_FORMID)->SetText(tempStrA, false);
}

StatsData::StatsData() : iSelectedActorData(SD_COUNT) {
}

void StatsData::AddToTab(BSGUIOverlay &arOverlay, WidgetTabGroup::Tab &arTab, BSGUIWidget::Info &arInfo) {
    BSGUIWidget::Info widgetInfo(arInfo);
    unsigned int h = BasicOverlay::uiFONTSIZE;
    unsigned int x = arInfo.Position.x;
    unsigned int y = arInfo.Position.y;

    widgetInfo.Position = BSTPoint2<unsigned int>(x, y);
    widgetInfo.Dimensions = BSTPoint2<unsigned int>(150, h);
    AddTextWidget(arOverlay, arTab, widgetInfo);

    x += 150;
    widgetInfo.Position = BSTPoint2<unsigned int>(x, y);
    AddTextWidget(arOverlay, arTab, widgetInfo);

    x += 150;
    widgetInfo.Position = BSTPoint2<unsigned int>(x, y);
    AddTextWidget(arOverlay, arTab, widgetInfo);

    y += h;
    arInfo.Position.y = y;
}

void StatsData::Update(Actor *apActor) {
    char tempStrA[100];
    float fh = apActor->GetActorValue(ActorValue::QHEALTH());
    float fbh = apActor->GetPermanentActorValue(ActorValue::QHEALTH());
    float fs = apActor->GetActorValue(ActorValue::QSTAMINA());
    float fbs = apActor->GetPermanentActorValue(ActorValue::QSTAMINA());
    float fm = apActor->GetActorValue(ActorValue::QACTION_POINTS());
    float fbm = apActor->GetPermanentActorValue(ActorValue::QACTION_POINTS());

    BSsprintf(tempStrA, sizeof(tempStrA), "Health: %.0f/%.0f", fh, fbh);
    QWidget(SD_HEALTH)->SetText(tempStrA, false);

    BSsprintf(tempStrA, sizeof(tempStrA), "Stamina: %.0f/%.0f", fs, fbs);
    QWidget(SD_STAMINA)->SetText(tempStrA, false);

    BSsprintf(tempStrA, sizeof(tempStrA), "AP: %.0f/%.0f", fm, fbm);
    QWidget(SD_MAGICKA)->SetText(tempStrA, false);
}

LifeStateData::LifeStateData() : iSelectedActorData(LSD_COUNT) {
}

void LifeStateData::AddToTab(BSGUIOverlay &arOverlay, WidgetTabGroup::Tab &arTab, BSGUIWidget::Info &arInfo) {
    BSGUIWidget::Info widgetInfo(arInfo);
    unsigned int h = BasicOverlay::uiFONTSIZE;
    unsigned int x = arInfo.Position.x;
    unsigned int y = arInfo.Position.y;

    widgetInfo.Position = BSTPoint2<unsigned int>(x, y);
    widgetInfo.Dimensions = BSTPoint2<unsigned int>(arInfo.Dimensions.x, h);
    AddTextWidget(arOverlay, arTab, widgetInfo);

    y += h;
    arInfo.Position = BSTPoint2<unsigned int>(x, y);
}

void LifeStateData::Update(Actor *apActor) {
    char tempStrA[128];
    const char *pstate;
    if (apActor->IsChild()) {
        pstate = "Child";
    } else if (apActor->GetLifeState() == ACTOR_LIFE_STATE_BLEEDOUT) {
        BSsprintf(tempStrA, sizeof(tempStrA), "BLEEDOUT: %.1f/%.1f: %.1fs recovery", apActor->GetActorValue(ActorValue::QHEALTH()),
                  apActor->GetBleedoutMaxHealth(), apActor->GetBleedoutTimer());
        pstate = tempStrA;
    } else if (apActor->IsDead(false)) {
        pstate = "Dead";
    } else if (apActor->IsUndead()) {
        pstate = "Undead";
    } else {
        pstate = "Alive";
    }
    QWidget(LSD_LIFESTATE)->SetText(pstate, false);
}

namespace {

AnimMemoryChecker::AnimMemoryChecker() : uiProjectMemory(0) {
}

}  // namespace

ActorRow::ActorRow(BSGUIOverlay &arOverlay, WidgetTabGroup::Tab &arTab, BSGUIWidget::Info &arInfo) {
    BSGUIWidget::Info widgetInfo(arInfo);
    unsigned int h = BasicOverlay::uiFONTSIZE;
    unsigned int x = arInfo.Position.x;
    unsigned int y = arInfo.Position.y;
    for (unsigned int I = 0; I < AC_COUNT; ++I) {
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

void ActorRow::Update(bool abSelected, Actor *apActor, int aiIndex) {
    ShowHide(true);
    SetIndex(aiIndex, abSelected);
    SetName(apActor);
    SetRaceSex(apActor);
    SetState(apActor);
    SetVis(apActor);
    SetAnimMem(apActor);
}

void ActorRow::ShowHide(bool abTF) {
    for (unsigned int I = 0; I < AC_COUNT; ++I)
        pWidgetA[I]->SetVisible(abTF);
}

void ActorRow::SetIndex(int aiIndex, bool abSelected) {
    char indexA[8];
    BSsprintf(indexA, sizeof(indexA), abSelected ? "%d*" : "%d", aiIndex + 1);
    pWidgetA[AC_INDEX]->SetText(indexA, false);
}

void ActorRow::SetName(Actor *apActor) {
    const char *pname = apActor->GetFormEditorID();
    if (!pname)
        pname = apActor->GetDisplayFullName();
    pWidgetA[AC_NAME]->SetText(pname, false);
}

void ActorRow::SetRaceSex(Actor *apActor) {
    char ctempA[128];
    const char *prace = apActor->GetRaceFullName();
    SEX esex = apActor->GetSex();
    const char *psex = esex > SEX_NONE ? sexName[esex] : nullptr;
    if (psex) {
        ctempA[0] = psex[0];
        ctempA[1] = ' ';
        ctempA[2] = '\0';
    } else {
        ctempA[0] = '\0';
    }
    if (prace)
        BSstrcat(ctempA, sizeof(ctempA), prace);
    pWidgetA[AC_SEXRACE]->SetText(ctempA, false);
}

// V: visible, O: not occluded, F: not faded
void ActorRow::SetVis(Actor *apActor) {
    char visA[4] = "___";
    if (apActor->IsVisible(1))
        visA[0] = 'V';
    if (apActor->IsVisible(2))
        visA[1] = 'O';
    if (apActor->IsVisible(4))
        visA[2] = 'F';
    pWidgetA[AC_VIS]->SetText(visA, false);
    pWidgetA[AC_VIS]->SetColor(apActor->IsVisible(7) ? uiVISIBLECOLOR : uiCULLEDCOLOR);
}

ActorsTab::~ActorsTab() {
    for (unsigned int I = 0; I < ActorRowA.QSize(); ++I)
        delete ActorRowA[I];
}

bool ActorsTab::ProcessInput(BasicOverlay *apOverlay, const BSFixedString &arEvent) {
    bool bhandled = false;
    if (BSOverlayInput::Up() == arEvent) {
        AdjustSelection(*apOverlay, -1);
        bhandled = true;
    } else if (BSOverlayInput::Down() == arEvent) {
        AdjustSelection(*apOverlay, 1);
        bhandled = true;
    } else if (UserEvents::QClick() == arEvent) {
        bhandled = TryActorClick(apOverlay);
    } else if (BSOverlayInput::X() == arEvent) {
        SendToConsole();
        bhandled = true;
    }
    return bhandled;
}

ActorsTab::DataUpdater::DataUpdater(Actor *apActor) : pActor(apActor) {
}

BSContainer::ForEachResult ActorsTab::DataUpdater::operator()(iSelectedActorData *apData) {
    apData->Update(pActor);
    return BSContainer::Continue;
}

void ActorsTab::UpdateSelected(Actor *apActor) {
    DataUpdater updater(apActor);
    SelectedActorDataA.ForEach(updater);
}

unsigned int ActorsTab::Add(BSGUIOverlay &arOverlay, iSelectedActorData *apData, BSGUIWidget::Info &arInfo) {
    apData->AddToTab(arOverlay, *this, arInfo);
    return SelectedActorDataA.Add(apData);
}

void ActorsTab::SendToConsole() {
    Console::SetTargetREFR(iSelection == 0 ? hPlayer : pActorArray->GetAt(iSelection - 1));
}

bool ActorsTab::AdjustSelection(BSGUIOverlay &arOverlay, int aiAdjust) {
    int iold = iSelection;
    iSelection += aiAdjust;
    ClampSelection();

    bool bnew = iold != iSelection;
    if (bnew)
        CalcStartIndex();
    return bnew;
}

void ActorsTab::SetActorCount() {
    char tempStringA[24];
    unsigned int uicount = pActorArray->QSize() + 1;
    BSsprintf(tempStringA, sizeof(tempStringA), "%s: %u", pName, uicount);
    pTotalActors->SetText(tempStringA, false);
}

bool ActorsTab::TryActorClick(BasicOverlay *apOverlay) {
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
        if (bhandled) {
            CalcStartIndex();
            SendToConsole();
        }
    }
    return bhandled;
}

void ActorsTab::CalcStartIndex() {
    int idif = iSelection - iStartIndex;
    if (idif < 0 && iSelection >= 0)
        iStartIndex = iSelection;
    else if (idif >= iACTORSPERPAGE)
        iStartIndex = BSMAX(iSelection - iACTORSPERPAGE + 1, 0);
}

void ActorsTab::ClampSelection() {
    if (iSelection < 0) {
        iSelection = 0;
    } else {
        int iactors = pActorArray->QSize() + 1;
        if (iSelection >= iactors)
            iSelection = iactors - 1;
    }
}

HighActorsTab::HighActorsTab(BSGUIOverlay &arOverlay, BSGUIWidget::Info &arInfo, const BSTArray<BSPointerHandle<Actor> > *apActorArray)
    : ActorsTab(arOverlay, arInfo, apActorArray, "High (Total)") {
    BSGUIWidget::Info widgetInfo(arInfo);
    unsigned int x = pTotalActors->QPosX() + 125;
    unsigned int y = pTotalActors->QPosY();

    widgetInfo.Position = BSTPoint2<unsigned int>(x, y);
    widgetInfo.Dimensions = BSTPoint2<unsigned int>(100, BasicOverlay::uiBUTTONH);
    pDeadActors = static_cast<IBSTextWidget *>(arOverlay.AddWidget(InterfaceStrings::QTextWidget(), widgetInfo));
    Tab::Add(pDeadActors);

    x += 160;
    widgetInfo.Position = BSTPoint2<unsigned int>(x, y);
    pSleepingActors = static_cast<IBSTextWidget *>(arOverlay.AddWidget(InterfaceStrings::QTextWidget(), widgetInfo));
    Tab::Add(pSleepingActors);

    x = pTotalActors->QPosX();
    y += BasicOverlay::uiBUTTONH;
    widgetInfo.Position = BSTPoint2<unsigned int>(x, y);
    pFullyEnabledActors = static_cast<IBSTextWidget *>(arOverlay.AddWidget(InterfaceStrings::QTextWidget(), widgetInfo));
    Tab::Add(pFullyEnabledActors);

    x += 125;
    widgetInfo.Position = BSTPoint2<unsigned int>(x, y);
    pAmbushActors = static_cast<IBSTextWidget *>(arOverlay.AddWidget(InterfaceStrings::QTextWidget(), widgetInfo));
    Tab::Add(pAmbushActors);

    x += 160;
    widgetInfo.Position = BSTPoint2<unsigned int>(x, y);
    pVisibleActors = static_cast<IBSTextWidget *>(arOverlay.AddWidget(InterfaceStrings::QTextWidget(), widgetInfo));
    Tab::Add(pVisibleActors);

    ActorsTab::Add(arOverlay, &Location, arInfo);
    ActorsTab::Add(arOverlay, &Stats, arInfo);
    ActorsTab::Add(arOverlay, &LifeState, arInfo);
}

void HighActorsTab::Update(bool abCurrent) {
    if (abCurrent) {
        char tempStringA[32];
        ActorCounter counter;
        counter(hPlayer);
        pActorArray->ForEach(counter);

        BSsprintf(tempStringA, sizeof(tempStringA), "Dead / AI & Anims Off: %u", counter.QDead());
        pDeadActors->SetText(tempStringA, false);

        BSsprintf(tempStringA, sizeof(tempStringA), "Sleeping: %u", counter.QSleeping());
        pSleepingActors->SetText(tempStringA, false);

        BSsprintf(tempStringA, sizeof(tempStringA), "Ambush (Detection On): %u", counter.QAmbush());
        pAmbushActors->SetText(tempStringA, false);

        BSsprintf(tempStringA, sizeof(tempStringA), "Visible: %u", counter.QVisible());
        pVisibleActors->SetText(tempStringA, false);

        BSsprintf(tempStringA, sizeof(tempStringA), "Fully Enabled: %u", counter.QFullyEnabled());
        pFullyEnabledActors->SetText(tempStringA, false);

        ActorsTab::Update(abCurrent);
    }
}

MiddleHighActorsTab::MiddleHighActorsTab(BSGUIOverlay &arOverlay, BSGUIWidget::Info &arInfo, const BSTArray<BSPointerHandle<Actor> > *apActorArray)
    : ActorsTab(arOverlay, arInfo, apActorArray, "MidHigh") {
    Add(arOverlay, &Location, arInfo);
    Add(arOverlay, &Stats, arInfo);
    Add(arOverlay, &LifeState, arInfo);
}

MiddleLowActorsTab::MiddleLowActorsTab(BSGUIOverlay &arOverlay, BSGUIWidget::Info &arInfo, const BSTArray<BSPointerHandle<Actor> > *apActorArray)
    : ActorsTab(arOverlay, arInfo, apActorArray, "MidLow") {
    Add(arOverlay, &Location, arInfo);
}

LowActorsTab::LowActorsTab(BSGUIOverlay &arOverlay, BSGUIWidget::Info &arInfo, const BSTArray<BSPointerHandle<Actor> > *apActorArray)
    : ActorsTab(arOverlay, arInfo, apActorArray, "Low") {
    Add(arOverlay, &Location, arInfo);
}

CombatActorsTab::CombatActorsTab(BSGUIOverlay &arOverlay, BSGUIWidget::Info &arInfo, const BSTArray<BSPointerHandle<Actor> > *apActorArray)
    : ActorsTab(arOverlay, arInfo, apActorArray, "Combat") {
}

ActorsOverlay::~ActorsOverlay() {
    delete pTabGroup;
}

void ActorsOverlay::Update() {
    BasicOverlay::Update();
    if (QShown() && AdvanceTimer()) {
        unsigned int uihighActors = ProcessLists::QInstance().QHighProcessArray()->QSize();
        unsigned int uiliveActors = CalcLiveActors();
        SetActorCount(uihighActors + 1, uiliveActors + 1);
        if (!QMinimized())
            pTabGroup->Update();
    }
}

WidgetTabGroup::Tab *ActorsOverlay::QCurrentTab() const {
    return pTabGroup->QCurrentTab();
}

ActorsOverlay::TABID ActorsOverlay::QCurrentTabIndex() const {
    return static_cast<TABID>(pTabGroup->QCurrentTabIndex());
}

void ActorsOverlay::DoSetPosition() {
    iStartPosX.IntR() = QInfo().Position.x;
    iStartPosY.IntR() = QInfo().Position.y;
}

void ActorsOverlay::ShowHide() {
    bool bmin = QMinimized();
    bMinimizedINI.BoolR() = bmin;
    pTabGroup->ShowHide(!bmin);
}

void ActorsOverlay::SetCurrentTab(unsigned int auiIndex) {
    uiCurrentTab.UIntR() = auiIndex;
    pTabGroup->SetCurrentTabIndex(auiIndex);
    SetSize();
}

void ActorsOverlay::SetActorCount(unsigned int auiActors, unsigned int auiLive) {
    char tempStringA[16];
    BSsprintf(tempStringA, sizeof(tempStringA), "Actors: %u/%u", auiActors, auiLive);
    pHighActors->SetText(tempStringA, false);
}

void ActorsOverlay::ForceUpdate() {
    fUpdateTimer = 0.0f;
}

bool ActorsOverlay::AdvanceTimer() {
    fUpdateTimer -= appTimer.QDeltaSeconds();
    bool bupdate = fUpdateTimer <= 0.0f;
    if (bupdate)
        fUpdateTimer = fUpdateRate.Float();
    return bupdate;
}

unsigned int ActorsOverlay::CalcLiveActors() {
    BSSimpleList<BSPointerHandle<Actor> > *paliveActors = ProcessLists::QInstance().GetAliveActorList();
    return paliveActors ? paliveActors->ItemsInList() : 0;
}

const BSFixedString ActorsOverlay::NameS("Actors");

SettingT<DPageSettingCollection> ActorsOverlay::uiCurrentTab("uCurrentTab:Actors", 0u);

SettingT<DPageSettingCollection> ActorsOverlay::uiMaxActors("uMaxActors:Actors", 20u);

SettingT<DPageSettingCollection> ActorsOverlay::fUpdateRate("fUpdateRate:Actors", 0.5f);

SettingT<DPageSettingCollection> ActorsOverlay::iStartPosX("iX:Actors", 30);

SettingT<DPageSettingCollection> ActorsOverlay::iStartPosY("iY:Actors", 30);

SettingT<DPageSettingCollection> ActorsOverlay::bMinimizedINI("bMinimized:Actors", true);

BasicOverlay::CInfo ActorsOverlay::CreateInfo(ActorsOverlay::NameS, BSTPoint2<unsigned int>(0, 0), BSTPoint2<unsigned int>(uiREGWIDTH, uiREGHEIGHT));

AutoRegisterCreator<ActorsOverlay, BSTCreateFactoryManager<BSFixedString, BSGUIOverlay, 64> > registerActorsOverlay(ActorsOverlay::NameS);

void ActorsTab::BarButtonCallback(const IBSButtonBar::PressResult &arResult) {
    ActorsOverlay *poverlay = static_cast<ActorsOverlay *>(arResult.pOverlay);
    ActorsTab *ptab = static_cast<ActorsTab *>(poverlay->QCurrentTab());
    switch (arResult.uiButtonIndex) {
    case 0:
        ptab->AdjustSelection(*poverlay, -iACTORSPERPAGE);
        break;
    case 1:
        ptab->AdjustSelection(*poverlay, iACTORSPERPAGE);
        break;
    case 2:
        ptab->AdjustSelection(*poverlay, -1);
        break;
    case 3:
        ptab->AdjustSelection(*poverlay, 1);
        break;
    case 4:
        ptab->SendToConsole();
        break;
    }
}
