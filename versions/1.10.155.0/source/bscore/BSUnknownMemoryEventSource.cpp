#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bscore/bsunknownmemoryeventsource.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"

#undef BS_FILE
#define BS_FILE "BSUnknownMemoryEventSource.cpp"

namespace UnknownMemory {

void RegisterSink(BSTEventSink<UnknownMemoryEvent> *apSink) {
    AutoMemContext memContext(MC_DEBUG_SYSTEM, true, BS_FILE, 18);
    BSTSingletonImplicit<UnknownMemoryEventSource>::QInstance().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<UnknownMemoryEvent> *apSink) {
    AutoMemContext memContext(MC_DEBUG_SYSTEM, true, BS_FILE, 26);
    BSTSingletonImplicit<UnknownMemoryEventSource>::QInstance().UnregisterSink(apSink);
}

UnknownMemoryEventSource::~UnknownMemoryEventSource() {}

}  // namespace UnknownMemory
