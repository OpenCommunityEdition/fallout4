#include "bsdiag/bsdiagsdm.local.h"
#include "bsdiag/memorytrace.h"
#include "bsdiag/memorytracewritethread.h"
#include "bsdiag/memorytracker.h"

namespace {

MemoryTraceWriteCommandLineHandler::MemoryTraceWriteCommandLineHandler() {}

MemoryTraceWriteCommandLineHandler::~MemoryTraceWriteCommandLineHandler() {}

void MemoryTraceWriteCommandLineHandler::Process(const char *apCmdLine) {
    const char pcmd[] = "-imt:";
    const char *pstr = strstr(apCmdLine, pcmd);
    if (pstr) {
        char path[260];
        const char *psrc = pstr + sizeof(pcmd) - 1;
        char *pdst = path;
        for (char c = *psrc++; c && c != ' '; c = *psrc++)
            *pdst++ = c;
        *pdst = 0;
        if (StackTrace::MemoryTrace<StackTrace::TranslatedData>::QInstance().QWriteToFile()) {
            StackTrace::MemoryTrace<StackTrace::TranslatedData>::QInstance().SetWriteToFile(false);
            StackTrace::MemoryTraceWrite::QInstance().CloseWriteFile();
        }
        StackTrace::MemoryTraceWrite::QInstance().OpenWriteFile(path);
        StackTrace::MemoryTrace<StackTrace::TranslatedData>::QInstance().SetWriteToFile(true);
    }
}

}  // namespace

namespace BSDiagSDM {

void DiagInitSDM() {
    static MemoryTraceWriteCommandLineHandler hndlr;
    StackTrace::MemoryTrace<StackTrace::TranslatedData>::InitSDM();
    StackTrace::MemoryTraceWrite::InitSDM();
    StackTrace::MemoryTracker::InitSDM();
}

void DiagKillSDM() {
    StackTrace::MemoryTracker::KillSDM();
    StackTrace::MemoryTraceWrite::KillSDM();
    StackTrace::MemoryTrace<StackTrace::TranslatedData>::KillSDM();
}

}  // namespace BSDiagSDM
