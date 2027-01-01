#include "bscore/bstevent.h"
#include "bscore/bstpoint2.h"
#include "bsgraphics/bsgraphicsstate.h"
#include "bsmain/bsavobjectevent.h"
#include "bsmain/bsmasterparticlesystem.h"
#include "bsmain/bstexturearray.h"
#include "bsmain/setting.h"
#include "bsmenu/bsguioverlay.h"
#include "bsmenu/bsguiwidget.h"
#include "bsmenu/ibsbuttonbar.h"
#include "bsmenu/ibstextwidget.h"
#include "bsmenu/interfacestrings.h"
#include "bsmenu/menucursor.h"
#include "bsscript/bsscriptunlinkedtypes.h"
#include "bsshader/bsfadenode.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "game/debug/overlay/basicoverlay.h"
#include "game/debug/overlay/particlesoverlay.local.h"
#include "game/debug/overlay/widgettabgroup.h"
#include "game/debug/overlay/xdpagesetting.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/niparticle/niparticlesystem.h"
#include "gamebryo/corelibs/nisystem/nifilename.h"

namespace BSAVObjectEventSource { BSTEventSource<BSAVObjectEvent> &QEventSource(); }
namespace BSOverlayInput { const BSFixedString &Down(); }
namespace BSOverlayInput { const BSFixedString &F1(); }
namespace BSOverlayInput { const BSFixedString &F2(); }
namespace BSOverlayInput { const BSFixedString &LTrigger(); }
namespace BSOverlayInput { const BSFixedString &RTrigger(); }
namespace BSOverlayInput { const BSFixedString &Up(); }
namespace UserEvents { const BSFixedString &QClick(); }
extern SettingT<DPageSettingCollection> iStartPosX;
extern SettingT<DPageSettingCollection> iStartPosY;
namespace BSAVObjectEventSource { BSTEventSource<BSAVObjectEvent> &QEventSource(); }
namespace BSOverlayInput { const BSFixedString &Down(); }
namespace BSOverlayInput { const BSFixedString &F1(); }
namespace BSOverlayInput { const BSFixedString &F2(); }
namespace BSOverlayInput { const BSFixedString &LTrigger(); }
namespace BSOverlayInput { const BSFixedString &RTrigger(); }
namespace BSOverlayInput { const BSFixedString &Up(); }
namespace UserEvents { const BSFixedString &QClick(); }
ParticleRowBase::ColumnData ParticleRow::ColumnA[] = {
    {20, ""},
    {100, "Name"},
    {140, "Parent"},
    {50, "LOD/size"},
};
ParticleRowBase::ColumnData MPSParticleRow::ColumnA[] = {
    {20, ""},
    {160, "Name"},
    {80, "P/E/MAX/Mod"},
    {50, "CUR/MAX"},
};
const unsigned int ParticleRowBase::uiPARTICLESCOLOR = 0xFFFFFFFF;
const unsigned int ParticleRowBase::uiNOPARTICLESCOLOR = 0xFF808080;
const unsigned int ParticlesTabBase::uiHEADERCOLOR = 0xFF00FFFF;
const unsigned int ParticlesTabBase::uiBUTTONCOUNT = 5;
const int ParticlesTabBase::iPARTICLESPERPAGE = 27;
const int ParticlesTabBase::iMINFRAMEOFFSET = 4;
const char *ParticlesTabBase::pButtonNameA[] = {"<<", ">>", "^", "v", "Active"};
const unsigned int ParticlesOverlay::uiREGWIDTH = 320;
const unsigned int ParticlesOverlay::uiREGHEIGHT = 370;
const unsigned int ParticlesOverlay::uiLEFTX = 2;
const char *ParticlesOverlay::pTabNameA[] = {"Particles", "MPS"};

ParticleRowBase::ParticleRowBase() {
}

ParticleRowBase::~ParticleRowBase() {
}

void ParticleRowBase::Update(bool, NiAVObject *, int) {
    ShowHide(true);
}

void ParticleRowBase::ShowHide(bool abTF) {
    for (unsigned int I = 0; I < pWidgetA.QSize(); ++I)
        pWidgetA[I]->SetVisible(abTF);
}

ParticleRow::ParticleRow(BSGUIOverlay &arOverlay, WidgetTabGroup::Tab &arTab, BSGUIWidget::Info &arInfo) {
    BSGUIWidget::Info widgetInfo(arInfo);
    unsigned int h = BasicOverlay::uiFONTSIZE;
    unsigned int x = arInfo.Position.x;
    unsigned int y = arInfo.Position.y;
    for (unsigned int I = 0; I < PC_COUNT; ++I) {
        unsigned int w = ColumnA[I].uiWidth;
        widgetInfo.Position = BSTPoint2<unsigned int>(x, y);
        widgetInfo.Dimensions = BSTPoint2<unsigned int>(w, h);
        IBSTextWidget *pwid = static_cast<IBSTextWidget *>(arOverlay.AddWidget(InterfaceStrings::QTextWidget(), widgetInfo));
        pwid->SetText("", false);
        pwid->SetFontSize(BasicOverlay::uiFONTSIZE);
        arTab.Add(pwid);
        pWidgetA.Add(pwid);
        x += w;
    }
    arInfo.Position.y = y + h;
}

void ParticleRow::Update(bool abSelected, NiAVObject *apParticle, int aiIndex) {
    ShowHide(true);
    SetIndex(aiIndex, abSelected);
    SetName(apParticle);
    SetLod(apParticle);
}

void ParticleRow::SetIndex(int aiIndex, bool abSelected) {
    char indexA[8];
    BSsprintf(indexA, sizeof(indexA), abSelected ? "%d*" : "%d", aiIndex + 1);
    pWidgetA[PC_INDEX]->SetText(indexA, false);
}

void ParticleRow::SetName(NiAVObject *apParticle) {
    BSFadeNode *pfn = BSFadeNode::FindParentFadeNode(apParticle);
    char pnameA[256];
    GetBaseName(pfn ? pfn->GetName().QString() : "", pnameA, sizeof(pnameA));
    pWidgetA[PC_PARENT]->SetText(pnameA, false);
    pWidgetA[PC_NAME]->SetText(apParticle->GetName(), false);
}

// Particles that emit nothing are gray.
void ParticleRow::SetLod(NiAVObject *apParticle) {
    char visA[64] = {0};
    NiParticleSystem *ppart = static_cast<NiParticleSystem *>(apParticle->IsParticlesGeom());
    float femit = 0.0f;
    if (ppart) {
        femit = ppart->QLODEmitScale();
        BSsprintf(visA, sizeof(visA), "%0.2f/%0.2f", ppart->QLODEmitScale(), ppart->QLODSizeScale());
    }
    pWidgetA[PC_LOD]->SetText(visA, false);
    pWidgetA[PC_LOD]->SetColor(femit == 0.0f ? uiNOPARTICLESCOLOR : uiPARTICLESCOLOR);
}

void ParticleRow::GetBaseName(const char *apSource, char *apDest, unsigned int auiSize) {
    *apDest = '\0';
    if (apSource) {
        NiFilename name(apSource);
        BSstrcpy(apDest, auiSize, name.GetFilename());
    }
}

MPSParticleRow::MPSParticleRow(BSGUIOverlay &arOverlay, WidgetTabGroup::Tab &arTab, BSGUIWidget::Info &arInfo) {
    BSGUIWidget::Info widgetInfo(arInfo);
    unsigned int h = BasicOverlay::uiFONTSIZE;
    unsigned int x = arInfo.Position.x;
    unsigned int y = arInfo.Position.y;
    for (unsigned int I = 0; I < MPC_COUNT; ++I) {
        unsigned int w = ColumnA[I].uiWidth;
        widgetInfo.Position = BSTPoint2<unsigned int>(x, y);
        widgetInfo.Dimensions = BSTPoint2<unsigned int>(w, h);
        IBSTextWidget *pwid = static_cast<IBSTextWidget *>(arOverlay.AddWidget(InterfaceStrings::QTextWidget(), widgetInfo));
        pwid->SetText("", false);
        pwid->SetFontSize(BasicOverlay::uiFONTSIZE);
        arTab.Add(pwid);
        pWidgetA.Add(pwid);
        x += w;
    }
    arInfo.Position.y = y + h;
}

void MPSParticleRow::Update(bool abSelected, NiAVObject *apParticle, int aiIndex) {
    ShowHide(true);
    SetIndex(aiIndex, abSelected);
    SetName(apParticle);
    BSMasterParticleSystem *pmps = NiDynamicCast(BSMasterParticleSystem, apParticle);
    if (pmps) {
        BSMasterParticleSystem::DebugInfo info;
        pmps->GetDebugInfo(info);
        SetEmitter(info);
        SetNumber(info);
    }
}

void MPSParticleRow::SetIndex(int aiIndex, bool abSelected) {
    char indexA[8];
    BSsprintf(indexA, sizeof(indexA), abSelected ? "%d*" : "%d", aiIndex + 1);
    pWidgetA[MPC_INDEX]->SetText(indexA, false);
}

void MPSParticleRow::SetName(NiAVObject *apParticle) {
    pWidgetA[MPC_NAME]->SetText(apParticle->GetName(), false);
}

void MPSParticleRow::SetEmitter(BSMasterParticleSystem::DebugInfo &arInfo) {
    char numA[64] = {0};
    unsigned int uimaxemitter = 0;
    if (arInfo.uiChildCount > 0)
        uimaxemitter = arInfo.uiChildMaxEmitterCount[0];
    for (unsigned int i = 1; i < arInfo.uiChildCount; ++i)
        uimaxemitter = BSMIN(arInfo.uiChildMaxEmitterCount[i], uimaxemitter);
    BSsprintf(numA, sizeof(numA), "%u/%u/%u/%u", arInfo.uiChildCount, arInfo.uiEmitterCount, uimaxemitter, arInfo.uiModifierCount);
    pWidgetA[MPC_EMITTER]->SetText(numA, false);
}

ParticlesTabBase::ParticlesTabBase(BSGUIOverlay &arOverlay, BSGUIWidget::Info &arInfo, const char *apName)
    : pName(apName), iStartIndex(0), iSelection(0), bDisplayed(false) {
    BSGUIWidget::Info widgetInfo(arInfo);
    unsigned int x = arInfo.Position.x;
    unsigned int y = arInfo.Position.y;
    unsigned int w = arInfo.Dimensions.x;
    unsigned int h = BasicOverlay::uiBUTTONH;
    ListSize.x = w;

    widgetInfo.Position = BSTPoint2<unsigned int>(x, y);
    widgetInfo.Dimensions = BSTPoint2<unsigned int>(w, h);
    BarButtonA.Add("<<", 0u);
    BarButtonA.Add(">>", 1u);
    BarButtonA.Add("^", 2u);
    BarButtonA.Add("v", 3u);
    BarButtonA.Add("Active", 4u);
    pButtonBar = static_cast<IBSButtonBar *>(arOverlay.AddWidget(InterfaceStrings::QButtonBarWidget(), widgetInfo));
    pButtonBar->SetupButtons(BarButtonA);
    pButtonBar->SetPressCallback(&BarButtonCallback);
    pButtonBar->SetButtonWidth(w / BarButtonA.QSize());
    Add(pButtonBar);

    arInfo = widgetInfo;
}

ParticlesTabBase::~ParticlesTabBase() {
    for (unsigned int I = 0; I < ParticleRowA.QSize(); ++I)
        delete ParticleRowA[I];
}

unsigned int ParticlesTabBase::QParticleCount() const {
    return ParticleA.QSize();
}

void ParticlesTabBase::SetDisplayed() {
    bDisplayed = true;
}

void ParticlesTabBase::Update(bool abCurrent) {
    if (abCurrent) {
        int iindex = iStartIndex;
        int iParticles = ParticleA.QSize();
        int irows = ParticleRowA.QSize();
        int iselected = iSelection - iStartIndex;
        int I = 0;
        for (; I < irows && iindex < iParticles; ++I, ++iindex) {
            NiAVObject *pparticle = ParticleA[iindex];
            if (pparticle) {
                bool bselected = I == iselected;
                ParticleRowA[I]->Update(bselected, pparticle, iindex);
            }
        }

        for (; I < irows; ++I)
            ParticleRowA[I]->ShowHide(false);
    }
    bDisplayed = true;
}

// The list is built again after it has been displayed.
void ParticlesTabBase::AddParticle(NiAVObject *apObject, bool) {
    if (bDisplayed) {
        ParticleA.Clear();
        bDisplayed = false;
    }
    ParticleA.Add(apObject);
}

bool ParticlesTabBase::ProcessInput(BasicOverlay *apOverlay, const BSFixedString &arEvent) {
    bool bhandled = false;
    if (BSOverlayInput::Up() == arEvent) {
        AdjustSelection(*apOverlay, -1);
        bhandled = true;
    } else if (BSOverlayInput::Down() == arEvent) {
        AdjustSelection(*apOverlay, 1);
        bhandled = true;
    } else if (UserEvents::QClick() == arEvent) {
        bhandled = TryParticleClick(apOverlay);
    }
    return bhandled;
}

bool ParticlesTabBase::AdjustSelection(BSGUIOverlay &arOverlay, int aiAdjust) {
    int iold = iSelection;
    iSelection += aiAdjust;
    ClampSelection();

    bool bnew = iold != iSelection;
    if (bnew)
        CalcStartIndex();
    return bnew;
}

bool ParticlesTabBase::TryParticleClick(BasicOverlay *apOverlay) {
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

void ParticlesTabBase::CalcStartIndex() {
    int idif = iSelection - iStartIndex;
    if (idif < 0 && iSelection >= 0)
        iStartIndex = iSelection;
    else if (idif >= iPARTICLESPERPAGE)
        iStartIndex = BSMAX(iSelection - iPARTICLESPERPAGE + 1, 0);
}

void ParticlesTabBase::ClampSelection() {
    if (iSelection < 0) {
        iSelection = 0;
    } else {
        int iParticles = ParticleA.QSize();
        if (iSelection >= iParticles)
            iSelection = iParticles - 1;
    }
}

ParticlesOverlay::~ParticlesOverlay() {
    BSAVObjectEventSource::QEventSource().UnregisterSink(this);
    delete pTabGroup;
}

void ParticlesOverlay::Update() {
    BasicOverlay::Update();
    if (QShown()) {
        if (!QMinimized())
            pTabGroup->Update();

        QTab(T_PARTICLES)->SetDisplayed();
        QTab(T_MPS)->SetDisplayed();

        unsigned int uitotal1 = QTab(T_PARTICLES)->QParticleCount();
        SetParticleCount(uitotal1, QTab(T_MPS)->QParticleCount());
    }
}

ParticlesTab *ParticlesOverlay::QCurrentTab() const {
    return static_cast<ParticlesTab *>(pTabGroup->QCurrentTab());
}

ParticlesTab *ParticlesOverlay::QTab(TABID aeTab) const {
    return static_cast<ParticlesTab *>(pTabGroup->QTab(aeTab));
}

ParticlesOverlay::TABID ParticlesOverlay::QCurrentTabIndex() const {
    return static_cast<TABID>(pTabGroup->QCurrentTabIndex());
}

void ParticlesOverlay::ToggleShowInactive() {
    bShowInactive.BoolR() = !bShowInactive.Bool();
}

bool ParticlesOverlay::QShowInactive() const {
    return bShowInactive.Bool();
}

BSEventNotifyControl ParticlesOverlay::ProcessEvent(const BSAVObjectEvent &arEvent, BSTEventSource<BSAVObjectEvent> *) {
    NiAVObject *pobj = arEvent.QObject();
    TABID eid = T_COUNT;
    switch (arEvent.QType()) {
    case BSAVObjectEvent::PARTICLE_UPDATE: {
        NiParticleSystem *ppart = static_cast<NiParticleSystem *>(pobj->IsParticlesGeom());
        if (QShowInactive() || ppart->QLODEmitScale() > 0.0099f)
            eid = T_PARTICLES;
        break;
    }
    case BSAVObjectEvent::MPS_UPDATE:
        eid = T_MPS;
        break;
    }
    if (eid != T_COUNT) {
        ParticlesTab *ptab = QTab(eid);
        ptab->AddParticle(pobj, QCurrentTabIndex() == eid);
    }
    return Continue;
}

void ParticlesOverlay::DoSetPosition() {
    iStartPosX.IntR() = QInfo().Position.x;
    iStartPosY.IntR() = QInfo().Position.y;
}

void ParticlesOverlay::ProcessInput(const BSFixedString &arEvent) {
    if (BSOverlayInput::F1() == arEvent) {
        SetCurrentTab(T_PARTICLES);
    } else if (BSOverlayInput::F2() == arEvent) {
        SetCurrentTab(T_MPS);
    } else if (BSOverlayInput::LTrigger() == arEvent) {
        unsigned int uiindex = QCurrentTabIndex();
        if (uiindex > 0)
            SetCurrentTab(uiindex - 1);
    } else if (BSOverlayInput::RTrigger() == arEvent) {
        unsigned int uiindex = QCurrentTabIndex();
        if (uiindex < T_COUNT)
            SetCurrentTab(uiindex + 1);
    } else {
        bool bhandled = pTabGroup->ProcessInput(arEvent);
        if (!bhandled)
            BasicOverlay::ProcessInput(arEvent);
    }
}

void ParticlesOverlay::ShowHide() {
    bool bmin = QMinimized();
    bMinimizedINI.BoolR() = bmin;
    pTabGroup->ShowHide(!bmin);
}

void ParticlesOverlay::CalcDimensions(BSTPoint2<unsigned int> &arSize) {
    arSize = QSize();
    unsigned int h = QMinimized() ? uiMINHEIGHT : arSize.y;
    arSize.y = h;
}

void ParticlesOverlay::SetCurrentTab(unsigned int auiIndex) {
    uiCurrentTab.UIntR() = auiIndex;
    pTabGroup->SetCurrentTabIndex(auiIndex);
}

void ParticlesOverlay::SetParticleCount(unsigned int auiParticles, unsigned int auiMPS) {
    char tempStringA[64];
    BSsprintf(tempStringA, sizeof(tempStringA), "Particles/MPS: %u/%u", auiParticles, auiMPS);
    pParticles->SetText(tempStringA, false);
}

const BSFixedString ParticlesOverlay::NameS("Particles");

SettingT<DPageSettingCollection> ParticlesOverlay::uiCurrentTab("uCurrentTab:Particles", 0u);

SettingT<DPageSettingCollection> ParticlesOverlay::uiMaxParticles("uMaxParticles:Particles", 20u);

SettingT<DPageSettingCollection> ParticlesOverlay::bShowInactive("bShowInactive:Particles", true);

SettingT<DPageSettingCollection> ParticlesOverlay::iStartPosX("iX:Particles", 30);

SettingT<DPageSettingCollection> ParticlesOverlay::iStartPosY("iY:Particles", 30);

SettingT<DPageSettingCollection> ParticlesOverlay::bMinimizedINI("bMinimized:Particles", true);

BasicOverlay::CInfo ParticlesOverlay::CreateInfo(ParticlesOverlay::NameS, BSTPoint2<unsigned int>(0, 0), BSTPoint2<unsigned int>(uiREGWIDTH, uiREGHEIGHT));

AutoRegisterCreator<ParticlesOverlay, BSTCreateFactoryManager<BSFixedString, BSGUIOverlay, 64> > registerParticlesOverlay(ParticlesOverlay::NameS);

void ParticlesTabBase::BarButtonCallback(const IBSButtonBar::PressResult &arResult) {
    ParticlesOverlay *poverlay = static_cast<ParticlesOverlay *>(arResult.pOverlay);
    ParticlesTabBase *ptab = poverlay->QCurrentTab();
    switch (arResult.uiButtonIndex) {
    case 0:
        ptab->AdjustSelection(*poverlay, -iPARTICLESPERPAGE);
        break;
    case 1:
        ptab->AdjustSelection(*poverlay, iPARTICLESPERPAGE);
        break;
    case 2:
        ptab->AdjustSelection(*poverlay, -1);
        break;
    case 3:
        ptab->AdjustSelection(*poverlay, 1);
        break;
    case 4:
        poverlay->ToggleShowInactive();
        break;
    }
}
