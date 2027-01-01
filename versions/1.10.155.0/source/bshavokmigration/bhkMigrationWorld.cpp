#include <new>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bshavokmigration/bhkentitylistener.h"
#include "bshavokmigration/bhkmigrationworld.h"
#include "bshavokmigration/bhknicollisionobject.h"
#include "bshavokmigration/bhkrefobject.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics2012/collide/dispatch/hkpagentregisterutil.h"
#include "havok/physics2012/dynamics/world/hkpworld.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/memory/system/hkmemorysystem.h"
#include "havok/source/physics2012/collide/agent/miscagent/bv/hkpbvagent.h"

extern hkMemorySystem *pmemSysS;
namespace { bool HasHavokFlag(const NiObjectNET *); }
namespace { extern bool bUseWorldLockS; }
#undef BS_FILE
#define BS_FILE "bhkMigrationWorld.cpp"

void bhkMigrationWorld::CopyCinfo(bhkWorldCinfo &arInfo) {
    const hkpWorld *pGethkWorld = GethkWorld();
    if (pGethkWorld)
        pGethkWorld->getCinfo(arInfo);
}

void bhkMigrationWorld::GarbageCollectHavokMemory() {
    if (pmemSysS && hkMemoryRouter::getInstancePtr())
        pmemSysS->garbageCollect();
}

void bhkMigrationWorld::RegisterAllAgents() {
    const hkpWorld *pGethkWorld = GethkWorld();
    if (pGethkWorld) {
        hkpAgentRegisterUtil::registerAllAgents(pGethkWorld->m_collisionDispatcher);
        hkpBvAgent::registerAgainstListAgent(pGethkWorld->m_collisionDispatcher);
    }
}

void bhkMigrationWorld::SetDebugDisplay(NiAVObject *apAVObject, bool abValue) {
    if (bDebugDisplay != abValue)
        bDebugDisplay = abValue;
}

void bhkMigrationWorld::SethkObject(hkReferencedObject *aphkObject) {
    SethkObjectNoRemove(aphkObject);
}

const hkpWorld *bhkMigrationWorld::GethkWorld() const {
    return static_cast<const hkpWorld *>(phkObject);
}

hkpWorld *bhkMigrationWorld::GethkWorldRw() const {
    return static_cast<hkpWorld *>(phkObject);
}

void bhkMigrationWorld::KillCinfo(bool abCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_WORLD, true, BS_FILE, 1181);
    if (abCreated && pInfo) {
        bhkWorldCinfo *pcinfo = static_cast<bhkWorldCinfo *>(pInfo);
        pcinfo->~bhkWorldCinfo();
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pcinfo);
        pInfo = 0;
    }
}

void bhkMigrationWorld::DoObjects(NiAVObject *apObject, bhkMigrationWorldNS::ObjectRecData &arData) {
    if (pRecFunctionA[arData.eAction])
        DoObjectRec(apObject, arData, pRecFunctionA[arData.eAction]);
}

bool bhkMigrationWorld::DoObjects(NiAVObject *apObject, bhkMigrationWorldNS::ObjectRecData &arData,
                                  void (*apFunc)(bhkNiCollisionObject *, bhkMigrationWorldNS::ObjectRecData &)) {
    if (apObject && HasHavokFlag(apObject)) {
        DoObjectRec(apObject, arData, apFunc);
        return true;
    }
    return false;
}

void bhkMigrationWorld::StartBatchingAdds() {
    ++iBatchAdd;
}

void bhkMigrationWorld::ProcessBatchAdds(bool abAllowPartial, bool abIgnoreFrameLimit) {
    if (abAllowPartial)
        AddBatchedEntitiesPartial(false, abIgnoreFrameLimit);
    else
        AddBatchedEntities();
    AddBatchedPhantoms();
    AddBatchedActions();
    AddBatchedConstraints();
}

void bhkMigrationWorld::StartBatchingRemovals() {
    ++iBatchRemove;
}

void bhkMigrationWorld::ProcessBatchRemovals(bool abAllowPartial) {
    RemoveBatchedConstraints();
    RemoveBatchedActions();
    RemoveBatchedPhantoms();
    if (abAllowPartial)
        RemoveBatchedEntitiesPartial();
    else
        RemoveBatchedEntities();
}

void bhkMigrationWorld::AddEntityListener(bhkEntityListener *apListener) {
    pEntityListenerA.pushBack(apListener);
}

void bhkMigrationWorld::LockForRead() {
    if (bUseWorldLockS)
        WorldLock.LockForRead();
    GethkWorldRw();
}

void bhkMigrationWorld::UnlockForRead() {
    GethkWorldRw();
    if (bUseWorldLockS)
        WorldLock.UnlockRead();
}

void bhkMigrationWorld::LockForWrite() {
    if (bUseWorldLockS)
        WorldLock.LockForWrite();
    GethkWorldRw();
}

void bhkMigrationWorld::UnlockForWrite() {
    GethkWorldRw();
    if (bUseWorldLockS)
        WorldLock.UnlockWrite();
}
