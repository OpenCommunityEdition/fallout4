#include "bssystemutilities/bscommandlinehandler.h"

extern ICommandLineHandler *phead;
namespace { extern bool bWarningsDisabled; }

namespace {

ICommandLineHandler *&GetCommandLineHandlerHead() {
    return phead;
}

}  // namespace

ICommandLineHandler::ICommandLineHandler() : pNext(phead) {
    phead = this;
}

void ICommandLineHandler::CallCommandLineHandlers(const char *apCmdLine) {
    for (ICommandLineHandler *pPhead = phead; pPhead; pPhead = pPhead->pNext)
        pPhead->Process(apCmdLine);
}

void ICommandLineHandler::SetWarningsDisabled(bool abDisable) {
    bWarningsDisabled = abDisable;
}

bool ICommandLineHandler::GetWarningsDisabled() {
    return bWarningsDisabled;
}
