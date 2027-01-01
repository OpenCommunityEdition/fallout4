#pragma once
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"

namespace MemoryTrashing { class TrashingEventSource; struct TrashEvent; }

namespace MemoryTrashing {

class TrashingEventSource : public BSTEventSource<MemoryTrashing::TrashEvent>, public BSTSingletonImplicit<MemoryTrashing::TrashingEventSource> {
public:
    virtual ~TrashingEventSource();
    TrashingEventSource();
};

struct TrashEvent {
    TrashEvent(bool abTest, const char *apMsg, const void *pAddress, bool abWarn);
    char pBuffer[512];
};

}  // namespace MemoryTrashing
