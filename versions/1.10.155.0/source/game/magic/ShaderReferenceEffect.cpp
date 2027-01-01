#include "bsaudio/bsaudiomanager.h"
#include "bsaudio/bssoundhandle.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsshader/shaders/bseffectshaderdata.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bspackedtaskqueue.h"
#include "game/ai/playercharacter.h"
#include "game/magic/referenceeffect.h"
#include "game/magic/referenceeffectcontrollers.h"
#include "game/magic/shaderreferenceeffect.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/misc/bsmagicshaderparticles.h"
#include "shared/misc/handlemanager.h"
#include "shared/tempeffects/bstempeffect.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/objects/teseffectshader.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace FixedStrings { extern BSFixedString strHeadMagicNode; }
namespace FixedStrings { extern BSFixedString strLeftMagicNode; }
namespace FixedStrings { extern BSFixedString strRightMagicNode; }
namespace WeaponUtils { bool IsWeaponAttachBone(const BSFixedString &); }

const NiRTTI ShaderReferenceEffect::ms_RTTI("ShaderReferenceEffect", &ReferenceEffect::ms_RTTI);

namespace {

ConcreteTempEffectFactory<ShaderReferenceEffect, 10> sDefaultMagicShaderEffectFactory;

void ReattachRef3D(TESObjectREFR *apRef) {
    if (apRef && apRef->GetParentCell())
        apRef->GetParentCell()->AttachReference3D(apRef, false, true);
}

}  // namespace

ShaderReferenceEffect::ShaderReferenceEffect() : pWornObject(0), pEffectData(0), pEffectShaderData(0), fAlphaTimer(0.0f),
                                             fAddonAlpha(1.0f), fAddonScale(1.0f), fEffectShaderAge(0.0f), uiFlags(0), uiPushCount(0) {}

ShaderReferenceEffect::ShaderReferenceEffect(ReferenceEffectController &arController) : ReferenceEffect(arController), pWornObject(0),
    pEffectData(0), pEffectShaderData(0), fAlphaTimer(0.0f), fAddonAlpha(1.0f), fAddonScale(1.0f), fEffectShaderAge(0.0f), uiFlags(0),
    uiPushCount(0) {
    pEffectData = arController.GetHitEffectShader();
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sptarget(hTarget);
    NiAVObject *p3d;
    if (sptarget == pPlayer && (p3d = pPlayer->Get3D(false)) && !p3d->GetAppCulled())
        uiFlags |= 1;
    else
        uiFlags &= ~0x1;
    if (!arController.GetAllowTargetRoot())
        uiFlags |= 0x40;
}

void ShaderReferenceEffect::QueuedClear(const BSPackedTask &arTask) {
    int iValue = arTask.pTaskDataA[1].iData;
    NiAVObject *pAVObject = static_cast<NiAVObject *>(arTask.pTaskDataA[4].pData);
    TESEffectShader *pEffectShader = static_cast<TESEffectShader *>(arTask.pTaskDataA[3].pData);
    BSEffectShaderData *pEffectShaderData = static_cast<BSEffectShaderData *>(arTask.pTaskDataA[2].pData);
    unsigned int out = iValue;
    ClearEffectShaderData(*reinterpret_cast<BSPointerHandle<TESObjectREFR> *>(&out), pEffectShaderData, pEffectShader, pAVObject);
}

bool ShaderReferenceEffect::Init() {
    AutoMemContext tempMemContext(MC_GAME_EFFECTS, false, __FILE__, __LINE__);
    if (QController()) {
        fAge = QController()->GetElapsedTime();
        bFinished = !QController()->GetEffectPersists();
        if (QController()->GetNoInitialFlare())
            fAlphaTimer = 100.0f;
    }
    bool bresult = false;
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sptarget(hTarget);
    if (sptarget && pEffectData) {
        bresult = true;
        if (pEffectData->QAmbientSound() && !sptarget->GetTemporary() && sptarget->Get3D()) {
            float fdistance = BSAudioManager::QInstance().GetListenerDistance(sptarget->GetLocationOnReference());
            BSAudioManager::QInstance().GetSoundHandle(hSoundHandle, *pEffectData->QAmbientSound(), fdistance, 16, 0);
            hSoundHandle.SetObjectToFollow(sptarget->Get3D());
            hSoundHandle.Play();
        }
        RequestTextures();
        const char *model = pEffectData->GetModel();
        if (model && *model)
            Particles.Load(pEffectData->GetModel(), false);
    }
    return bresult;
}

namespace {

bool MagicNodeFilterFunction(const BSFixedString &arNodeName) {
    return arNodeName == FixedStrings::strHeadMagicNode || arNodeName == FixedStrings::strLeftMagicNode ||
        arNodeName == FixedStrings::strRightMagicNode;
}

bool CombinedNodeFilterFunction(const BSFixedString &arNodeName) {
    return WeaponUtils::IsWeaponAttachBone(arNodeName) || arNodeName == FixedStrings::strHeadMagicNode ||
        arNodeName == FixedStrings::strLeftMagicNode || arNodeName == FixedStrings::strRightMagicNode;
}

}  // namespace

void ShaderReferenceEffect::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    ClearTextureRequests();
    ReferenceEffect::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadData(&fAlphaTimer, 4);
    apLoadGameBuffer->LoadData(&fAddonAlpha, 4);
    apLoadGameBuffer->LoadData(&fAddonScale, 4);
    apLoadGameBuffer->LoadData(&fEffectShaderAge, 4);
    apLoadGameBuffer->LoadData(&uiFlags, 4);
    uiFlags &= ~0x18;
    apLoadGameBuffer->LoadFormID(pWornObject);
    apLoadGameBuffer->LoadFormID(pEffectData);
    apLoadGameBuffer->LoadData(&uiPushCount, 4);
}

void ShaderReferenceEffect::FinishLoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    ReferenceEffect::FinishLoadGame(apLoadGameBuffer);
}

void ShaderReferenceEffect::Push() {
    if (pEffectShaderData)
        ++uiPushCount;
}

bool ShaderReferenceEffect::GetStackable() const {
    return true;
}

NiAVObject *ShaderReferenceEffect::Get3D() const {
    return Particles.QParticleRoot();
}
