#include "scaleform/gfx/as3/as3_abcdatabuffer.h"
#include "scaleform/gfx/gfx_as3support.h"
#include "scaleform/gfx/gfx_as3support.local.h"
#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/kernel/sf_refcount.h"

namespace Scaleform { namespace GFx { namespace AS3 { void SymbolClassLoader(LoadProcess *, const TagInfo &); } } }
namespace Scaleform { namespace GFx { bool RegisterTagLoader(unsigned int, void (*)(LoadProcess *, const TagInfo &)); } }
namespace Scaleform { namespace GFx { namespace AS3 { void DoAbcLoader(LoadProcess *, const TagInfo &); } } }

namespace Scaleform { namespace GFx { namespace AS3 {

DoAbc::DoAbc() {
    pAbc = 0;
}

void DoAbc::ExecuteWithPriority(DisplayObjContainer *apDisplayObjContainer, ActionPriority::Priority aePriority) {
    Execute(apDisplayObjContainer);
}

bool DoAbc::IsActionTag() const {
    return true;
}

void DoAbc::Trace(const char *apString) {}

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx {

AS3Support::AS3Support() : ASSupport(State::State_AS3Support) {
    RegisterTagLoader(76, AS3::SymbolClassLoader);
    RegisterTagLoader(82, AS3::DoAbcLoader);
}

void AS3Support::DoActions() {}

}}  // namespace Scaleform::GFx
