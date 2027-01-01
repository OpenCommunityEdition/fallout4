#include <intrin.h>
#include "bsmain/bshandlerefobject.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/ai/playercharacter.h"
#include "game/magic/activeeffect.h"
#include "game/magic/referenceeffect.h"
#include "game/magic/referenceeffectcontrollers.h"
#include "game/misc/main.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "shared/magic/effectsetting.h"
#include "shared/misc/handlemanager.h"
#include "shared/sky/sky.h"
#include "shared/tesforms/objects/bgsartobject.h"
#include "shared/tesforms/objects/teseffectshader.h"
#include "shared/tesforms/world/bgsreferenceeffect.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern NiPointer<PlayerCharacter> pPlayer;

NiAVObject *ReferenceEffectController::GetAttachRoot() const {
    TESObjectREFR *pTargetReference = GetTargetReference();
    if (pTargetReference)
        return pTargetReference->Get3D();
    return 0;
}

bool ReferenceEffectController::GetAllowTargetRoot() const {
    return true;
}

bool ReferenceEffectController::IsReadyForAttach() const {
    return true;
}

const NiPoint3 &ReferenceEffectController::GetWindPoint() const {
    return NiPoint3::ZERO;
}

void ReferenceEffectController::SetWindPoint(const NiPoint3 &arPoint3) {}

void ReferenceEffectController::HandleEvent(const BSFixedString &arFixedString) {}

ReferenceEffectController::~ReferenceEffectController() {}

float ReferenceEffectController::GetElapsedTime() const {
    return 0.0f;
}

float ReferenceEffectController::GetScale() const {
    return 1.0f;
}

void ReferenceEffectController::SwitchAttachedRoot(NiNode *apNode, NiNode *apNode2) {}

const NiPoint3 &ReferenceEffectController::GetSourcePosition() const {
    return NiPoint3::ZERO;
}

bool ReferenceEffectController::GetUseSourcePosition() const {
    return false;
}

bool ReferenceEffectController::GetNoInitialFlare() const {
    return false;
}

bool ReferenceEffectController::GetEffectPersists() const {
    return true;
}

bool ReferenceEffectController::GetGoryVisuals() const {
    return false;
}

void ReferenceEffectController::RemoveHitEffect(ReferenceEffect *apReferenceEffect) {}

float ReferenceEffectController::GetParticleAttachExtent() {
    return 0.0f;
}

bool ReferenceEffectController::GetUseParticleAttachExtent() const {
    return false;
}

bool ReferenceEffectController::GetDoParticles() const {
    return true;
}

bool ReferenceEffectController::GetParticlesUseLocalSpace() const {
    return false;
}

bool ReferenceEffectController::GetUseRootWorldRotate() const {
    return false;
}

bool ReferenceEffectController::GetClearWhenCellIsUnloaded() const {
    return false;
}

bool ReferenceEffectController::EffectShouldFaceTarget() const {
    return false;
}

TESObjectREFR *ReferenceEffectController::GetFacingTarget() const {
    return 0;
}

bool ReferenceEffectController::GetShaderUseParentCell() const {
    return true;
}

bool ReferenceEffectController::EffectAttachesToCamera() const {
    return false;
}

bool ReferenceEffectController::EffectRotatesWithCamera() const {
    return false;
}

void ReferenceEffectController::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {}

void ReferenceEffectController::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {}

bool ReferenceEffectController::GetAllowNo3D() const {
    return false;
}

#ifdef BETAVERSION
void ReferenceEffectController::GetTypeName(BSFixedString &arOut) {
    static BSFixedString myName("ReferenceEffectController(base class)");
    arOut = myName;
}
#endif

void OwnedCameraEffectController::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadData(&bInheritRotation, 1);
    OwnedController::LoadGame(apLoadGameBuffer);
    SetAttachRootOverride(Main::WeatherRootNode());
}

bool OwnedCameraEffectController::EffectAttachesToCamera() const {
    return true;
}

bool OwnedCameraEffectController::EffectRotatesWithCamera() const {
    return bInheritRotation;
}

bool OwnedCameraEffectController::GetClearWhenCellIsUnloaded() const {
    return true;
}

#ifdef BETAVERSION
void OwnedCameraEffectController::GetTypeName(BSFixedString &arOut) {
    static BSFixedString myName("OwnedCameraEffectController");
    arOut = myName;
}
#endif

NiAVObject *OwnedController::GetAttachRoot() const {
    if (!spAttachRootOverride) {
        TESObjectREFR *pTargetReference = GetTargetReference();
        if (pTargetReference)
            return pTargetReference->Get3D();
        return 0;
    }
    return spAttachRootOverride;
}

void OwnedController::SetTargetReference(TESObjectREFR *apTarget) {
    hTarget = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apTarget);
}

BGSArtObject *OwnedController::GetHitEffectArt() const {
    return pArt;
}

TESEffectShader *OwnedController::GetHitEffectShader() const {
    return pShader;
}

bool OwnedController::EffectShouldFaceTarget() const {
    return hFacingTarget != BSUntypedPointerHandle<21, 5>::hNull;
}

bool OwnedController::GetManagerHandlesSaveLoad() const {
    return true;
}

#ifdef BETAVERSION
void OwnedController::GetTypeName(BSFixedString &arOut) {
    static BSFixedString myName("OwnedController");
    arOut = myName;
}
#endif

ActiveEffectReferenceEffectController::~ActiveEffectReferenceEffectController() {}

void ActiveEffectReferenceEffectController::SetTarget(TESObjectREFR *apTarget) {
    ActiveEffectReferenceEffectController *pActiveEffectReferenceEffectController = this;
    if (apTarget && !apTarget->QRefCount()) {
        pActiveEffectReferenceEffectController->hTarget = BSUntypedPointerHandle<>::hNull;
    } else {
        BSPointerHandle<TESObjectREFR> hRef = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apTarget);
        pActiveEffectReferenceEffectController->hTarget = hRef;
    }
}

void ActiveEffectReferenceEffectController::HandleEvent(const BSFixedString &arEvent) {
    pEffect->HandleEvent(arEvent);
}

float ActiveEffectReferenceEffectController::GetElapsedTime() const {
    return pEffect->QElapsedTime();
}

float ActiveEffectReferenceEffectController::GetScale() const {
    ActiveEffect *pActiveEffect = pEffect;
    if (pActiveEffect->IsFlagSet(0x1000)) {
        if (!pActiveEffect->QEffectSetting()->IsHitEffectArtScaleOverridden())
            return pEffect->QEffectSetting()->QDualCastScale();
        return 1.0f;
    }
    return 1.0f;
}

void ActiveEffectReferenceEffectController::SwitchAttachedRoot(NiNode *apFromNode, NiNode *apToNode) {
    pEffect->SwitchAttachedRoot(apFromNode, apToNode);
}

const NiPoint3 &ActiveEffectReferenceEffectController::GetSourcePosition() const {
    return pEffect->QSourceNode()->GetWorldTransform().m_Translate;
}

bool ActiveEffectReferenceEffectController::GetNoInitialFlare() const {
    return pEffect->IsFlagSet(0x10);
}

void ActiveEffectReferenceEffectController::RemoveHitEffect(ReferenceEffect *apHitEffect) {
    pEffect->RemoveHitEffect(apHitEffect);
}

BGSArtObject *ActiveEffectReferenceEffectController::GetHitEffectArt() const {
    ActiveEffect *owner = pEffect;
    if (!owner->IsFlagSet(4))
        return owner->QEffectSetting()->GetHitEffectArt(owner->IsFlagSet(0x1000));
    return 0;
}

TESEffectShader *ActiveEffectReferenceEffectController::GetHitEffectShader() const {
    ActiveEffect *owner = pEffect;
    if (!owner->IsFlagSet(2))
        return owner->QEffectSetting()->GetEffectShader(owner->IsFlagSet(0x1000));
    return 0;
}

bool ActiveEffectReferenceEffectController::EffectShouldFaceTarget() const {
    if (pEffect) {
        EffectSetting *entry = pEffect->QEffectSetting();
        if (entry) {
            entry = pEffect->QEffectSetting();
            if (entry->QHitVisuals()) {
                entry = pEffect->QEffectSetting();
                if (entry->QHitVisuals()->IsFlagSet(BGSReferenceEffect::RFCT_FACE_TARGET))
                    return true;
            }
        }
    }
    return false;
}

const NiPoint3 &ActiveEffectReferenceEffectController::GetWindPoint() const {
    return WindPoint;
}

void ActiveEffectReferenceEffectController::SetWindPoint(const NiPoint3 &aPoint) {
    WindPoint = aPoint;
}

void ActiveEffectReferenceEffectController::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadFormID(hTarget);
}

bool ActiveEffectReferenceEffectController::GetManagerHandlesSaveLoad() const {
    return false;
}

#ifdef BETAVERSION
void ActiveEffectReferenceEffectController::GetTypeName(BSFixedString &arOut) {
    static BSFixedString myName("ActiveEffectReferenceEffectController");
    arOut = myName;
}
#endif

WeaponEnchantmentController::~WeaponEnchantmentController() {}

bool WeaponEnchantmentController::GetDoParticles() const {
    return true;
}

bool WeaponEnchantmentController::GetAllowTargetRoot() const {
    return false;
}

bool WeaponEnchantmentController::IsReadyForAttach() const {
    NiAVObject *pAVObject = pAttachRoot;
    if (pAVObject) {
        NiNode *pNode = pAVObject->IsNode();
        if (pNode) {
            if (pNode->GetChildCount())
                return true;
        }
    }
    return false;
}

TESObjectREFR *WeaponEnchantmentController::GetTargetReference() const {
    return pTarget;
}

BGSArtObject *WeaponEnchantmentController::GetHitEffectArt() const {
    return pArt;
}

TESEffectShader *WeaponEnchantmentController::GetHitEffectShader() const {
    return pShader;
}

bool WeaponEnchantmentController::GetManagerHandlesSaveLoad() const {
    return false;
}

bool WeaponEnchantmentController::GetUseParticleAttachExtent() const {
    return true;
}

bool WeaponEnchantmentController::GetParticlesUseLocalSpace() const {
    return true;
}

bool WeaponEnchantmentController::GetUseRootWorldRotate() const {
    return true;
}

bool WeaponEnchantmentController::GetShaderUseParentCell() const {
    return false;
}

bool WeaponEnchantmentController::GetIsRootActor() const {
    return false;
}

#ifdef BETAVERSION
void WeaponEnchantmentController::GetTypeName(BSFixedString &arOut) {
    static BSFixedString myName("WeaponEnchantmentController");
    arOut = myName;
}
#endif

BGSArtObject *SkyEffectController::GetHitEffectArt() const {
    return Sky::GetCurrentEffectArt();
}

bool SkyEffectController::EffectRotatesWithCamera() const {
    return Sky::ReferenceEffectRotatesWithCamera();
}

void SkyEffectController::RemoveHitEffect(ReferenceEffect *apHitEffect) {
    Sky::RemoveReferenceEffect(apHitEffect);
}

TESObjectREFR *SkyEffectController::GetTargetReference() const {
    return pPlayer;
}

SkyEffectController::~SkyEffectController() {}

TESEffectShader *SkyEffectController::GetHitEffectShader() const {
    return 0;
}

bool SkyEffectController::GetManagerHandlesSaveLoad() const {
    return false;
}

bool SkyEffectController::EffectAttachesToCamera() const {
    return true;
}

NiAVObject *SkyEffectController::GetAttachRoot() const {
    return Main::WeatherRootNode();
}

#ifdef BETAVERSION
void SkyEffectController::GetTypeName(BSFixedString &arOut) {
    static BSFixedString myName("SkyEffectController");
    arOut = myName;
}
#endif
