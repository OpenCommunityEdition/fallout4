#include "game/interface/menus/luaconsole.h"

namespace BSVM { namespace Lua { void Stop(); } }

namespace BSVM { namespace Lua {

void Bridge::Kill() {
    Stop();
}

}}  // namespace BSVM::Lua
