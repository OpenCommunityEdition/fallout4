#pragma once
#include "bscore/bstevent.h"

template <class T> class BSTEventSource;
namespace MainStatus { struct StageEvent; }

namespace `anonymous-namespace' {

class AlternatesInitializer : public BSTEventSink<MainStatus::StageEvent> {
    virtual BSEventNotifyControl ProcessEvent(const MainStatus::StageEvent &, BSTEventSource<MainStatus::StageEvent> *);
};

}  // namespace `anonymous-namespace'
