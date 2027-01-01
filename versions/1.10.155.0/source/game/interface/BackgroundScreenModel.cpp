#include <intrin.h>
#include "bsmain/bsmodeldb.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bsfixedstring.h"
#include "game/gameenums.h"
#include "game/interface/backgroundscreenmodel.h"
#include "game/interface/interface3drenderer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/nimain/nitransform.h"

extern SettingT<INISettingCollection> fUIBackgroundModel_TranslateX;
extern SettingT<INISettingCollection> fUIBackgroundModel_TranslateY;
extern SettingT<INISettingCollection> fUIBackgroundModel_TranslateZ;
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

void BackgroundScreenModel::InitModels() {
    BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits,
        BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs> *pEntry = hModel.operator->();
    NiNode *ptmp = pEntry->QData();
    NiPoint3 kTranslate;
    kTranslate.y = fUIBackgroundModel_TranslateY.Float();
    kTranslate.z = fUIBackgroundModel_TranslateZ.Float();
    kTranslate.x = fUIBackgroundModel_TranslateX.Float();
    ptmp->SetTranslate(kTranslate);
    NiUpdateData data(0.0f, 0);
    pEntry->QData()->Update(data);
    Interface3D::Renderer *pRenderer = Interface3D::Renderer::GetByName(InterfaceStrings::QBackgroundScreenModel());
    pRenderer->Offscreen_SetDisplayMode(Interface3D::SM_SCREEN_ATTACHED, 0, "Materials\\Interface\\HUDGlass.BGEM");
    pRenderer->MainScreen_EnableScreenAttached3DMasking("LoadScreenShadow", "Materials\\Interface\\LoadScreenShadow.BGEM");
    pRenderer->Offscreen_SetPostEffect(Interface3D::PE_HUD_GLASS);
    pRenderer->SetUseFullPremultAlpha(true);
    BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits,
        BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs> *pTranslucentEntry = hModelTranslucent.operator->();
    NiAVObject *pTranslucent = pTranslucentEntry->QData();
    kTranslate.y = fUIBackgroundModel_TranslateY.Float();
    kTranslate.z = fUIBackgroundModel_TranslateZ.Float();
    kTranslate.x = fUIBackgroundModel_TranslateX.Float();
    pTranslucent->SetTranslate(kTranslate);
    pTranslucent->Update(data);
    pRenderer->Offscreen_SetDisplayMode(Interface3D::SM_SCREEN_ATTACHED, 0, "Materials\\Interface\\HUDGlass.BGEM");
    pRenderer->MainScreen_EnableScreenAttached3DMasking("LoadScreenShadow", "Materials\\Interface\\LoadScreenShadow.BGEM");
    pRenderer->Offscreen_SetPostEffect(Interface3D::PE_HUD_GLASS);
    spNode = new NiNode(0);
    spNode->AttachChild(hModel->QData(), true);
    hModel->QData()->SetAppCulled(true);
    spNode->AttachChild(hModelTranslucent->QData(), true);
    NiUpdateData updateData(0.0f, 0);
    spNode->Update(updateData);
    pRenderer->MainScreen_SetScreenAttached3D(spNode);
}

void BackgroundScreenModel::SetAttachedArtObject(NiAVObject *apObj) {
    NiAVObject *held = apObj;
    apObj = 0;
    NiNode *t = spNode;
    if (t->GetChildCount() > 2)
        t->DetachChildAt(2, *reinterpret_cast<NiPointer<NiAVObject> *>(&apObj));
    if (held)
        spNode->AttachChild(held, true);
    NiUpdateData updateData;
    spNode->Update(updateData);
    if (apObj) {
        NiAVObject *pAVObject = apObj;
        pAVObject->DecRefCount();
    }
}
