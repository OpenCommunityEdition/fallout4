#include "bsanimation/bsanimationgraphevent.h"
#include "bsanimation/bsanimationgraphmanager.h"
#include "bsanimation/bsanimationupdatedata.h"
#include "bscore/bstevent.h"

BSEventNotifyControl BSAnimationGraphManager::ProcessEvent(const BSAnimationGraphEvent &arAnimationGraphEvent,
                                                           BSTEventSource<BSAnimationGraphEvent> *apTEventSource) {
    SendEventToSubManagers(arAnimationGraphEvent.TagC);
    return Continue;
}

IPostAnimationChannelUpdateFunctor::~IPostAnimationChannelUpdateFunctor() {}
