#include "bscore/bstevent.h"
#include "bscore/bstrashingeventsource.h"
#include "bscore/bsunknownmemoryeventsource.h"
#include "bsdiag/bsexceptionhandler.h"
#include "bsdiag/win32/bsexceptionhandler_win32.local.h"
#include "bsdiag/win32/bswin32exceptionhandler.h"

namespace {

int StackWalkerInternal::LoadModules(void *ahProcess, unsigned long adwProcessId) {
    return GetModuleListTH32(ahProcess, adwProcessId);
}

void StackWalker::OnLoadModule(const char *apString, const char *apString2, unsigned __int64 aiValue, unsigned long aiValue2,
                               unsigned long aiValue3, const char *apString3, const char *apString4, unsigned __int64 aiValue4) {}

void StackWalker::OnDbgHelpErr(const char *apString, unsigned long aiValue, unsigned __int64 aiValue2) {}

void StackWalker::OnSymInit(const char *apString, unsigned long aiValue, const char *apString2) {}

}  // namespace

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
