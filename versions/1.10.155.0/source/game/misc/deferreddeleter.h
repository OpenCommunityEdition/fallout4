#pragma once
#include "bssystem/bsfixedstring.h"

namespace DeferredDeleter {

class QueueStatusEvent {
public:
    QueueStatusEvent(const BSFixedString & aName, const unsigned int aMaxSize, const unsigned int aCurSize);
    BSFixedString QueueName;  // 0x0
    unsigned int MaxQueueSize;  // 0x8
    unsigned int CurQueueSize;  // 0xc
};

}  // namespace DeferredDeleter
