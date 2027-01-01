#include "bscore/memorymanager.h"
#include "bsdevices/xprefsettings.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/bgsmodelmaterialswap.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesproduceform.h"
#include "shared/misc/bgslocalizedstring.h"
#include "shared/speedtree/bstreemanager.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjecttree.h"
#include "shared/tesforms/objects/tesobjecttree_defs.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace { BaseFormComponent *GetComponentsTREE(TESForm *, unsigned int); }

namespace {

RegisterComponentAccessFunction TREEregister(40, GetComponentsTREE);

}  // namespace

TESObjectTREE::TESObjectTREE() : pBaseData(0) {
    SetFormType(TREE_ID);
    Data.fTrunkFlexibility = 1.0f;
    Data.fBranchFlexibility = 1.0f;
    Data.fTrunkAmplitude = 0.03f;
    Data.fFrontAmplitude = 0.6f;
    Data.fBackAmplitude = 0.2f;
    Data.fSideAmplitude = 0.4f;
    Data.fFrontFrequency = 0.075f;
    Data.fBackFrequency = 0.025f;
    Data.fSideFrequency = 0.035f;
    Data.fLeafFlexibility = 1.0f;
    Data.fLeafAmplitude = 1.0f;
    Data.fLeafFrequency = 1.0f;
    eType = TREE_TYPE_TALL_AND_THIN;
}

TESObjectTREE::~TESObjectTREE() {
    TESForm::ClearData();
    delete pBaseData;
}

void TESObjectTREE::InitializeData() {
    Data.fTrunkFlexibility = 1.0f;
    Data.fBranchFlexibility = 1.0f;
    Data.fTrunkAmplitude = 0.03f;
    Data.fFrontAmplitude = 0.6f;
    Data.fBackAmplitude = 0.2f;
    Data.fSideAmplitude = 0.4f;
    Data.fFrontFrequency = 0.075f;
    Data.fBackFrequency = 0.025f;
    Data.fSideFrequency = 0.035f;
    Data.fLeafFlexibility = 1.0f;
    Data.fLeafAmplitude = 1.0f;
    Data.fLeafFrequency = 1.0f;
    eType = TREE_TYPE_TALL_AND_THIN;
}

bool TESObjectTREE::ReplaceModel() {
    BSTreeManager::QInstance().SetTreeFlexibility(this, Data.fTrunkFlexibility, BSTreeManager::TREE_PART_TRUNK);
    BSTreeManager::QInstance().SetTreeFlexibility(this, Data.fBranchFlexibility, BSTreeManager::TREE_PART_BRANCH);
    return TESObject::ReplaceModel();
}

void TESObjectTREE::OnRemove3D(NiAVObject *ap3D) {
    BSTreeManager::QInstance().RemoveTree(ap3D);
}

void TESObjectTREE::OnCheckModels() {}

void TESObjectTREE::OnCopyReference() {}

void TESObjectTREE::OnFinishScale() {}

bool TESObjectTREE::Activate(TESObjectREFR *apREFR, TESObjectREFR *apREFR2, TESBoundObject *apBoundObject, int aiValue) {
    if (GetFullNameLength() != 0)
        return HandleActivate(apREFR, apREFR2);
    return false;
}
