#include "bscore/bstevent.h"
#include "bscore/bstrashingeventsource.h"
#include "bscore/bsunknownmemoryeventsource.h"
#include "bsdiag/bsexceptionhandler.h"
#include "bsdiag/win32/bswin32exceptionhandler.h"

BSExceptionHandler &BSExceptionHandler::QInstance() {
    static BSWin32ExceptionHandler stexceptionHandler;
    return stexceptionHandler;
}

void BSWin32ExceptionHandler::AppShuttingDownImpl() {}

BSEventNotifyControl BSExceptionHandler::ProcessEvent(const MemoryTrashing::TrashEvent &arTrashEvent,
                                                      BSTEventSource<MemoryTrashing::TrashEvent> *apTEventSource) {
    HandleAssert(0, 0, arTrashEvent.pBuffer, true);
    return Continue;
}

BSEventNotifyControl BSExceptionHandler::ProcessEvent(const UnknownMemory::UnknownMemoryEvent &arUnknownMemoryEvent,
                                                      BSTEventSource<UnknownMemory::UnknownMemoryEvent> *apTEventSource) {
    HandleUnknownMemoryContext(arUnknownMemoryEvent.pBuffer);
    return Continue;
}
