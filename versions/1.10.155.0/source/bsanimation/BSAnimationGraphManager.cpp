#include <intrin.h>
#include "bsanimation/bsanimationgraphchannel.h"
#include "bsanimation/bsanimationgraphevent.h"
#include "bsanimation/bsanimationgraphmanager.h"
#include "bsanimation/bsanimationgraphvariablecache.h"
#include "bsanimation/bsanimationupdatedata.h"
#include "bsanimation/bshkbanimationgraph.h"
#include "bscore/bsautolock.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

BSAnimationGraphManager::BSAnimationGraphManager() : VariableCache(slUpdateLock, 0), uiActiveGraph(0), uiGenerateDepth(0) {}

bool BSAnimationGraphManager::SetActiveGraph(unsigned int auiGraphID) {
    BSScrapArray<BSTTuple<BSFixedString, BSFixedString> > eventQueueA(32);
    unsigned int uioriginalGraphID = uiActiveGraph;
    bool bretVal = false;
    {
        BSAutoLock<BSSpinLock> autoUpdateLock(slUpdateLock);
        if (auiGraphID < spGraphA.QSize()) {
            bretVal = true;
            spGraphA[uiActiveGraph]->Deactivate(&eventQueueA);
            spGraphA[uiActiveGraph]->BSTEventSource<BSAnimationGraphEvent>::UnregisterSink(this);
            spGraphA[auiGraphID]->BSTEventSource<BSAnimationGraphEvent>::RegisterSink(this);
            spGraphA[auiGraphID]->Activate();
            VariableCache.SetAnimationGraph(spGraphA[auiGraphID]);
            uiActiveGraph = auiGraphID;
        }
    }
    spGraphA[uioriginalGraphID]->BroadcastQueuedEvents(eventQueueA);
    return bretVal;
}

namespace {

bool ChannelFindFunctor(BSTSmartPointer<BSAnimationGraphChannel> aspAnimGraphChannel, const BSFixedString &arChannelName) {
    BSAnimationGraphChannel *pObject = aspAnimGraphChannel.GetPtr();
    bool bMatch = pObject && pObject->QChannelName() == arChannelName;
    return bMatch;
}

}  // namespace

bool BSAnimationGraphManager::RevertManager() {
    bool breturnVal = true;
    BSAutoLock<BSSpinLock> autoUpdateLock(slUpdateLock);
    for (unsigned int uigraph = 0; uigraph < spGraphA.QSize(); ++uigraph)
        breturnVal = spGraphA[uigraph].GetPtr() && spGraphA[uigraph]->Deactivate(0) && breturnVal;
    if (uiActiveGraph < spGraphA.QSize())
        VariableCache.SetAnimationGraph(spGraphA[uiActiveGraph]);
    return breturnVal;
}

BSEventNotifyControl BSAnimationGraphManager::ProcessEvent(const BSAnimationGraphEvent &arAnimationGraphEvent,
                                                           BSTEventSource<BSAnimationGraphEvent> *apTEventSource) {
    SendEventToSubManagers(arAnimationGraphEvent.TagC);
    return Continue;
}

IPostAnimationChannelUpdateFunctor::~IPostAnimationChannelUpdateFunctor() {}
