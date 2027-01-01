#include "bsmain/bshandlerefobject.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "game/ai/actor.h"
#include "game/magic/activeeffect.h"
#include "game/magic/commandeffect.h"
#include "game/magic/magictarget.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/magicitem.h"
#include "shared/misc/bgsdynamicpersistencemanager.h"
#include "shared/misc/handlemanager.h"

CommandEffect::CommandEffect(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) : ActiveEffect(apCaster, apSpell, apEffect) {}

CommandEffect::~CommandEffect() {
    ClearTarget();
}

void CommandEffect::OnAdd(MagicTarget *apOriginalTarget) {
    Actor *pcommandedActor = apOriginalTarget->GetTargetAsActor();
    unsigned int uiHandle;
    if (pcommandedActor && !pcommandedActor->QRefCount()) {
        uiHandle = BSUntypedPointerHandle<>::hNull;
    } else {
        BSPointerHandle<Actor> h = BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(pcommandedActor);
        uiHandle = h;
    }
    hCommandedActor = uiHandle;
    ActiveEffect::OnAdd(apOriginalTarget);
}

void CommandEffect::Start() {
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spcommanded(hCommandedActor);
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spcaster(QCaster());
    if (spcommanded && spcaster && spcommanded != spcaster) {
        spcommanded->InitCommandedActor(spcaster, this);
        BGSDynamicPersistenceManager::QInstance().PromoteReference(spcommanded, TESForm::GetFormByNumericID(660));
    }
}

void CommandEffect::Finish() {
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spcommanded(hCommandedActor);
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spcaster(QCaster());
    if (spcommanded && spcommanded != spcaster)
        spcommanded->CleanupCommandedActor(this);
}

void CommandEffect::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadFormID(hCommandedActor);
    ActiveEffect::LoadGame(apLoadGameBuffer);
}
