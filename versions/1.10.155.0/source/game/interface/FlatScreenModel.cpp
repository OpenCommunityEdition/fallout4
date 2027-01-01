#include "bscore/bstevent.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/ui.h"
#include "game/interface/flatscreenmodel.h"
#include "game/interface/interface3drenderer.h"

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
