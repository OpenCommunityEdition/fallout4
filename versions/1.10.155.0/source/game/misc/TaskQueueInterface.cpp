#include "bshavok/bhkcollisionfilterdefs.h"
#include "bssystem/bspackedtaskqueue.h"
#include "game/misc/taskqueueinterface.h"
#include "game/misc/taskqueueinterface.local.h"

TaskQueueInterface::TaskQueueInterface(BSPackedTaskQueue &apQueue, BSPackedTaskQueue &apSecondaryQueue) : pQueue(&apQueue), pSecondaryQueue(&apSecondaryQueue), pActiveQueue(&apQueue) {}

TaskQueueInterface::~TaskQueueInterface() {}

namespace {

FilterBipedPartOnAdd::FilterBipedPartOnAdd(BIPED_PART aPartToFilter) : FilteredBipedPart(aPartToFilter) {}

}  // namespace
