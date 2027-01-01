#include <intrin.h>
#include "bscore/bsautolock.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmain/bsmasterparticlesystem.h"
#include "bsmain/bsparticlesystemmanager.h"
#include "bsmain/bspsysmultitargetemitterctlr.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/niparticle/niparticlesystem.h"
#include "shared/misc/globalfunc.local.h"

namespace { extern BSReadWriteLock ParticleSystemManagerLock; }
#undef BS_FILE
#define BS_FILE "BSParticleSystemManager.cpp"

namespace {

BSReadWriteLock ParticleSystemManagerLock;

}  // namespace

BSParticleSystemManager::BSParticleSystemManager() : NiNode(0) {
}

void BSParticleSystemManager::ReadLock() {
    ParticleSystemManagerLock.LockForRead();
}

void BSParticleSystemManager::ReadUnlock() {
    ParticleSystemManagerLock.UnlockRead();
}

namespace {

CullChildMarkersFunctor::CullChildMarkersFunctor(bool abCull) : bCull(abCull) {}

}  // namespace

void BSParticleSystemManager::UpdateAll(NiUpdateData &updateData) {
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> autolock(ParticleSystemManagerLock);
    unsigned short count = m_kChildren.GetSize();
    for (unsigned int isize = 0; isize < count; ++isize) {
        NiAVObject *pkChild = m_kChildren.GetAt(isize);
        if (!pkChild)
            continue;
        if (static_cast<BSMasterParticleSystem *>(pkChild)->QDestroyWhenNotInUse() && pkChild->GetRefCount() <= 2
            && !static_cast<BSMasterParticleSystem *>(pkChild)->GetChildParticleCount()) {
            NiPointer<NiAVObject> kPointer;
            m_kChildren.SetAt(isize, kPointer);
        } else {
            pkChild->UpdateDownwardPass(updateData, 0);
        }
    }
    UpdateUpwardPass(updateData);
}

void BSParticleSystemManager::DetachChild(NiAVObject *pkChild, NiPointer<NiAVObject> &aspAVObject) {
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> autolock(ParticleSystemManagerLock);
    NiPointer<NiAVObject> spChild;
    NiNode::DetachChild(pkChild, spChild);
    NiAVObject *ptmp = aspAVObject;
    NiAVObject *newObject = spChild;
    if (ptmp != newObject) {
        NiAVObject *retained = newObject;
        aspAVObject = retained;
    }
}

void BSParticleSystemManager::DetachChildAt(unsigned int auiIndex, NiPointer<NiAVObject> &) {
    NiAVObject *child;
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(ParticleSystemManagerLock);
        child = 0;
        if (auiIndex < m_kChildren.GetAllocatedSize())
            child = m_kChildren.GetAt(auiIndex);
    }
    if (child) {
        NiPointer<NiAVObject> spAVObject;
        DetachChild(child, spAVObject);
    }
}

void BSParticleSystemManager::SetAt(unsigned int, NiAVObject *, NiPointer<NiAVObject> &aspAVObject) {
    NiAVObject *ptmp = aspAVObject;
    if (ptmp)
        aspAVObject = 0;
}

BSMasterParticleSystem *BSParticleSystemManager::GetMasterParticleSystem(unsigned int auiIndex) const {
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> locker(ParticleSystemManagerLock);
    NiAVObject *child = 0;
    if (auiIndex < m_kChildren.GetAllocatedSize())
        child = m_kChildren.GetAt(auiIndex);
    return static_cast<BSMasterParticleSystem *>(child);
}

bool BSParticleSystemManager::IsValidMasterParticleSystem(NiAVObject *apObject) {
    if (apObject) {
        if (apObject->IsExactKindOf(&BSMasterParticleSystem::ms_RTTI))
            return CheckEmitterRecurse(apObject, static_cast<BSMasterParticleSystem *>(apObject));
    }
    return false;
}

bool BSParticleSystemManager::ReplaceEmitterRecurse(NiAVObject *apObject, BSMasterParticleSystem *apMasterSystem) {
    if (!apObject)
        return false;
    if (apObject->IsParticlesGeom()) {
        if (apObject->IsExactKindOf(&NiParticleSystem::ms_RTTI)) {
            static_cast<NiParticleSystem *>(apObject)->SetWorldSpace(true);
            for (NiTimeController *pcurTimeCtlr = apObject->GetControllers(); pcurTimeCtlr; pcurTimeCtlr = pcurTimeCtlr->GetNext()) {
                if (pcurTimeCtlr->IsExactKindOf(&BSPSysMultiTargetEmitterCtlr::ms_RTTI)) {
                    static_cast<BSPSysMultiTargetEmitterCtlr *>(pcurTimeCtlr)->SetMasterParticleSystem(apMasterSystem);
                    return true;
                }
            }
        }
        return false;
    } else {
        NiNode *pnode = apObject ? apObject->IsNode() : 0;
        if (pnode) {
            unsigned int ucount = pnode->GetArrayCount();
            for (unsigned int uindex = 0; uindex < ucount; ++uindex) {
                NiAVObject *pchild = pnode->GetAt(uindex);
                if (pchild && !ReplaceEmitterRecurse(pchild, apMasterSystem))
                    return false;
            }
        }
    }
    return true;
}

BSMasterParticleSystem *BSParticleSystemManager::MakeMasterParticleSystem(NiNode *apBaseNode) {
    BSMasterParticleSystem *pmasterPSys = 0;
    if (CheckEmitterRecurse(apBaseNode, 0)) {
        pmasterPSys = new BSMasterParticleSystem;
        ReplaceEmitterRecurse(apBaseNode, pmasterPSys);
        pmasterPSys->AttachChild(apBaseNode, true);
        pmasterPSys->UpdateParticleSystemList();
    }
    return pmasterPSys;
}

NiObject *BSParticleSystemManager::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext tempMemContext(MC_GB_SYSTEM, true, BS_FILE, 781);
    BSParticleSystemManager *pkObject = new BSParticleSystemManager;
    NiNode::CopyMembers(pkObject, kCloning);
    return pkObject;
}

void BSParticleSystemManager::CopyMembers(BSParticleSystemManager *pDest, NiCloningProcess &arCloneData) {
    NiNode::CopyMembers(pDest, arCloneData);
}

#ifdef BETAVERSION
void BSParticleSystemManager::GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings) {
    NiNode::GetViewerStrings(pkStrings);
}
#endif
