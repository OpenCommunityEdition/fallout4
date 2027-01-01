#pragma once
#include "bssystemutilities/bscommandlinehandler.h"

namespace {

class MemoryTraceWriteCommandLineHandler : public ICommandLineHandler {
public:
    MemoryTraceWriteCommandLineHandler();
    virtual ~MemoryTraceWriteCommandLineHandler();
    virtual void Process(const char *);
};

}  // namespace
