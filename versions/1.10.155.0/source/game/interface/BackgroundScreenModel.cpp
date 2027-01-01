#include "bsmain/xinisetting.h"
#include "bsresource/bsresourceentry.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/backgroundscreenmodel.h"
#include "game/interface/interface3drenderer.h"
#include "gamebryo/corelibs/nimain/ninode.h"

namespace InterfaceStrings { const BSFixedString &QBackgroundScreenModel(); }

SettingT<INISettingCollection> fUIBackgroundModel_TranslateX("fUIBackgroundModel_TranslateX:Interface", 0.0f);
SettingT<INISettingCollection> fUIBackgroundModel_TranslateY("fUIBackgroundModel_TranslateY:Interface", 475.0f);
SettingT<INISettingCollection> fUIBackgroundModel_TranslateZ("fUIBackgroundModel_TranslateZ:Interface", 0.0f);

Interface3D::Renderer *BackgroundScreenModel::GetRenderer() {
    return Interface3D::Renderer::GetByName(InterfaceStrings::QBackgroundScreenModel());
}

void BackgroundScreenModel::Show(bool Translucent, bool ForceReset) {
    if (!bShowing || ForceReset) {
        hModelTranslucent->QData()->SetAppCulled(!Translucent);
        hModel->QData()->SetAppCulled(Translucent);
        Interface3D::Renderer::GetByName(InterfaceStrings::QBackgroundScreenModel())->Enable(false);
        bShowing = true;
    }
}

void BackgroundScreenModel::Hide() {
    if (bShowing) {
        Interface3D::Renderer::GetByName(InterfaceStrings::QBackgroundScreenModel())->Disable();
        bShowing = false;
    }
}
