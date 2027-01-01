#include <intrin.h>
#include "bsanimation/animationfilemanagersingleton.h"
#include "bsanimation/animationfilemanagersingleton.local.h"
#include "bsanimation/bsanimationdbdata.h"
#include "bsanimation/bsanimationgraphmanager.h"
#include "bsanimation/bshkbanimationgraph.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bstarray.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "havok/source/behavior/behavior/character/hkbanimationbindingset.h"

namespace { unsigned int AddLoadedIdle(const BSFixedString &arAnimationName, const BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits> > &arIdleHandle, unsigned __int64 auiAnimGraph); }
namespace { bool LoadIdle(const BSFixedString &arAnimationFilename, BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits> > &arHandle); }

LoadedIdleAnimData::LoadedIdleAnimData(const BSFixedString &arAnimationFilename,
    const BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,
    BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits> > &arIdleHandle,
    unsigned __int64 auiAnimationGraph) : AnimationFilename(arAnimationFilename), IdleHandle(arIdleHandle), uiTemplate(0xFFFFFFFF),
    uiAnimationGraph(auiAnimationGraph) {
}

LoadingIdleAnimData::LoadingIdleAnimData(const LoadingIdleAnimData &arCopyFrom) {
    EventName = arCopyFrom.EventName;
    AnimationFilename = arCopyFrom.AnimationFilename;
    IdleHandle = arCopyFrom.IdleHandle;
    spAnimGraph = arCopyFrom.spAnimGraph.GetPtr();
    spManager = arCopyFrom.spManager.GetPtr();
}

namespace {

BSTArray<LoadedIdleAnimData, BSTArrayHeapAllocator> LoadedHandleAndBindingA;
BSReadWriteLock LoadedIdleLock;
LoadingHandleQueue LoadingQueue;
BSTArray<LoadingIdleAnimData, BSTArrayHeapAllocator> WaitingForEventSendAS;

void PrepareToSendEvents(const BSTArray<LoadingIdleAnimData> &arSendEventA) {
    for (const LoadingIdleAnimData &it : arSendEventA)
        AddLoadedIdle(it.AnimationFilename, it.IdleHandle, reinterpret_cast<unsigned __int64>(it.spAnimGraph.GetPtr()));
}

}  // namespace

AnimationFileManagerSingleton::~AnimationFileManagerSingleton() {}

RequestIdleFunctor::RequestIdleFunctor(const BSFixedString &arEventName, const BSFixedString &arAnimFilePath,
                                       const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> &aspManager) :
                                       EventName(arEventName), AnimFilePath(arAnimFilePath), spManager(aspManager), bSuccess(false) {}

bool AnimationFileManagerSingleton::LoadSavedIdle(const BSFixedString &arAnimationFilename, unsigned __int64 auiAnimationGraph) const {
    bool bret = false;
    BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,
        BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits> > tempHandle;
    if (LoadIdle(arAnimationFilename, tempHandle))
        bret = AddLoadedIdle(arAnimationFilename, tempHandle, auiAnimationGraph) != 0xFFFFFFFF;
    return bret;
}
