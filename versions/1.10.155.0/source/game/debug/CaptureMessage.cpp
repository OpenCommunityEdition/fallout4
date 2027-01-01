#include "bscore/bscoremessage.h"
#include "bscore/bsstring.h"
#include "bscore/bstevent.h"
#include "bsmain/bsproceduralgeometry.h"
#include "bsvm/lua/bslua.h"
#include "game/ai/actor.h"
#include "game/debug/capturemessage.local.h"
#include "game/interface/menus/console.h"
#include "game/interface/menus/luaconsole.h"
#include "shared/misc/bgsjsonutil.h"

namespace BSCoreMessage { void RegisterSink(BSTEventSink<BSCoreMessage::Event> *apSink); }
namespace BSCoreMessage { void UnregisterSink(BSTEventSink<BSCoreMessage::Event> *apSink); }
// Sends the messages of the program to Lua, as commands.

namespace CaptureMessage {

Sink::Sink() : bOn(false) {
}

void Sink::On(bool abTF) {
    bOn = abTF;
}

void Sink::SendMessageA(const char *apCommand, const char *apMessage) {
    BSStaticStringT<1024> commandStr;
    BSVM::Lua::Bridge &rb = BSVM::Lua::Bridge::QInstance();
    Console::SetVMBridge(&rb);
    bool bon = rb.GetOn();
    rb.SetOn(true);
    commandStr.SPrintF("%s([[%s", apCommand, apMessage);
    unsigned __int64 len = commandStr.QLength();
    if (commandStr.QString()[len - 2] == '\r')
        commandStr.SetChar(len - 2, '\0');
    commandStr += "]])";
    rb.ProcessCommand(commandStr.QString());
    rb.SetOn(bon);
}

BSEventNotifyControl Sink::ProcessEvent(const BSCoreMessage::Event &arEvent, BSTEventSource<BSCoreMessage::Event> *) {
    switch (arEvent.QType()) {
    case BSCoreMessage::MET_DEBUGSTRING:
        if (bOn)
            SendMessageA("debugstring", arEvent.QMessage());
        break;
    case BSCoreMessage::MET_USER1:
        if (bOn)
            SendMessageA("user1", arEvent.QMessage());
        break;
    case BSCoreMessage::MET_USER2:
        if (bOn)
            SendMessageA("user2", arEvent.QMessage());
        break;
    case BSCoreMessage::MET_CMD:
        if (arEvent.QParam(0) == 'GSMC') {
            const char *pcmd = arEvent.QMessage();
            while (*pcmd == ' ')
                ++pcmd;

            if (BSstricmp(pcmd, "on") == 0)
                bOn = true;
            else if (BSstricmp(pcmd, "off") == 0)
                bOn = false;
        }
        break;
    }
    return Continue;
}

Sink Instance;

static bool bInitializedS = false;

void Init() {
    if (!bInitializedS) {
        BSCoreMessage::RegisterSink(&Instance);
        bInitializedS = true;
    }
}

void Shutdown() {
    BSCoreMessage::UnregisterSink(&Instance);
    bInitializedS = false;
}

void On(bool abTF) {
    if (abTF)
        Init();
    Instance.On(abTF);
}

}  // namespace CaptureMessage
