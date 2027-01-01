#include "bscore/bscoretypes.h"
#include "bscore/bscriticalsection.h"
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
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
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

BSTempEffectScreenSpaceDecal::BSTempEffectScreenSpaceDecal() : bPermanent(false) {}

TEMP_EFFECT_TYPE BSTempEffectScreenSpaceDecal::GetType() const {
    return TEMP_EFFECT_DECAL;
}

const bool BSTempEffectScreenSpaceDecal::QDynamic() const {
    return spDecal && spDecal->uiStencilRef > 0;
}

const NiPoint3A &BSTempEffectScreenSpaceDecal::GetOrigin() const {
    return spDecal->QOrigin();
}

const float BSTempEffectScreenSpaceDecal::GetWidth() const {
    return spDecal->QDecalWidth();
}

const float BSTempEffectScreenSpaceDecal::GetHeight() const {
    return spDecal->QDecalHeight();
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

ConcreteTempEffectFactory<BSTempEffectScreenSpaceDecal, 2> sDecalTempEffectFactory;

void BGSDecalManager::ClearDecalsThisFrame() {
    uiDecalsThisFrame = 0;
    uiSkinnedDecalsThisFrame = 0;
}

void BGSDecalManager::UpdateDecalEmitters() {
    DecalEmitterA.ConditionalRemove([](BGSDecalEmitter *&pemitter, bool &abRemove) -> BSContainer::ForEachResult {
        if (pemitter) {
            pemitter->Update();

            if (pemitter->GetFinished()) {
                pemitter->RemoveDecalEmitterFromParticleEffect();
                delete pemitter;
                abRemove = true;
            }
        }
        return BSContainer::Continue;
    }, true);
}

namespace {

DoAddDecal::DoAddDecal(DECAL_CREATION_DATA &arDecalData, bool abForceAdd, unsigned int auiSkinnedDecalsThisFrame) :
                       rDecalData(arDecalData), uiSkinnedDecalsThisFrame(auiSkinnedDecalsThisFrame), uiCurrTriIndex(0),
                       bForceAdd(BGSDecalManager::bForceAllDecals.Bool() | abForceAdd), bUseTriIndex(arDecalData.uiSceneGraphIndex > 0) {}

}  // namespace

BGSDecalNode *BGSDecalManager::FindBGSDecalNode(NiNode *apRoot, bool abSkinnedNode) {
    BGSDecalNode *presult = 0;
    if (apRoot) {
        for (unsigned int i = 0; i < apRoot->GetArrayCount() && !presult; ++i) {
            NiAVObject *node = apRoot->GetAt(i);
            if (node && node->IsExactKindOf(&BGSDecalNode::ms_RTTI)) {
                presult = static_cast<BGSDecalNode *>(node);
                if ((abSkinnedNode && !static_cast<BGSDecalNode *>(node)->IsSkinnedDecalNode()) || (!abSkinnedNode
                    && static_cast<BGSDecalNode *>(node)->IsSkinnedDecalNode()))
                    presult = 0;
            }
        }
    }
    return presult;
}

void BGSDecalManager::AddDecalEmitter(BGSDecalEmitter *apEmitter) {
    if (apEmitter)
        DecalEmitterA.Add(apEmitter);
}

void BGSDecalManager::Spray(int aiValue, NiPoint3 *apPoint3, NiPoint3 *apPoint32, float afValue, float afValue2, float afValue3,
                            float afValue4) {}

namespace {

BSCriticalSection DecalDataLock;

}  // namespace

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

void BGSDecalManager::FadeOldestSkinnedDecal() {
    BGSDecalNode *oldestDecalNode = 0;
    unsigned int oldestDecalCreationFrame = 0;
    unsigned int oldestDecalIndexInNode = 0xFFFFFFFF;
    for (NiPointer<BGSDecalNode> &it : DecalNodeA) {
        unsigned int decalIndexInNode = 0xFFFFFFFF;
        unsigned int creationFrame = it->GetOldestSkinnedDecalCreationFrameIndex(decalIndexInNode);
        if (decalIndexInNode < oldestDecalIndexInNode) {
            oldestDecalNode = it;
            oldestDecalIndexInNode = decalIndexInNode;
            oldestDecalCreationFrame = creationFrame;
        }
    }
    if (oldestDecalNode)
        oldestDecalNode->FadeSkinnedDecalAtIndex(oldestDecalCreationFrame);
}

void BGSDecalGroup::RemoveAllDecals() {
    if (&BGSDecalManager::QInstance()) {
        for (unsigned int i = 0; i < kDecalGroupA.QSize(); ++i)
            TaskQueueInterface::GetInstance()->QueueRemoveDecal((&kDecalGroupA.GetFirst())[i], bPermanentGroup);
    }
    kDecalGroupA.Clear(true);
}

void BGSDecalGroup::SaveDecalGroup(BGSSaveGameBuffer *apSaveGameBuffer) {}

void BGSDecalGroup::LoadDecalGroup(BGSLoadGameBuffer *apLoadGameBuffer) {}

bool BGSDecalManager::FindDecal(NiPointer<BSTempEffect> &arTempEffect, unsigned int uiEffectID, bool abPermanent) {
    BSTArray<NiPointer<BSTempEffect>> *arr = abPermanent ? &kPermanentDecalA : &kDecalA;
    unsigned int i = 0;
    bool bresult = false;
    for (; i < arr->QSize() && !bresult; ++i) {
        BSTempEffect *peffect = (&kPermanentDecalA.GetFirst())[i];
        if (peffect->QEffectID() == uiEffectID) {
            arTempEffect = peffect;
            bresult = true;
        }
    }
    return bresult;
}

bool BGSDecalManager::RemovePermanentDecal(NiPointer<BSTempEffect> &arTempEffect, unsigned int uiEffectID) {
    bool bresult = false;
    for (unsigned int i = 0; i < kPermanentDecalA.QSize() && !bresult; ++i) {
        BSTempEffect *peffect = kPermanentDecalA[i];
        if (peffect->QEffectID() == uiEffectID) {
            arTempEffect = peffect;
            kPermanentDecalA.Remove(i, 1);
            bresult = true;
        }
    }
    return bresult;
}
