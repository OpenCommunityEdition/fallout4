#include "bscore/bscoremessage.h"
#include "bscore/bstevent.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "game/misc/bgsmessagebox.local.h"

namespace BGSGameWarningsHandler { extern GameWarningsSink GWSInstance; }
namespace BSCoreMessage { void RegisterSink(BSTEventSink<Event> *); }
namespace BSCoreMessage { void UnregisterSink(BSTEventSink<Event> *); }
extern SettingT<INISettingCollection> bBlockMessageBoxes;
namespace BGSMessageBox { int BGSMessageBox(unsigned int, const char *, const char *, ...); }

namespace BGSGameWarningsHandler {

BSEventNotifyControl GameWarningsSink::ProcessEvent(const BSCoreMessage::Event &arEvent,
                                                    BSTEventSource<BSCoreMessage::Event> *apTEventSource) {
    if (!bBlockMessageBoxes.Bool()) {
        if (arEvent.QType() != BSCoreMessage::MET_ASSERT) {
            if (arEvent.QType() == BSCoreMessage::MET_ERROR)
                BGSMessageBox::BGSMessageBox(4, arEvent.QMessage(), "ERROR");
        } else {
            BGSMessageBox::BGSMessageBox(4, arEvent.QMessage(), "ASSERT");
        }
    }
    return Continue;
}

void Init() {
    BSCoreMessage::RegisterSink(&GWSInstance);
}

void Shutdown() {
    BSCoreMessage::UnregisterSink(&GWSInstance);
}

}  // namespace BGSGameWarningsHandler
