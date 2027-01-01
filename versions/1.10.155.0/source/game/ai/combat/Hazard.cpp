#include "bsanimation/bsanimationgraphevent.h"
#include "bsaudio/bsaudiomanager.h"
#include "bsaudio/bssoundhandle.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstimer.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsportalgraph.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bspackedtaskqueue.h"
#include "game/ai/actor.h"
#include "game/ai/combat/hazard.h"
#include "game/ai/combat/hazard.local.h"
#include "game/ai/playercharacter.h"
#include "game/ai/processlists.h"
#include "game/misc/taskqueueinterface.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nilight.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "shared/ai/actorcause.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/globalfunc.h"
#include "shared/misc/handlemanager.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/objects/bgshazard.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"

static float fLastSpawnTime = 0.0f;
extern SettingT<GameSettingCollection> fBSUnitsPerFoot;

void Hazard::Manager::RemoveAll() {
    AutoMemContext tempMemContext(MC_GAME_HAZARD, false, __FILE__, __LINE__);
    while (listData.QSize())
        RemoveAtChecked(0);
}

void Hazard::Manager::Update() {
    Update(appTimer.QDeltaSeconds());
}

namespace {

CheckHazardLimitVisitor::CheckHazardLimitVisitor(const SpawnData &arSpawnData) : pSpawnData(&arSpawnData), pOldestHazard(0), uiCount(0) {}

Hazard *CheckHazardLimitVisitor::QOldestHazard() const {
    return pOldestHazard;
}

unsigned int CheckHazardLimitVisitor::QCount() const {
    return uiCount;
}

RadiusCheckVisitor::RadiusCheckVisitor(const SpawnData &arSpawnData) : pSpawnData(&arSpawnData), bResult(false) {}

bool RadiusCheckVisitor::QResult() const {
    return bResult;
}

}  // namespace

void Hazard::SetActorCause(ActorCause *apActorCause) {
    if (apActorCause)
        hOwnerActor = apActorCause->QActor();
    else
        hOwnerActor = BSUntypedPointerHandle<21, 5>::hNull;
    TESObjectREFR::SetActorCause(apActorCause);
}

bool Hazard::IsPermanent() {
    return !TESDataHandler::QInstance().IsFormIDCreated(GetFormID());
}

void Hazard::QueuedClear(const BSPackedTask &arTask) {
    int hHazard = arTask.pTaskDataA[1].iData;
    NiPointer<Hazard> sphazard;
    BSPointerHandleManagerInterface<Hazard, HandleManager>::GetSmartPointer(*reinterpret_cast<BSPointerHandle<Hazard> *>(&hHazard),
        sphazard);
    if (sphazard)
        sphazard->KillNow();
}

namespace {

void SetLastSpawnTime() {
    fLastSpawnTime = ProcessLists::QInstance().GetSystemTimeClock();
}

}  // namespace

SettingT<INISettingCollection> bHazardDebug("bHazardDebug:Combat", false);

void Hazard::Release3DRelatedData() {
    TESObjectREFR::Release3DRelatedData();
    NiAVObject *p3d = Get3D();
    if (p3d) {
        NiNode *pNode = p3d->IsNode();
        if (pNode && HasAddonFlags(pNode))
            RemoveMasterParticleAddonNodes(pNode);
        TaskQueueInterface::GetInstance()->QueueDetachHazardLight(this);
        hSound.Stop();
        if (GetParentCell()) {
            BSPortalGraph *pgraph = GetParentCell()->GetPortalGraph();
            if (pgraph)
                pgraph->DetachAlwaysRenderChild(p3d);
        }
    }
}

bool Hazard::GetAllowPromoteToPersistent() const {
    return false;
}

FindTargetsHighProcessVisitor::FindTargetsHighProcessVisitor(Hazard *apHazard) : pSourceActor(0), pHazard(apHazard), fRadiusSquared(0.0f) {
    if (apHazard) {
        fRadius = fBSUnitsPerFoot.uValue.f * apHazard->QRadius();
        fRadiusSquared = fRadius * fRadius;
        BSPointerHandle<Actor> handle = apHazard->QOwnerActor();
        NiPointer<Actor> found;
        BSPointerHandleManagerInterface<Actor,
            HandleManager>::GetSmartPointer(*reinterpret_cast<const BSPointerHandle<Actor> *>(&handle), found);
        pSourceActor = found;
    }
}

void Hazard::StartSounds() {
    hSound.Stop();
    BGSHazard *pbaseobj = QHazardBase();
    if (!pbaseobj)
        return;
    BGSSoundDescriptorForm *psound = pbaseobj->QSound();
    if (!psound)
        return;
    NiAVObject *p3d = TESObjectREFR::Get3D();
    float fdistance;
    if (p3d)
        fdistance = BSAudioManager::QInstance().GetListenerDistance(p3d->GetWorldTransform().m_Translate);
    else
        fdistance = 0.0f;
    BSAudioManager::QInstance().GetSoundHandle(hSound, *psound, fdistance, 16, 0);
    if (p3d)
        hSound.SetObjectToFollow(p3d);
    hSound.Play();
}

void Hazard::StopSounds() {
    hSound.Stop();
}

void Hazard::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    TESObjectREFR::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadData(&fAge, 4);
    apLoadGameBuffer->LoadData(&fLifetime, 4);
    apLoadGameBuffer->LoadData(&fTargetTimer, 4);
    apLoadGameBuffer->LoadData(&fRadius, 4);
    apLoadGameBuffer->LoadData(&fMagnitude, 4);
    apLoadGameBuffer->LoadData(&uiFlags, 4);
    apLoadGameBuffer->LoadFormID(pHazard);
    apLoadGameBuffer->LoadFormID(hOwnerActor);
}

void Hazard::Revert(BGSLoadFormBuffer *apLoadGameBuffer) {
    TESObjectREFR::Revert(apLoadGameBuffer);
    hOwnerActor = BSUntypedPointerHandle<21, 5>::hNull;
    fAge = 0.0f;
    fLifetime = 0.0f;
    fTargetTimer = 0.0f;
    fRadius = 0.0f;
    fMagnitude = 0.0f;
    uiFlags = 0;
    spLight = 0;
    hSound.Stop();
}

BSEventNotifyControl Hazard::ProcessEvent(const BSAnimationGraphEvent &arEventC, BSTEventSource<BSAnimationGraphEvent> *) {
    if (operator==(arEventC.TagC, FixedStrings::strEndAnim))
        uiFlags |= 2;
    return Continue;
}

bool Hazard::OnAddCellPerformQueueReference(TESObjectCELL &) const {
    return false;
}

bool Hazard::IsEditorCreated() {
    return !TESDataHandler::QInstance().IsFormIDCreated(GetFormID());
}
