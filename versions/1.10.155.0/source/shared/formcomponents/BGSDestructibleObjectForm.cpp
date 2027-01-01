#include "bsmain/bspointerhandle.h"
#include "gamebryo/corelibs/nimain/nitmap.h"
#include "shared/formcomponents/bgsdestructibleobjectform.h"
#include "shared/formcomponents/bgsmodelmaterialswap.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/tesforms/gameplay/bgsdamagetype.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace Destructible { NiTMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, unsigned int> &QDestructibleObjects(); }

void DestructibleObjectMapManager::KillSDM() {
    Destructible::QDestructibleObjects().RemoveAll();
}

DestructibleObjectStage::~DestructibleObjectStage() {
    delete pReplacementModel;
}

BGSDestructibleObjectForm::BGSDestructibleObjectForm() : pData(0) {}

BGSDestructibleObjectForm::~BGSDestructibleObjectForm() {
    BGSDestructibleObjectForm::ClearDataComponent();
}

void BGSDestructibleObjectForm::KillSDM() {}

void BGSDestructibleObjectForm::InitializeDataComponent() {
    pData = 0;
}

bool BGSDestructibleObjectForm::IsDestructible(TESForm *apForm) {
    BGSDestructibleObjectForm *pDestructionForm = GetDestructionForm(apForm);
    if (!pDestructionForm)
        return pDestructionForm != 0;
    return pDestructionForm->pData != 0 && pDestructionForm->pData->cNumStages > 0;
}

unsigned int BGSDestructibleObjectForm::GetObjectHealth(TESForm *apForm) {
    BGSDestructibleObjectForm *pDestructionForm = GetDestructionForm(apForm);
    if (pDestructionForm && pDestructionForm->pData)
        return pDestructionForm->pData->iHealth;
    return 0;
}

TESModel *BGSDestructibleObjectForm::GetModelSwap(TESForm *apForm, int aiModelSwapIndex) {
    BGSDestructibleObjectForm *pDestructionForm = GetDestructionForm(apForm);
    if (pDestructionForm && aiModelSwapIndex != -1 && pDestructionForm->pData && aiModelSwapIndex < pDestructionForm->pData->cNumStages)
        return pDestructionForm->pData->pStagesArray[aiModelSwapIndex]->pReplacementModel;
    return 0;
}

bool BGSDestructibleObjectForm::HasValidStages() {
    return pData != 0 && pData->cNumStages > 0;
}

void BGSDestructibleObjectForm::DamageObject(TESObjectREFR *apRef, const BGSDamageType &arDamageType, float afDamage, bool abSelfDamage) {
    DamageObject(apRef, arDamageType.QResistance(), afDamage, abSelfDamage);
}

void DestructibleObjectStage::CheckReplacementModel() {
    if (pReplacementModel) {
        if (pReplacementModel->QModelAsFixedString().QLength() == 0) {
            delete pReplacementModel;
            pReplacementModel = 0;
        }
    }
}
