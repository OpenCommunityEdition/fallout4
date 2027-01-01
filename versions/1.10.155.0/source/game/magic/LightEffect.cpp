#include <intrin.h>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsmain/setting.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/shadowscenenode.h"
#include "game/ai/actor.h"
#include "game/ai/playercharacter.h"
#include "game/magic/activeeffect.h"
#include "game/magic/lighteffect.h"
#include "game/magic/lighteffect.local.h"
#include "game/magic/magictarget.h"
#include "game/misc/taskqueueinterface.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nilight.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/magic/effectarchetype.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/effectsetting.h"
#include "shared/magic/magicitem.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/objects/teslight.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern SettingT<GameSettingCollection> iMagicLightMaxCount;
namespace { NiAVObject *FindAttachNode(LightEffect &arEffect, NiAVObject *apRoot); }
extern NiPointer<PlayerCharacter> pPlayer;
extern __declspec(thread) MEM_CONTEXT etMemContextS;
namespace { bool CheckLightTarget(ActiveEffectFactory::CheckTargetArgs &); }

namespace {

ActiveEffectFactory::AutoAERegistrar lightRegistrar(EffectArchetypes::LIGHT, LightEffect::Instantiate, 0, CheckLightTarget);

}  // namespace

LightEffect::LightEffect(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) : ActiveEffect(apCaster, apSpell, apEffect) {
    spPointLight = 0;
}

void LightEffect::Start() {}

void LightEffect::Update(float) {
    if (spPointLight) {
        ShadowSceneNode *pnode = BSShaderManager::GetShadowSceneNode(0);
        if (pnode && !pnode->GetLight(spPointLight))
            pnode->AddLight(spPointLight, true);
    } else if (QTarget()) {
        Actor *ptargetActor = QTarget()->GetTargetAsActor();
        if (ptargetActor)
            AttachBestLightEffect(ptargetActor);
    }
}

void LightEffect::Finish() {
    DetachLight();
    if (QTarget()) {
        Actor *pTargetAsActor = QTarget()->GetTargetAsActor();
        if (pTargetAsActor)
            AttachBestLightEffect(pTargetAsActor);
    }
    if (QSpell()->GetDelivery() != MagicSystem::SELF)
        pPlayer->SetLightTarget(0);
}

namespace {

AttachLightHitEffectVisitor::AttachLightHitEffectVisitor(NiAVObject *apRoot) : pRoot(apRoot), pNode(0), bAllAttached(true) {}

NiAVObject *AttachLightHitEffectVisitor::QNode() {
    return pNode;
}

bool AttachLightHitEffectVisitor::QAllAttached() const {
    return bAllAttached;
}

}  // namespace

void LightEffect::AttachLight() {
    MagicTarget *target = QTarget();
    Actor *ptargetActor = target ? target->GetTargetAsActor() : 0;
    if (spPointLight)
        return;
    if (!ptargetActor)
        return;
    if (ptargetActor->HasSpellEffectLight())
        return;
    if (iLightCount > iMagicLightMaxCount.uValue.i)
        return;
    EffectSetting *setting = QEffectSetting();
    TESObjectLIGH *light = static_cast<TESObjectLIGH *>(setting->QAssociatedForm());
    if (!light)
        return;
    if (light->GetFormTypeAsChar() != LIGH_ID)
        return;
    NiAVObject *pattachNode = ptargetActor->Get3D();
    NiAVObject *node = FindAttachNode(*this, pattachNode);
    if (!node)
        return;
    NiLight *newLight = light->GenDynamic(ptargetActor, node, true, true, false, 0, 0.0f, false);
    spPointLight = newLight;
    ptargetActor->SetSpellEffectLight(spPointLight);
    ++iLightCount;
}

void LightEffect::DetachLight() {
    Actor *ptargetActor;
    MagicTarget *pMagicTarget = QTarget();
    if (pMagicTarget)
        ptargetActor = pMagicTarget->GetTargetAsActor();
    else
        ptargetActor = 0;
    NiLight *ptmp = spPointLight;
    if (ptmp) {
        ShadowSceneNode *pnode = BSShaderManager::GetShadowSceneNode(0);
        if (pnode)
            pnode->RemoveLight(ptmp);
        NiLight *ptr = spPointLight;
        if (ptr->GetParent())
            TaskQueueInterface::GetInstance()->QueueNodeDetach(ptr);
        if (ptargetActor)
            TaskQueueInterface::GetInstance()->QueueAddOrRemoveLight(*ptargetActor, false, true);
        if (spPointLight)
            spPointLight = 0;
        int iValue = iLightCount - 1;
        iLightCount = iValue < 0 ? 0 : iValue;
    }
}

ActiveEffect *LightEffect::Instantiate(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) {
    AutoMemContext memContext(MC_GAME_EFFECTS, true, __FILE__, __LINE__);
    return new LightEffect(apCaster, apSpell, apEffect);
}

void LightEffect::FinishLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    ActiveEffect::FinishLoadGame(apLoadGameBuffer);
    Start();
}

void LightEffect::Revert(BGSLoadFormBuffer *apLoadGameBuffer) {
    ActiveEffect::Revert(apLoadGameBuffer);
    DetachLight();
}
