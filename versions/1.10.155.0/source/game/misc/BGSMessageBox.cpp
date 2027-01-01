#include "bscore/bstevent.h"
#include "game/misc/bgsmessagebox.local.h"

namespace BGSGameWarningsHandler { extern GameWarningsSink GWSInstance; }
namespace BSCoreMessage { void RegisterSink(BSTEventSink<Event> *); }
namespace BSCoreMessage { void UnregisterSink(BSTEventSink<Event> *); }

namespace BGSGameWarningsHandler {

void Init() {
    BSCoreMessage::RegisterSink(&GWSInstance);
}

void Shutdown() {
    BSCoreMessage::UnregisterSink(&GWSInstance);
}

}  // namespace BGSGameWarningsHandler
