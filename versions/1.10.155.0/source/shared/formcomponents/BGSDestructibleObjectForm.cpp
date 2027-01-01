#include <float.h>
#include "bscore/bsassert.h"
#include "bscore/bscriticalsection.h"
#include "bscore/bstarray.h"
#include "bscore/memorymanager.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/setting.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitmap.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/bgsdestructibleobjectform.h"
#include "shared/formcomponents/bgsmodelmaterialswap.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/misc/globalfunc.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/gameplay/bgsdamagetype.h"
#include "shared/tesforms/objects/bgsexplosion.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern SettingT<GameSettingCollection> fDangerousObjectExplosionDamage;
extern SettingT<GameSettingCollection> fDangerousObjectExplosionRadius;
namespace Destructible { NiTMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, unsigned int> &QDestructibleObjects(); }

DestructibleObjectData::~DestructibleObjectData() {
    for (unsigned int i = 0; i < cNumStages; ++i)
        delete pStagesArray[i];
    delete[] pStagesArray;
}

namespace Destructible {

BSCriticalSection PreloadedModelLock;

}  // namespace Destructible

void DestructibleObjectMapManager::KillSDM() {
    Destructible::QDestructibleObjects().RemoveAll();
}

DestructibleObjectStage::~DestructibleObjectStage() {
    delete pReplacementModel;
}

void DestructibleObjectStage::CreateReplacementModel() {
    if (!pReplacementModel)
        pReplacementModel = new BGSModelMaterialSwap;
}

BGSDestructibleObjectForm::BGSDestructibleObjectForm() : pData(0) {}

BGSDestructibleObjectForm::~BGSDestructibleObjectForm() {
    BGSDestructibleObjectForm::ClearDataComponent();
}

void BGSDestructibleObjectForm::KillSDM() {}

void BGSDestructibleObjectForm::InitializeDataComponent() {
    pData = 0;
}

void BGSDestructibleObjectForm::ClearDataComponent() {
    DestructibleObjectData *pData2 = pData;
    delete pData2;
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

int BGSDestructibleObjectForm::GetModelSwapIndex(TESForm *apForm, TESModel *apModelSwap) {
    BGSDestructibleObjectForm *pdestruct = GetDestructionForm(apForm);
    if (!pdestruct)
        return -1;
    DestructibleObjectData *pdata = pdestruct->GetData();
    if (!pdata)
        return -1;
    unsigned int i = pdata->cNumStages;
    unsigned int index = 0;
    if (!i)
        return -1;
    DestructibleObjectStage **data = pdata->pStagesArray;
    for (; index < i; ++index) {
        DestructibleObjectStage *entry = data[index];
        if (entry->pReplacementModel == apModelSwap)
            return index;
    }
    return -1;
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

void BGSDestructibleObjectForm::DamageObject(TESObjectREFR *apRef, const ActorValueInfo *apResistance, float afDamage, bool abSelfDamage) {
    float ffinalDamage = afDamage;
    ForEachDamageType([&](TESForm *apForm, unsigned int auiValue) -> BSContainer::ForEachResult {
        if (apForm && apForm->GetFormType() == DMGT_ID && auiValue) {
            const BGSDamageType *pdamageType = static_cast<const BGSDamageType *>(apForm);
            if (pdamageType->QResistance() == apResistance) {
                float fresist = auiValue * 0.01f;
                ffinalDamage *= 1.0f - (fresist > 1.0f ? 1.0f : fresist);
            }
        }
        return BSContainer::Continue;
    });
    DamageObject(apRef, ffinalDamage, abSelfDamage);
}

void BGSDestructibleObjectForm::FindModelSwapNodes(NiAVObject *apRoot, BSTArray<NiNode *> &arNodeArray) {
    if (!apRoot)
        return;
    NiNode *pnode = apRoot->IsNode();
    if (pnode && pnode->GetName() != FixedStrings::strRefAttachNode) {
        if (pnode->GetName().QString() && pnode->GetName() == FixedStrings::strModelSwapNode)
            arNodeArray.Add(pnode);
        for (unsigned int i = 0; i < pnode->GetArrayCount(); ++i)
            FindModelSwapNodes(pnode->GetAt(i), arNodeArray);
    }
}

bool BGSDestructibleObjectForm::IsDangerousObject(TESForm *apForm) {
    BGSDestructibleObjectForm *pdestructionForm = GetDestructionForm(apForm);
    if (pdestructionForm && pdestructionForm->GetData()) {
        unsigned int i = pdestructionForm->GetData()->cNumStages;
        for (unsigned int i2 = 0; i2 < i; ++i2) {
            BGSExplosion *pexplosion = pdestructionForm->GetData()->pStagesArray[i2]->pExplosion;
            if (pexplosion && pexplosion->GetOuterRadius() >= fDangerousObjectExplosionRadius.uValue.f
                && pexplosion->GetDamage() >= fDangerousObjectExplosionDamage.uValue.f)
                return true;
        }
    }
    return false;
}

float BGSDestructibleObjectForm::CalculateDangerousExplosionDamage(unsigned char acCurrentHealthPercentage, float afRequiredRadius,
    float afRequiredDamage, BGSExplosion **apOutExplosion) {
    DestructibleObjectData *table = pData;
    float fdamage = FLT_MAX;
    unsigned int i = 0;
    unsigned int count = table->cNumStages;
    if (count) {
        DestructibleObjectStage **pData = table->pStagesArray;
        do {
            DestructibleObjectStage *pstage = *pData;
            if (pstage->cHealthPercentage < acCurrentHealthPercentage) {
                BGSExplosion *item = pstage->pExplosion;
                if (item && !(afRequiredRadius > item->GetOuterRadius()) && !(afRequiredDamage > item->GetDamage())) {
                    fdamage = (acCurrentHealthPercentage - pstage->cHealthPercentage) * 0.01f * table->iHealth;
                    if (apOutExplosion)
                        *apOutExplosion = pstage->pExplosion;
                    break;
                }
            }
            i++;
            pData++;
        } while (i < count);
    }
    return fdamage;
}

float BGSDestructibleObjectForm::CalculateDangerousExplosionTerminalTime(unsigned char acCurrentHealthPercentage,
    float afRequiredRadius, float afRequiredDamage, BGSExplosion **apOutExplosion, bool *apOutIsObjectBeingDestroyed) {
    float fterminalTime = 0.0f;
    unsigned int uilastStageSelfDPS = 0;
    float fcurrentHealth = static_cast<float>(pData->iHealth) * acCurrentHealthPercentage * 0.01f;
    for (unsigned int i = 0; i < pData->cNumStages; ++i) {
        DestructibleObjectStage *pstage = pData->pStagesArray[i];
        if (pstage->cHealthPercentage < acCurrentHealthPercentage) {
            if (!uilastStageSelfDPS)
                break;
            float fnewHealth = static_cast<float>(pData->iHealth) * pstage->cHealthPercentage * 0.01f;
            fterminalTime += (fcurrentHealth - fnewHealth) / uilastStageSelfDPS;
            fcurrentHealth = fnewHealth;
            if (apOutIsObjectBeingDestroyed && !*apOutIsObjectBeingDestroyed)
                *apOutIsObjectBeingDestroyed = (pstage->cFlags & 4) != 0;
            BGSExplosion *pExplosion = pstage->pExplosion;
            if (pExplosion && afRequiredRadius <= pExplosion->GetOuterRadius() && afRequiredDamage <= pExplosion->GetDamage()) {
                if (apOutExplosion)
                    *apOutExplosion = pExplosion;
                return fterminalTime;
            }
        }
        uilastStageSelfDPS = pstage->iSelfDamagePerSecond;
    }
    return -1.0f;
}

void BGSDestructibleObjectForm::ClearStages() {
    if (!pData)
        return;
    pData->cNumStages = 0;
    DestructibleObjectStage **payload = pData->pStagesArray;
    delete[] payload;
    pData->pStagesArray = 0;
}

DestructibleObjectStage **BGSDestructibleObjectForm::AllocateStages(unsigned char acStagesCount) {
    if (!acStagesCount)
        return nullptr;

    DestructibleObjectStage **pstages = new DestructibleObjectStage *[acStagesCount];
    for (unsigned int i = 0; i < acStagesCount; ++i)
        pstages[i] = new DestructibleObjectStage;
    return pstages;
}

void BGSDestructibleObjectForm::SortStages() {
    if (pData && pData->cNumStages) {
        for (unsigned int i = 0; i < pData->cNumStages - 1; ++i) {
            unsigned int uimax = i;
            for (unsigned int j = i + 1; j < pData->cNumStages; ++j) {
                if (pData->pStagesArray[j]->cHealthPercentage > pData->pStagesArray[uimax]->cHealthPercentage)
                    uimax = j;
            }
            DestructibleObjectStage *pstage = pData->pStagesArray[uimax];
            for (unsigned int k = uimax; k > i; --k)
                pData->pStagesArray[k] = pData->pStagesArray[k - 1];
            pData->pStagesArray[i] = pstage;
        }
    }
}

void BGSDestructibleObjectForm::AddStage(DestructibleObjectStage *apNewStage) {
    unsigned char cnewStagesCount = pData->cNumStages + 1;
    DestructibleObjectStage **pnewStages = AllocateStages(cnewStagesCount);
    unsigned int uinewStageCounter = 0;
    bool binserted = false;
    for (unsigned int i = 0; i < pData->cNumStages; ++i) {
        if (apNewStage->cHealthPercentage > pData->pStagesArray[i]->cHealthPercentage && !binserted) {
            pnewStages[uinewStageCounter++] = apNewStage;
            binserted = true;
        }
        pnewStages[uinewStageCounter++] = pData->pStagesArray[i];
    }
    if (!binserted)
        pnewStages[uinewStageCounter] = apNewStage;
    DestructibleObjectStage **oldItems = pData->pStagesArray;
    delete[] oldItems;
    pData->cNumStages = cnewStagesCount;
    pData->pStagesArray = pnewStages;
}

void DestructibleObjectStage::Copy(DestructibleObjectStage *apCopy) {
    if (!apCopy)
        return;
    cHealthPercentage = apCopy->cHealthPercentage;
    iSelfDamagePerSecond = apCopy->iSelfDamagePerSecond;
    cModelDamageStage = apCopy->cModelDamageStage;
    cFlags = apCopy->cFlags;
    pExplosion = apCopy->pExplosion;
    pDebris = apCopy->pDebris;
    iDebrisCount = apCopy->iDebrisCount;
    if (pReplacementModel) {
        delete pReplacementModel;
        pReplacementModel = 0;
    }
    if (apCopy->pReplacementModel) {
        BGSModelMaterialSwap *clone = new BGSModelMaterialSwap;
        pReplacementModel = clone;
        pReplacementModel->CopyComponent(apCopy->pReplacementModel);
    }
    cSequenceName = apCopy->cSequenceName;
}

void DestructibleObjectStage::CheckReplacementModel() {
    if (pReplacementModel) {
        if (pReplacementModel->QModelAsFixedString().QLength() == 0) {
            delete pReplacementModel;
            pReplacementModel = 0;
        }
    }
}
