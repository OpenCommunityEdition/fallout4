#include <intrin.h>
#include "bscore/bstevent.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/ui.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "game/gameenums.h"
#include "game/interface/flatscreenmodel.h"
#include "game/interface/interface3drenderer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitransform.h"

extern SettingT<INISettingCollection> fUIFlatModel_TranslateX;
extern SettingT<INISettingCollection> fUIFlatModel_TranslateY;
extern SettingT<INISettingCollection> fUIFlatModel_TranslateZ;
extern SettingT<INISettingCollection> sFlatModelMaterial;
extern SettingT<INISettingCollection> sFlatModelMaterial_Shadow;
extern SettingT<INISettingCollection> sFlatModelMesh_Shadow;

SettingT<INISettingCollection> sFlatModelNif("sFlatModelNif:Interface", "Interface/Objects/HUDGlassFlat.nif");
SettingT<INISettingCollection> sFlatModelNif16x10("sFlatModelNif16x10:Interface", "Interface/Objects/HUDGlassFlat16x10.nif");
SettingT<INISettingCollection> sFlatModelMesh("sFlatModelMesh:Interface", "HUDGlassFlat");
SettingT<INISettingCollection> sFlatModelMesh_Shadow("sFlatModelMesh_Shadow:Interface", "HUDShadowFlat");
SettingT<INISettingCollection> sFlatModelMaterial("sFlatModelMaterial:Interface", "Materials\\Interface\\HUDGlassFlat.BGEM");
SettingT<INISettingCollection> sFlatModelMaterial_Shadow("sFlatModelMaterial_Shadow:Interface", "Materials\\Interface\\ModMenuShadow.BGEM");
SettingT<INISettingCollection> fUIFlatModel_TranslateX("fUIFlatModel_TranslateX:Interface", 0.0f);
SettingT<INISettingCollection> fUIFlatModel_TranslateY("fUIFlatModel_TranslateY:Interface", 350.0f);
SettingT<INISettingCollection> fUIFlatModel_TranslateZ("fUIFlatModel_TranslateZ:Interface", 0.0f);

Interface3D::Renderer *FlatScreenModel::GetRenderer() {
    return Interface3D::Renderer::GetByName(CustomRendererName);
}

BSEventNotifyControl FlatScreenModel::ProcessEvent(const UIAdvanceMenusFunctionCompleteEvent &arUIAdvanceMenusFunctionCompleteEvent,
                                                   BSTEventSource<UIAdvanceMenusFunctionCompleteEvent> *apTEventSource) {
    Interface3D::Renderer *pByName = Interface3D::Renderer::GetByName(CustomRendererName);
    if (pByName) {
        bool bCustomRendererHasQuads = UI::QInstance().CustomRendererHasQuads(CustomRendererName);
        if (bCustomRendererHasQuads != pByName->QEnabled()) {
            if (bCustomRendererHasQuads)
                pByName->Enable(false);
            else
                pByName->Disable();
        }
    }
    return Continue;
}

void FlatScreenModel::InitModel() {
    NiPointer<NiNode> spdbGlass(hModel->QData()->IsNode());
    spdbGlass->SetTranslate(NiPoint3(fUIFlatModel_TranslateX.uValue.f, fUIFlatModel_TranslateY.uValue.f, fUIFlatModel_TranslateZ.uValue.f));
    NiUpdateData data;
    spdbGlass->Update(data);
    Interface3D::Renderer *effect = Interface3D::Renderer::GetByName(Get3DRendererName());
    effect->MainScreen_SetScreenAttached3D(spdbGlass);
    effect->Offscreen_SetDisplayMode(Interface3D::SM_SCREEN_ATTACHED, 0, sFlatModelMaterial.uValue.str);
    effect->MainScreen_EnableScreenAttached3DMasking(sFlatModelMesh_Shadow.uValue.str, sFlatModelMaterial_Shadow.uValue.str);
    effect->Offscreen_SetPostEffect(Interface3D::PE_HUD_GLASS);
    effect->MainScreen_SetPostAA(true);
    effect->MainScreen_SetBackgroundMode(Interface3D::BG_LIVE);
    effect->Offscreen_SetRenderTargetSize(Interface3D::OM_FULL_FRAME);
}
