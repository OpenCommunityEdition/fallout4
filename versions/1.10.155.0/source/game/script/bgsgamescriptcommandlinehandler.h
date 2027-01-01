#pragma once
#include "bscore/bstevent.h"
#include "bssystem/bstsmartpointer.h"
#include "bssystemutilities/bscommandlinehandler.h"

namespace BSScript { class Object; }
namespace GameScript { class ScriptCommandLine; }
namespace MainStatus { struct StageEvent; }

namespace GameScript {

class ScriptCommandLine : public ICommandLineHandler, public BSTEventSink<MainStatus::StageEvent> {
    ScriptCommandLine(const GameScript::ScriptCommandLine &);
public:
    ScriptCommandLine();
    virtual ~ScriptCommandLine();
    virtual void Process(const char *apCmdLine);
    virtual BSEventNotifyControl ProcessEvent(const MainStatus::StageEvent &, BSTEventSource<MainStatus::StageEvent> *);
    static bool ShouldGenerateScriptArchiveOrderFile();
private:
    GameScript::ScriptCommandLine &operator=(const GameScript::ScriptCommandLine &);
    char pScriptToRun[260];
    char pScriptArg[260];
    BSTSmartPointer<BSScript::Object> spObject;
    bool bShouldGenerateScriptArchiveOrderFile;
};

}  // namespace GameScript
