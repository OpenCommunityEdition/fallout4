#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bsdevices/xprefsettings.h"
#include "bsmain/xinisetting.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/shadowscenenode.h"
#include "game/misc/taskqueueinterface.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/bgsdecalmanager.h"
#include "shared/misc/bgsdecalmanager.local.h"
#include "shared/misc/bgsdecalnode.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tempeffects/bstempeffect.h"
#include "shared/tempeffects/bstempeffectparticle.h"

SettingT<INISettingCollection> BGSDecalManager::fDecalLifetime("fDecalLifetime:Display", 30.0f);
SettingT<INIPrefSettingCollection> BGSDecalManager::iMaxDecalsPerFrame("iMaxDecalsPerFrame:Display", 40);
SettingT<INIPrefSettingCollection> BGSDecalManager::iMaxSkinDecalsPerFrame("iMaxSkinDecalsPerFrame:Display", 8);
SettingT<INIPrefSettingCollection> BGSDecalManager::iMaxDecals("uMaxDecals:Decals", 100u);
SettingT<INISettingCollection> BGSDecalManager::iMaxSkinDecalPerActor("uMaxSkinDecalPerActor:Decals", 25u);
SettingT<INISettingCollection> BGSDecalManager::iMaxSkinDecals("uMaxSkinDecals:Decals", 100u);
SettingT<INISettingCollection> BGSDecalManager::bDecalMultithreaded("bDecalMultithreaded:Decals", false);
SettingT<INISettingCollection> BGSDecalManager::bDecals("bDecals:Decals", true);
SettingT<INISettingCollection> BGSDecalManager::bSkinnedDecals("bSkinnedDecals:Decals", true);
SettingT<INISettingCollection> BGSDecalManager::bForceAllDecals("bForceAllDecals:Decals", false);
SettingT<INISettingCollection> BGSDecalManager::bAllowDecalsOnAlpha("bAllowDecalsOnAlpha:Decals", true);
SettingT<INISettingCollection> fDecalLODStart("fDecalLOD0:Display", 800.0f);
SettingT<GameSettingCollection> fSprayDecalsDistance("fSprayDecalsDistance", 64.0f);
SettingT<GameSettingCollection> fSprayDecalsGravity("fSprayDecalsGravity", 128.0f);
SettingT<GameSettingCollection> iSprayDecalsDebug("iSprayDecalsDebug", 0);

namespace {

const NiRTTI *BSTempEffectScreenSpaceDecal::GetRTTI() const {
    return &ms_RTTI;
}

BSTempEffectScreenSpaceDecal::BSTempEffectScreenSpaceDecal() : bPermanent(false) {
    spDecal = 0;
}

TEMP_EFFECT_TYPE BSTempEffectScreenSpaceDecal::GetType() const {
    return TEMP_EFFECT_DECAL;
}

const bool BSTempEffectScreenSpaceDecal::QDynamic() const {
    return spDecal && spDecal->uiStencilRef > 0;
}

const unsigned short BSTempEffectScreenSpaceDecal::QStencilRef() const {
    return spDecal->uiStencilRef;
}

void BSTempEffectScreenSpaceDecal::SetStencilRef(unsigned short aRef) {
    spDecal->uiStencilRef = aRef;
}

NiAVObject *BSTempEffectScreenSpaceDecal::QDynamicObject() const {
    return spDecal->spDynamicObject;
}

}  // namespace

void BGSDecalManager::ClearDecalsThisFrame() {
    uiDecalsThisFrame = 0;
    uiSkinnedDecalsThisFrame = 0;
}

namespace {

DoAddDecal::DoAddDecal(DECAL_CREATION_DATA &arDecalData, bool abForceAdd, unsigned int auiSkinnedDecalsThisFrame) :
                       rDecalData(arDecalData), uiSkinnedDecalsThisFrame(auiSkinnedDecalsThisFrame), uiCurrTriIndex(0),
                       bForceAdd(BGSDecalManager::bForceAllDecals.Bool() | abForceAdd), bUseTriIndex(arDecalData.uiSceneGraphIndex > 0) {}

}  // namespace

void BGSDecalManager::Spray(int aiValue, NiPoint3 *apPoint3, NiPoint3 *apPoint32, float afValue, float afValue2, float afValue3,
                            float afValue4) {}

BGSDecalEmitter::~BGSDecalEmitter() {
    spParticleData = 0;
}

void BGSDecalEmitter::RemoveDecalEmitterFromParticleEffect() {
    spParticleData->SetDecalEmitter(0);
}

void BGSDecalManager::RemoveDecal(unsigned int auiEffectID, bool abPermanent) {
    TaskQueueInterface::GetInstance()->QueueRemoveDecal(auiEffectID, abPermanent);
}

namespace {

RemoveTempDecalNodeFunctor::RemoveTempDecalNodeFunctor() {}

BSContainer::ForEachResult RemoveTempDecalNodeFunctor::operator()(const NiPointer<BGSDecalNode> &arNodePtr, bool &arbShouldDelete) const {
    if (arNodePtr) {
        if (arNodePtr->GetParent()) {
            arNodePtr->RemoveTempDecals(0);
            if (arNodePtr->QDecalA().QSize() == 0) {
                BSFadeNode *pParentFadeNode = BSFadeNode::FindParentFadeNode(arNodePtr);
                if (pParentFadeNode)
                    pParentFadeNode->IncRefCount();
                arNodePtr->GetParent()->DetachChild(arNodePtr);
                if (pParentFadeNode) {
                    pParentFadeNode->SetWorldBoundChange(false);
                    pParentFadeNode->UpdateGeomArray(0xFFFFFFFF);
                }
                arbShouldDelete = true;
                if (pParentFadeNode)
                    pParentFadeNode->DecRefCount();
            }
        } else {
            arbShouldDelete = true;
        }
    }
    return BSContainer::Continue;
}

}  // namespace

void BGSDecalGroup::SaveDecalGroup(BGSSaveGameBuffer *apSaveGameBuffer) {}

void BGSDecalGroup::LoadDecalGroup(BGSLoadGameBuffer *apLoadGameBuffer) {}
