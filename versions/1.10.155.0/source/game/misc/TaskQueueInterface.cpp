#include "bscore/bsspinlock.h"
#include "bshavok/bhkcollisionfilter.h"
#include "bshavok/bhkcollisionfilterdefs.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bssystem/bspackedtaskqueue.h"
#include "game/misc/taskqueueinterface.h"
#include "game/misc/taskqueueinterface.local.h"
#ifdef BETAVERSION
#include "bsmain/xinisetting.h"

SettingT<INISettingCollection> bRunProcessQueueTiming("bRunProcessQueueTiming:General", false);
#endif

namespace {

BSSpinLock DeferredCellNodeLock;
BSSpinLock ActiveQueueLock;

}  // namespace

TaskQueueInterface::TaskQueueInterface(BSPackedTaskQueue &apQueue, BSPackedTaskQueue &apSecondaryQueue) : pQueue(&apQueue),
                                       pSecondaryQueue(&apSecondaryQueue), pActiveQueue(&apQueue) {}

TaskQueueInterface::~TaskQueueInterface() {}

void TaskQueueInterface::FlushQueues() {
    ProcessQueues(2000.0f, 128);
}

namespace {

FilterBipedPartOnAdd::FilterBipedPartOnAdd(BIPED_PART aPartToFilter) : FilteredBipedPart(aPartToFilter) {}

bool FilterBipedPartOnAdd::ShouldAddToWorld(bhkNPCollisionObject *apColObj) const {
    return ((apColObj->GetCollisionFilterInfo().uiFilter >> 8) & 0x1F) != FilteredBipedPart;
}

}  // namespace
