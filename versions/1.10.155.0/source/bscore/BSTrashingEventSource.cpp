#include "bscore/bstevent.h"
#include "bscore/bstrashingeventsource.h"
#include "bscore/bstsingleton.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"

#undef BS_FILE
#define BS_FILE "BSTrashingEventSource.cpp"

namespace MemoryTrashing {

void RegisterSink(BSTEventSink<TrashEvent> *apSink) {
    AutoMemContext memContext(MC_DEBUG_SYSTEM, true, BS_FILE, 31);
    BSTSingletonImplicit<TrashingEventSource>::QInstance().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<TrashEvent> *apSink) {
    BSTSingletonImplicit<TrashingEventSource>::QInstance().UnregisterSink(apSink);
}

TrashingEventSource::~TrashingEventSource() {}

}  // namespace MemoryTrashing
