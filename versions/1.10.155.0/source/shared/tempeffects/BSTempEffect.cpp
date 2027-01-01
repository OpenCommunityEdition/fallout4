#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "game/savegame/buffers/bgssaveloadbuffer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "shared/tempeffects/bstempeffect.h"

extern bool bTempEffectFactoriesInitialized;
extern ITempEffectFactory *pTempEffectFactoriesA[12];

const NiRTTI BSTempEffect::ms_RTTI("BSTempEffect", nullptr);

namespace {

void InitializeFactories() {
    if (!bTempEffectFactoriesInitialized) {
        memset(pTempEffectFactoriesA, 0, 96);
        bTempEffectFactoriesInitialized = true;
    }
}

}  // namespace

ITempEffectFactory *ITempEffectFactory::GetFactory(unsigned char aucType) {
    if (!bTempEffectFactoriesInitialized) {
        memset(pTempEffectFactoriesA, 0, 96);
        bTempEffectFactoriesInitialized = true;
    }
    if (aucType < 12)
        return pTempEffectFactoriesA[aucType];
    return 0;
}

void ITempEffectFactory::RegisterFactory(unsigned char aucType, ITempEffectFactory *apFactory) {
    if (!bTempEffectFactoriesInitialized) {
        memset(pTempEffectFactoriesA, 0, 96);
        bTempEffectFactoriesInitialized = true;
    }
    if (aucType < 12)
        pTempEffectFactoriesA[aucType] = apFactory;
}

void ITempEffectFactory::UnregisterFactory(unsigned char aucType) {
    if (!bTempEffectFactoriesInitialized) {
        memset(pTempEffectFactoriesA, 0, 96);
        bTempEffectFactoriesInitialized = true;
    }
    if (aucType < 12)
        pTempEffectFactoriesA[aucType] = 0;
}

namespace {

ConcreteTempEffectFactory<BSTempEffect, 7> sDefaultTempEffectFactory;
ConcreteTempEffectFactory<BSTempEffect, 1> sWeaponBloodTempEffectFactory;
ConcreteTempEffectFactory<BSTempEffect, 4> sParticleTempEffectFactory;
ConcreteTempEffectFactory<BSTempEffect, 5> sDebrisTempEffectFactory;

}  // namespace

BSTempEffect::BSTempEffect() : fLifetime(0.0f), pCell(0), fAge(0.0f), bInitialized(false), uiEffectID(0) {}

BSTempEffect::~BSTempEffect() {
    pCell = 0;
    fLifetime = 0.0f;
    fAge = 0.0f;
    bInitialized = false;
}

BSTempEffect *BSTempEffect::CreateEffectForLoadGame(TEMP_EFFECT_TYPE aeType) {
    if (!bTempEffectFactoriesInitialized) {
        memset(pTempEffectFactoriesA, 0, 96);
        bTempEffectFactoriesInitialized = true;
    }
    if (static_cast<unsigned char>(aeType) < 12 && pTempEffectFactoriesA[static_cast<unsigned char>(aeType)])
        return pTempEffectFactoriesA[static_cast<unsigned char>(aeType)]->Create();
    return 0;
}

void BSTempEffect::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) {
    apSaveGameBuffer->SaveData(&fLifetime, 4, 0);
    apSaveGameBuffer->SaveData(&fAge, 4, 0);
    apSaveGameBuffer->SaveData(&bInitialized, 1, 0);
    apSaveGameBuffer->SaveData(&uiEffectID, 4, 0);
}

void BSTempEffect::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadDataEndian(&fLifetime, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&fAge, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&bInitialized, 1, 1);
    apLoadGameBuffer->LoadDataEndian(&uiEffectID, 4, 4);
}

void BSTempEffect::FinishLoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {}

bool BSTempEffect::IsInterfaceEffect() const {
    return false;
}

void BSTempEffect::Push() {}

void BSTempEffect::Pop() {}

bool BSTempEffect::GetStackable() const {
    return false;
}

bool BSTempEffect::GetStackableMatch(BSTempEffect *apTempEffect) const {
    return false;
}

NiAVObject *BSTempEffect::Get3D() const {
    return 0;
}

void BSTempEffect::HandleDeferredDelete() {
    pCell = 0;
    HandleDeferredDeleteImpl();
}
