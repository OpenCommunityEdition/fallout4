#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "game/savegame/bgschangeflags.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "shared/ai/package.h"
#include "shared/ai/packagelist.h"
#include "shared/formcomponents/tesaiform.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/xgamesetting.h"

extern SettingT<INISettingCollection> bFixAIPackagesOnLoad;
extern SettingT<GameSettingCollection> *pConfidenceLevelsA[5];

SettingT<INISettingCollection> bFixAIPackagesOnLoad("bFixAIPackagesOnLoad:General", false);

TESAIForm::~TESAIForm() {
    AIPackList.FreePackageList();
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

void TESAIForm::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    bool enabled = static_cast<unsigned int>(apLoadGameBuffer->GetChangeFlags()) >> 3 & 1 ? true : false;
    if (enabled) {
        AIDATA data;
        apLoadGameBuffer->LoadDataEndian(&data, 24, 1);
        SetAIData(&data);
    }
}
