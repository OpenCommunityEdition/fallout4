#include "bscore/bstevent.h"
#include "bscore/bsthread.h"
#include "bscore/bsthread.local.h"

namespace BSThreadEvent { namespace {

Source::~Source() {}

}}  // namespace BSThreadEvent

namespace BSThreadEvent {

void RegisterSink(BSTEventSink<ThreadEvent> *apSink) {
    if (&Source::QInstance())
        Source::QInstance().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<ThreadEvent> *apSink) {
    if (&Source::QInstance())
        Source::QInstance().UnregisterSink(apSink);
}

}  // namespace BSThreadEvent

unsigned int BSThread::ThreadProc() {
    return 0;
}
