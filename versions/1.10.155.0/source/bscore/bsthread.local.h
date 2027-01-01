#pragma once
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"

template <class T> struct BSTSingletonSDMOpStaticBuffer;
namespace BSThreadEvent { struct ThreadEvent; }

namespace BSThreadEvent {

namespace `anonymous-namespace' {

class Source : public BSTEventSource<BSThreadEvent::ThreadEvent>, public BSTSingletonSDM<Source, BSTSingletonSDMOpStaticBuffer> {
public:
    virtual ~Source();
    Source();
};

}  // namespace `anonymous-namespace'

}  // namespace BSThreadEvent
