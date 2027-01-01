#pragma once
#include "bssystem/bsfixedstring.h"

namespace DeferredDeleter {

class QueueStatusEvent {
public:
    QueueStatusEvent(const BSFixedString &aName, const unsigned int aMaxSize, const unsigned int aCurSize)
        : QueueName(aName), MaxQueueSize(aMaxSize), CurQueueSize(aCurSize) {}

    BSFixedString QueueName;
    unsigned int MaxQueueSize;
    unsigned int CurQueueSize;
};

}  // namespace DeferredDeleter
