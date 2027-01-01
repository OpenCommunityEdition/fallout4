#include <new>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bshavokmigration/bhkentity.h"
#include "bshavokmigration/bhkrigidbody.h"
#include "bshavokmigration/bhkserializable.h"
#include "bshavokmigration/bhkworldobject.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "havok/physics2012/dynamics/entity/hkprigidbodycinfo.h"

#undef BS_FILE
#define BS_FILE "bhkRigidBody.cpp"

NiImplementRTTI(bhkRigidBody, bhkEntity);

void bhkRigidBodyCinfo::ToHK() {
    hk.m_collisionFilterInfo = m_collisionFilterInfo;
    hk.m_shape = m_shape;
}

bhkRigidBody::~bhkRigidBody() {
    Kill();
    --iCount;
}

NiObject *bhkRigidBody::CreateObject() {
    AutoMemContext tempMemContext(MC_HAVOK_RIGIDBODY, true, BS_FILE, 425);
    return new bhkRigidBody;
}

namespace CreateNS_bhkRigidBody {

NiObject *Create() {
    return bhkRigidBody::CreateObject();
}

}  // namespace CreateNS_bhkRigidBody

NiObject *bhkRigidBody::CreateClone(NiCloningProcess &arCloneData) {
    AutoMemContext memContext(MC_HAVOK_RIGIDBODY, true, BS_FILE, 437);
    bhkRigidBody *pRigidBody = new bhkRigidBody;
    bhkSerializable::CloneCritLock();
    SetHavokAssertState(false);
    CopyMembers(pRigidBody, arCloneData);
    SetHavokAssertState(true);
    bhkSerializable::CloneCritUnlock();
    return pRigidBody;
}

hkSerializableCinfo &bhkRigidBody::CreateCinfo(bool &arCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_RIGIDBODY, true, BS_FILE, 523);
    arCreated = pInfo == 0;
    if (arCreated) {
        void *pscrapMem = MemoryManager::Instance().GetThreadScrapHeap()->Allocate(sizeof(bhkRigidBodyCinfo), __alignof(bhkRigidBodyCinfo));
        pInfo = new (pscrapMem) bhkRigidBodyCinfo;
        if (phkObject)
            CopyCinfo(static_cast<bhkRigidBodyCinfo &>(*pInfo));
    }
    return *pInfo;
}

void bhkRigidBody::KillCinfo(bool abCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_RIGIDBODY, true, BS_FILE, 545);
    if (abCreated && pInfo) {
        bhkRigidBodyCinfo *pcinfo = static_cast<bhkRigidBodyCinfo *>(pInfo);
        pcinfo->~bhkRigidBodyCinfo();
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pcinfo);
        pInfo = 0;
    }
}

bool bhkRigidBody::Remove() {
    AutoMemContext memContext(MC_HAVOK_RIGIDBODY, true, BS_FILE, 1160);
    uiUnderwaterCount = 0;
    RemoveActionConstraintsFromWorld();
    return bhkEntity::Remove();
}

NiAVObject *bhkRigidBody::CreateDisplayGeometry(NiNode *apNode) {
    return apNode;
}

bool bhkRigidBody::WriteCInfo(NiStream &arStream) {
    bool bcreated;
    bhkRigidBodyCinfo &cinfo = static_cast<bhkRigidBodyCinfo &>(CreateCinfo(bcreated));
    cinfo.WriteCInfo(arStream);
    return bcreated;
}
