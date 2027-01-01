#pragma once
#include "bscore/bstevent.h"
#include "bssystemutilities/bscommandlinehandler.h"

namespace MainStatus { struct StageEvent; }

namespace {

class ConsoleBatchCommandLine : public ICommandLineHandler, public BSTEventSink<MainStatus::StageEvent> {
public:
    ConsoleBatchCommandLine();
    virtual ~ConsoleBatchCommandLine();
    virtual void Process(const char *);
    virtual BSEventNotifyControl ProcessEvent(const MainStatus::StageEvent &, BSTEventSource<MainStatus::StageEvent> *);
private:
    char pBatchToRun[260];
};

}  // namespace
