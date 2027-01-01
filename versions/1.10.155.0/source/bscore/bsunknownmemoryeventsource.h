#pragma once
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"

namespace UnknownMemory { class UnknownMemoryEventSource; struct UnknownMemoryEvent; }

namespace UnknownMemory {

class UnknownMemoryEventSource : public BSTEventSource<UnknownMemory::UnknownMemoryEvent>, public BSTSingletonImplicit<UnknownMemory::UnknownMemoryEventSource> {
public:
    virtual ~UnknownMemoryEventSource();
    UnknownMemoryEventSource();
};

struct UnknownMemoryEvent {
    UnknownMemoryEvent(const char *apEvent);
    char pBuffer[512];
};

}  // namespace UnknownMemory
