#include "bscore/bscoretypes.h"
#include "bsmain/xinisetting.h"
#include "shared/ai/tescondition.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/gameplay/tesconditionfunctions.local.h"
#include "shared/tesforms/gameplay/tesscript.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/bgslocation.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace {

bool FindAliasWithScript::GetFound(float &arfFoundValue) const {
    arfFoundValue = fFoundValue;
    return bFoundAlias;
}

unsigned int GetItemCountFunctor::QCount() const {
    return uiCount;
}

CheckIfItemIsEquippedFunctor::CheckIfItemIsEquippedFunctor(TESObjectREFR &arRef) : fReturn(0.0f), rRef(arRef) {}

BSContainer::ForEachResult CheckIfItemIsEquippedFunctor::operator()(TESForm *apForm) {
    if (apForm->IsBoundObject() && rRef.WearingObject(static_cast<TESBoundObject *>(apForm), 0)) {
        fReturn = 1.0f;
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}

IsRefAtLocationFunctor::IsRefAtLocationFunctor(TESObjectREFR *apActionRef) : pRefObject(apActionRef), fReturn(0.0f) {}

BSContainer::ForEachResult IsRefAtLocationFunctor::operator()(TESForm *apForm) {
    if (apForm->GetFormTypeAsChar() == 107 && static_cast<BGSLocation *>(apForm)->IsRefAtLocation(pRefObject, false)) {
        fReturn = 1.0f;
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}

}  // namespace

SettingT<INISettingCollection> bTestLeftSideCameras("bTestLeftSideCameras:Camera", false);

bool Script::DeprecatedConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue) {
    afReturnValue = 0.0f;
    return true;
}
