#pragma once
#include "bscore/bstevent.h"

class VATSCommand;
template <class T> class BSTEventSource;
namespace VATSEvents { struct ModeChange; }

namespace `anonymous-namespace' {

struct VATSFaceEmotionManager : public BSTEventSink<VATSEvents::ModeChange>, public BSTEventSink<VATSCommand> {
    virtual BSEventNotifyControl ProcessEvent(const VATSCommand &, BSTEventSource<VATSCommand> *);
    virtual BSEventNotifyControl ProcessEvent(const VATSEvents::ModeChange &, BSTEventSource<VATSEvents::ModeChange> *);
};

}  // namespace `anonymous-namespace'
