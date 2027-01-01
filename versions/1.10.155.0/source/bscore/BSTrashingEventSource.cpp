#include "bscore/bscoremessage.h"
#include "bscore/bsstring.h"
#include "bscore/bstrashingeventsource.h"
#include "bscore/memorycontexttracker.h"

#undef BS_FILE
#define BS_FILE "BSTrashingEventSource.cpp"
namespace { 
bool bSignalTrashEvent = true;
}

namespace MemoryTrashing {

void RegisterSink(BSTEventSink<TrashEvent> *apSink) {
    AutoMemContext tempMemContext5(MC_DEBUG_SYSTEM, true, BS_FILE, 31);
    TrashingEventSource::QInstance().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<TrashEvent> *apSink) { TrashingEventSource::QInstance().UnregisterSink(apSink); }

TrashingEventSource::~TrashingEventSource() {}

TrashEvent::TrashEvent(bool abTest, const char *apMsg, const void *pAddress, bool abWarn) {
    if (bSignalTrashEvent && !abTest) {
        bSignalTrashEvent = false;
        BSsprintf(pBuffer, sizeof(pBuffer), "MemoryAssert: ");
        BSstrcat(pBuffer, sizeof(pBuffer), apMsg);
        char paddressBuffer[512];
        BSsprintf(paddressBuffer, sizeof(paddressBuffer), "  (0x%p)", pAddress);
        BSstrcat(pBuffer, sizeof(pBuffer), paddressBuffer);
        if (!abWarn)
            TrashingEventSource::QInstance().Notify(*this);
        else
            BSCoreMessage::Warning(WARN_MEMORY, pBuffer);
    }
}

}  // namespace MemoryTrashing
