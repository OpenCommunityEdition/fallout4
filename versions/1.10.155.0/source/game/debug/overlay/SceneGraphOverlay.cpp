#include "bscore/bsstring.h"
#include "bscore/bstpoint2.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bshavok/bsconnectpoint.h"
#include "bsmain/setting.h"
#include "bsmenu/bsguioverlay.h"
#include "bsmenu/bsguiwidget.h"
#include "bsmenu/ibsbuttonbar.h"
#include "bsmenu/ibstextwidget.h"
#include "bsmenu/interfacestrings.h"
#include "bsshader/bsshaderproperty.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "game/debug/overlay/basicoverlay.h"
#include "game/debug/overlay/listbox.h"
#include "game/debug/overlay/scenegraphoverlay.local.h"
#include "game/debug/overlay/xdpagesetting.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "scaleform/render/render_primitive.h"
#include "shared/tesforms/objects/tesobjectdef.h"

namespace BSOverlayInput { const BSFixedString &B(); }
namespace BSOverlayInput { const BSFixedString &Backspace(); }
namespace BSOverlayInput { const BSFixedString &Down(); }
namespace BSOverlayInput { const BSFixedString &Enter(); }
namespace BSOverlayInput { const BSFixedString &F1(); }
namespace BSOverlayInput { const BSFixedString &Left(); }
namespace BSOverlayInput { const BSFixedString &PageDown(); }
namespace BSOverlayInput { const BSFixedString &PageUp(); }
namespace BSOverlayInput { const BSFixedString &Right(); }
namespace BSOverlayInput { const BSFixedString &Up(); }
namespace BSOverlayInput { const BSFixedString &X(); }
extern SettingT<DPageSettingCollection> iStartPosX;
extern SettingT<DPageSettingCollection> iStartPosY;
namespace BSOverlayInput { const BSFixedString &B(); }
namespace BSOverlayInput { const BSFixedString &Backspace(); }
namespace BSOverlayInput { const BSFixedString &Down(); }
namespace BSOverlayInput { const BSFixedString &Enter(); }
namespace BSOverlayInput { const BSFixedString &F1(); }
namespace BSOverlayInput { const BSFixedString &Left(); }
namespace BSOverlayInput { const BSFixedString &PageDown(); }
namespace BSOverlayInput { const BSFixedString &PageUp(); }
namespace BSOverlayInput { const BSFixedString &Right(); }
namespace BSOverlayInput { const BSFixedString &Up(); }
namespace BSOverlayInput { const BSFixedString &X(); }
const unsigned int SceneGraphOverlay::uiREGWIDTH = 400;
const unsigned int SceneGraphOverlay::uiREGHEIGHT = 420;
const unsigned int SceneGraphOverlay::uiLEFTX = 2;
const unsigned int SceneGraphOverlay::uiDESCLINES = 15;
const unsigned int SceneGraphOverlay::uiCHILDLINES = 5;
const char *SceneGraphOverlay::pButtonNameA[] = {"Parent(B)", "Object", "ShaderProp", "Controller", "Collision"};
// The type of the object, and its name if it has one
BSStringT<char, 72, FixedLengthMemoryManagementPol> &
SceneGraphOverlay::MakeName(BSStringT<char, 72, FixedLengthMemoryManagementPol> &arString, NiObject *apObject) {
    if (apObject) {
        arString = apObject->GetRTTI()->GetName();
        NiObjectNET *pn = NiDynamicCast(NiObjectNET, apObject);
        if (pn) {
            arString += ": ";
            arString += pn->GetName().QString() ? pn->GetName().QString() : "No Name";
        }
    } else {
        arString = "None";
    }
    return arString;
}

namespace {

RangedListBox::RangedListBox(BasicOverlay *apOverlay, unsigned int auiLines, unsigned int auiMaxSize, unsigned int auiGrowBy)
    : ListBox(apOverlay), Strings(auiMaxSize, auiGrowBy), iStartIndex(0), uiNumLines(auiLines) {
}

RangedListBox::~RangedListBox() {
    Clear();
}

unsigned int RangedListBox::QStart() {
    return iStartIndex;
}

unsigned int RangedListBox::QNumStrings() {
    return Strings.GetSize();
}

unsigned int RangedListBox::QNumLines() {
    return uiNumLines;
}

NiTPrimitiveArray<char const *> *RangedListBox::QStrings() {
    return &Strings;
}

void RangedListBox::AdjustStart(int aiAdjust) {
    SetStart(iStartIndex + aiAdjust);
}

void RangedListBox::Clear() {
    for (unsigned int I = 0; I < Strings.GetSize(); ++I)
        delete[] Strings.GetAt(I);
    Strings.RemoveAll();
    iStartIndex = 0;
}

void RangedListBox::AddString(BSStringT<char, 72, FixedLengthMemoryManagementPol> &arString) {
    char *pnew = new char[arString.QLength() + 1];
    BSstrcpy(pnew, arString.QLength() + 1, arString.QString());
    Strings.Add(pnew);
}

void RangedListBox::SetStart(int aiStart) {
    int iold = iStartIndex;
    iStartIndex = aiStart;
    BSClamp(iStartIndex, 0, static_cast<int>(Strings.GetSize()) - 1);
    if (iold != iStartIndex)
        Update();
}

void RangedListBox::PageDownOrReset() {
    if (Strings.GetSize() > 0 && static_cast<unsigned int>(iStartIndex) < Strings.GetSize() - 1)
        AdjustStart(uiNumLines);
    else
        SetStart(0);
}

}  // namespace

// Relative to the button before
const BSTPoint2<unsigned int> SceneGraphOverlay::ButtonPositionA[] = {
    BSTPoint2<unsigned int>(5, BasicOverlay::uiBUTTONH), BSTPoint2<unsigned int>(0, BasicOverlay::uiBUTTONH),
    BSTPoint2<unsigned int>(5, BasicOverlay::uiBUTTONH), BSTPoint2<unsigned int>(0, BasicOverlay::uiBUTTONH),
    BSTPoint2<unsigned int>(0, BasicOverlay::uiBUTTONH),
};

const BSTPoint2<unsigned int> SceneGraphOverlay::ButtonSizeA[] = {
    BSTPoint2<unsigned int>(60, BasicOverlay::uiBUTTONH), BSTPoint2<unsigned int>(60, BasicOverlay::uiBUTTONH),
    BSTPoint2<unsigned int>(90, BasicOverlay::uiBUTTONH), BSTPoint2<unsigned int>(90, BasicOverlay::uiBUTTONH),
    BSTPoint2<unsigned int>(90, BasicOverlay::uiBUTTONH),
};

const BSTPoint2<unsigned int> SceneGraphOverlay::TextSizeA[] = {
    BSTPoint2<unsigned int>(uiREGWIDTH - 2, BasicOverlay::uiBUTTONH), BSTPoint2<unsigned int>(uiREGWIDTH - 2, BasicOverlay::uiBUTTONH),
    BSTPoint2<unsigned int>(uiREGWIDTH - 2, BasicOverlay::uiBUTTONH), BSTPoint2<unsigned int>(uiREGWIDTH - 2, BasicOverlay::uiBUTTONH),
    BSTPoint2<unsigned int>(uiREGWIDTH - 2, BasicOverlay::uiBUTTONH),
};

const BSFixedString SceneGraphOverlay::NameS("SceneGraph");

SettingT<DPageSettingCollection> SceneGraphOverlay::iStartPosX("iX:SCENEGRAPH", 60);

SettingT<DPageSettingCollection> SceneGraphOverlay::iStartPosY("iY:SCENEGRAPH", 40);

BasicOverlay::CInfo SceneGraphOverlay::CreateInfo(SceneGraphOverlay::NameS, BSTPoint2<unsigned int>(0, 0), BSTPoint2<unsigned int>(uiREGWIDTH, uiREGHEIGHT));

AutoRegisterCreator<SceneGraphOverlay, BSTCreateFactoryManager<BSFixedString, BSGUIOverlay, 64> > registerSceneGraphOverlay(SceneGraphOverlay::NameS);

SceneGraphOverlay::~SceneGraphOverlay() {
    delete pDescription;
    delete pChildren;
}

void SceneGraphOverlay::SetUserData(void *apData) {
    SetRootObject(static_cast<NiAVObject *>(apData));
}

void SceneGraphOverlay::SetRootObject(NiAVObject *apObject) {
    spRoot = apObject;
    SetCurrentObject(spRoot);
}

void SceneGraphOverlay::ShowHide() {
    bool bmax = !QMinimized();
    for (unsigned int I = 0; I < OT_COUNT; ++I) {
        pButtonBarA[I]->SetVisible(bmax);
        pTextA[I]->SetVisible(bmax);
    }
    pDescription->ShowHide(bmax);
    pChildren->ShowHide(bmax);
}

void SceneGraphOverlay::DoSetPosition() {
    iStartPosX.IntR() = QInfo().Position.x;
    iStartPosY.IntR() = QInfo().Position.y;
}

void SceneGraphOverlay::SetCurrentObject(NiAVObject *apObject) {
    SetDisplayType(OT_OBJECT, false);
    pCurrent = apObject;
    FillData();
}

void SceneGraphOverlay::SetDisplayType(OBJECT_TYPE aeType, bool abRefresh) {
    if (eSelection != aeType) {
        eSelection = aeType;
        if (abRefresh)
            FillDescription();
    }
}

NiObject *SceneGraphOverlay::GetObjectForType(OBJECT_TYPE aeType) {
    if (pCurrent) {
        switch (aeType) {
        case OT_PARENT:
            return pCurrent->GetParent();
        case OT_OBJECT:
            return pCurrent;
        case OT_SHADERPROPERTY: {
            BSGeometry *pgeom = pCurrent->IsGeometry();
            if (pgeom)
                return pgeom->QShaderProperty();
            break;
        }
        case OT_CONTROLLER:
            return pCurrent->GetControllers();
        default:
            if (pCurrent->GetCollisionObject())
                return pCurrent->GetCollisionObject()->IsbhkNPCollisionObject();
            break;
        }
    }
    return nullptr;
}

void SceneGraphOverlay::FillAWidget(OBJECT_TYPE aeType) {
    MakeName(pTextA[aeType], GetObjectForType(aeType));
}

void SceneGraphOverlay::FillDescription() {
    pDescription->Clear();
    NiObject *pobj = GetObjectForType(eSelection);
    if (pobj)
        pobj->GetViewerStrings(pDescription->QStrings());
    pDescription->Update();
}

void SceneGraphOverlay::FillChildren() {
    pChildren->Clear();
    BSStringT<char, 72, FixedLengthMemoryManagementPol> tempName;
    NiNode *pn = pCurrent ? pCurrent->IsNode() : nullptr;
    if (pn) {
        for (unsigned int I = 0; I < pn->GetArrayCount(); ++I) {
            MakeName(tempName, pn->GetAt(I));
            pChildren->AddString(tempName);
        }
    } else {
        tempName = "NA";
        pChildren->AddString(tempName);
    }
    pChildren->Update();
}

void SceneGraphOverlay::MakeName(IBSTextWidget *apDest, NiObject *apObject) {
    BSStringT<char, 72, FixedLengthMemoryManagementPol> name;
    apDest->SetText(MakeName(name, apObject).QString(), false);
}

void SceneGraphOverlay::GotoParent() {
    if (pCurrent && pCurrent->GetParent())
        SetCurrentObject(pCurrent->GetParent());
}

void SceneGraphOverlay::GotoChild() {
    NiNode *pn = pCurrent ? pCurrent->IsNode() : nullptr;
    if (pn) {
        unsigned int uiindex = pChildren->QStart();
        if (uiindex < pn->GetArrayCount()) {
            NiAVObject *pav = pn->GetAt(uiindex);
            if (pav)
                SetCurrentObject(pav);
        }
    }
}

void SceneGraphOverlay::ButtonCallback(const IBSButtonBar::PressResult &arResult) {
    SceneGraphOverlay *poverlay = static_cast<SceneGraphOverlay *>(arResult.pOverlay);
    if (arResult.uiCallbackValue != OT_PARENT)
        poverlay->SetDisplayType(static_cast<OBJECT_TYPE>(arResult.uiCallbackValue), true);
    else
        poverlay->GotoParent();
}

void SceneGraphOverlay::ChildButtonCallback(const IBSButtonBar::PressResult &arResult) {
    SceneGraphOverlay *poverlay = static_cast<SceneGraphOverlay *>(arResult.pOverlay);
    if (poverlay)
        poverlay->pChildren->PageDownOrReset();
}

void SceneGraphOverlay::DescriptionButtonCallback(const IBSButtonBar::PressResult &arResult) {
    SceneGraphOverlay *poverlay = static_cast<SceneGraphOverlay *>(arResult.pOverlay);
    if (poverlay)
        poverlay->pDescription->PageDownOrReset();
}
