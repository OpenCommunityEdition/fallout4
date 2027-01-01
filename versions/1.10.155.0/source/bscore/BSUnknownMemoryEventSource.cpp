#include "bscore/bsstring.h"
#include "bscore/bsunknownmemoryeventsource.h"
#include "bscore/memorycontexttracker.h"

#undef BS_FILE
#define BS_FILE "BSUnknownMemoryEventSource.cpp"

namespace UnknownMemory {

void RegisterSink(BSTEventSink<UnknownMemoryEvent> *apSink) {
    AutoMemContext tempMemContext5(MC_DEBUG_SYSTEM, true, BS_FILE, 18);
    UnknownMemoryEventSource::QInstance().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<UnknownMemoryEvent> *apSink) {
    AutoMemContext tempMemContext6(MC_DEBUG_SYSTEM, true, BS_FILE, 26);
    UnknownMemoryEventSource::QInstance().UnregisterSink(apSink);
}

UnknownMemoryEventSource::~UnknownMemoryEventSource() {}

UnknownMemoryEvent::UnknownMemoryEvent(const char *apEvent) {
    if (apEvent) {
        BSsprintf(pBuffer, sizeof(pBuffer), apEvent);
        UnknownMemoryEventSource::QInstance().Notify(*this);
    }
}

}  // namespace UnknownMemory
