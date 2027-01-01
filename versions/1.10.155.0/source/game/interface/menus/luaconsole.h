#pragma once
#include "bscore/bstsingleton.h"
#include "game/interface/menus/console.h"

namespace BSVM { namespace Lua { class Bridge; }}

namespace BSVM {

namespace Lua {

class Bridge : public Console::VMBridge, public BSTSingletonImplicit<BSVM::Lua::Bridge> {
public:
    virtual void SetOn(bool abTF);
    virtual void SetPrompt();
    virtual bool GetOn();
    virtual void Kill();
    virtual bool ProcessCommand(const char *apCommand);
};

}  // namespace Lua

}  // namespace BSVM
