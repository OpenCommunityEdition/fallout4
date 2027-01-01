#include <new>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bshavokmigration/bhkballsocketconstraintchain.h"
#include "bshavokmigration/bhkconstraint.h"
#include "bshavokmigration/bhkconstraintchain.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"
#include "havok/source/physics2012/dynamics/constraint/chain/ballsocket/hkpballsocketchaindata.h"

#undef BS_FILE
#define BS_FILE "bhkBallSocketConstraintChain.cpp"

unsigned int hkBallSocketChainCinfo::CreateData() {
    AutoMemContext memContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 101);
    if (!pData)
        pData = new hkpBallSocketChainData;
    return 112;
}

void hkBallSocketChainCinfo::GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings) {
    hkConstraintChainCinfo::GetViewerStrings(apStrings);
}

bhkBallSocketConstraintChain::~bhkBallSocketConstraintChain() {
    Kill();
    --iCount;
}

NiObject *bhkBallSocketConstraintChain::CreateObject() {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 148);
    return new bhkBallSocketConstraintChain;
}

namespace CreateNS_bhkBallSocketConstraintChain {

NiObject *Create() {
    return bhkBallSocketConstraintChain::CreateObject();
}

}  // namespace CreateNS_bhkBallSocketConstraintChain

NiObject *bhkBallSocketConstraintChain::CreateClone(NiCloningProcess &arCloneData) {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 160);
    bhkBallSocketConstraintChain *pobj = new bhkBallSocketConstraintChain;
    CloneCritLock();
    CopyMembers(pobj, arCloneData);
    CloneCritUnlock();
    return pobj;
}

hkSerializableCinfo &bhkBallSocketConstraintChain::CreateCinfo(bool &arCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 187);
    arCreated = pInfo == 0;
    if (arCreated) {
        void *pscrapMem = MemoryManager::Instance().GetThreadScrapHeap()->Allocate(sizeof(hkBallSocketChainCinfo), 16);
        pInfo = new (pscrapMem) hkBallSocketChainCinfo;
        if (phkObject)
            CopyCinfo(static_cast<hkBallSocketChainCinfo &>(*pInfo));
    }
    return *pInfo;
}

void bhkBallSocketConstraintChain::KillCinfo(bool abCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 234);
    if (abCreated && pInfo) {
        hkBallSocketChainCinfo *pcinfo = static_cast<hkBallSocketChainCinfo *>(pInfo);
        pcinfo->~hkBallSocketChainCinfo();
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pcinfo);
        pInfo = 0;
    }
}
