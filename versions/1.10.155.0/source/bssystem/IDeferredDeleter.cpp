#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bssystem/ideferreddeleter.h"

void IDDQueueCollection::RegisterQueue(IGCQueue &arQueueToAdd) {
    QueuesToPumpA.Add(&arQueueToAdd);
}
