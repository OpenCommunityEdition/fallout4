#include <string.h>
#include <windows.h>
#include "bscore/memorymanager.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "game/savegame/bgschangeflags.h"
#include "game/savegame/bgssaveloadstructs.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "shared/ai/package.h"
#include "shared/ai/packagelist.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/tesaiform.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/xgamesetting.h"

extern SettingT<INISettingCollection> bFixAIPackagesOnLoad;
extern SettingT<GameSettingCollection> *pConfidenceLevelsA[5];

SettingT<INISettingCollection> bFixAIPackagesOnLoad("bFixAIPackagesOnLoad:General", false);

TESAIForm::~TESAIForm() {
    AIPackList.FreePackageList();
}

void TESAIForm::InitializeDataComponent() {
    AIData.cAggression = 0;
    AIData.cConfidence = 4;
    AIData.cEnergy = 0;
    AIData.cMorality = 3;
    AIData.cUnused = 0;
    AIData.cAssistance = 0;
    AIData.bAggroRadius = 0;
    AIData.uiAggroRadius[0] = 0;
    AIData.uiAggroRadius[1] = 0;
    AIData.uiAggroRadius[2] = 0;
}

void TESAIForm::ClearDataComponent() {
    AIPackList.FreePackageList();
}

unsigned char TESAIForm::GetAggression() const {
    return static_cast<unsigned char>(AIData.cAggression);
}

unsigned char TESAIForm::GetAssistance() const {
    return static_cast<unsigned char>(AIData.cAssistance);
}

bool TESAIForm::HasAnAggroRadius() const {
    return static_cast<unsigned char>(AIData.bAggroRadius) != 0;
}

void TESAIForm::SetNoSlowApproachAggroRadius(bool abSlow) {
    AIData.bNoSlowApproach = abSlow;
}

unsigned int TESAIForm::GetAggroRadius(unsigned int auiType) const {
    return AIData.uiAggroRadius[auiType];
}

unsigned char TESAIForm::GetConfidence() const {
    return static_cast<unsigned char>(AIData.cConfidence);
}

float TESAIForm::GetConfidenceLevel() const {
    return pConfidenceLevelsA[AIData.cConfidence]->Float();
}

float TESAIForm::GetConfidenceLevel(unsigned char acConfidence) {
    if (acConfidence >= 5)
        return 0.0f;
    return pConfidenceLevelsA[acConfidence]->uValue.f;
}

unsigned char TESAIForm::GetEnergy() const {
    return AIData.cEnergy;
}

PackageList *TESAIForm::GetPackageList() {
    return &AIPackList;
}

void TESAIForm::CopyComponent(BaseFormComponent *apCopyFC) {
    TESAIForm *pCopy = dynamic_cast<TESAIForm *>(apCopyFC);
    if (pCopy) {
        BSmemcpy(&AIData, 16, &pCopy->AIData, 16);
        AIPackList.Copy(&pCopy->AIPackList);
    }
}

void TESAIForm::CopyAIData(TESAIForm *apAIForm) {
    memcpy_s(&AIData, 16, &apAIForm->AIData, 16);
}

void TESAIForm::CopyAIPackageList(TESAIForm *apAIForm) {
    AIPackList.Copy(&apAIForm->AIPackList);
}

void TESAIForm::InitComponent(TESForm *apOwner) {
    if (!bFixAIPackagesOnLoad.uValue.b)
        AIPackList.InitItem(apOwner);
}

bool TESAIForm::HasPackage(TESPackage *apPack) {
    return AIPackList.HasPackage(apPack);
}

void TESAIForm::AddPackage(TESPackage *apPack) {
    AIPackList.AddPackage(apPack);
}

bool TESAIForm::MovePackage(TESPackage *apPack, bool abDown) {
    return AIPackList.MovePackage(apPack, abDown);
}

void TESAIForm::InsertPackageAt(TESPackage *apPack, TESPackage *apInsertAt, bool abAfter) {
    AIPackList.InsertPackageAt(apPack, apInsertAt, abAfter);
}

void TESAIForm::DeletePackage(TESPackage *apPack) {
    AIPackList.RemovePackage(apPack);
}

void TESAIForm::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
    if (apSaveGameBuffer->GetChangeFlags().CheckFlags(8)) {
        AIDATA data;
        data.cAggression = AIData.cAggression;
        data.cConfidence = AIData.cConfidence;
        data.cEnergy = AIData.cEnergy;
        data.cMorality = AIData.cMorality;
        data.cUnused = AIData.cUnused;
        data.cAssistance = AIData.cAssistance;
        data.bAggroRadius = static_cast<unsigned char>(AIData.bAggroRadius);
        data.uiAggroRadius[0] = AIData.uiAggroRadius[0];
        data.uiAggroRadius[1] = AIData.uiAggroRadius[1];
        data.uiAggroRadius[2] = AIData.uiAggroRadius[2];
        data.bNoSlowApproach = AIData.bNoSlowApproach != 0;
        apSaveGameBuffer->SaveDataEndian(&data, 24, 1, 0);
    }
}

void TESAIForm::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    bool enabled = static_cast<unsigned int>(apLoadGameBuffer->GetChangeFlags()) >> 3 & 1 ? true : false;
    if (enabled) {
        AIDATA data;
        apLoadGameBuffer->LoadDataEndian(&data, 24, 1);
        SetAIData(&data);
    }
}
