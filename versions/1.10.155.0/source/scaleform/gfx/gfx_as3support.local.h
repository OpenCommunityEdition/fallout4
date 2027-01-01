#pragma once
#include "scaleform/gfx/gfx_moviedef.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/src/gfx/gfx_moviedef.h"

namespace Scaleform { namespace GFx { class DisplayObjContainer; }}
namespace Scaleform { namespace GFx { namespace AS3 { class AbcDataBuffer; }}}

namespace Scaleform {

namespace GFx {

namespace AS3 {

class DoAbc : public Scaleform::GFx::ExecuteTag {
public:
    DoAbc();
    virtual void Execute(Scaleform::GFx::DisplayObjContainer *);
    virtual void ExecuteWithPriority(Scaleform::GFx::DisplayObjContainer *, Scaleform::GFx::ActionPriority::Priority);
    virtual bool IsActionTag() const;
    virtual void Trace(const char *);
    Scaleform::Ptr<Scaleform::GFx::AS3::AbcDataBuffer> pAbc;  // 0x8
};

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
